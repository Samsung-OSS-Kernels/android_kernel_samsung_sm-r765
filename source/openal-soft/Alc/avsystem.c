/**
 * OpenAL cross platform audio library
 * Copyright (C) 1999-2007 by authors.
 * This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the
 *  Free Software Foundation, Inc., 59 Temple Place - Suite 330,
 *  Boston, MA  02111-1307, USA.
 * Or go to http://www.gnu.org/copyleft/lgpl.html
 */

#include "config.h"

#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <memory.h>
#include <unistd.h>
#include <errno.h>
#include <math.h>
#include "alMain.h"
#include "AL/al.h"
#include "AL/alc.h"

#include <avsystem.h>
#include <avsys-audio.h>

#ifndef SOUND_MIXER_READ
#define SOUND_MIXER_READ MIXER_READ
#endif
#ifndef SOUND_MIXER_WRITE
#define SOUND_MIXER_WRITE MIXER_WRITE
#endif

//for debug
#define LOG_LEVEL_2
#if defined(LOG_LEVEL_0)
#define func_in()
#define func_out()
#elif defined(LOG_LEVEL_1)
#define func_in()				fprintf(stderr,"<< %s\n", __FUNCTION__)
#define func_out()				fprintf(stderr, ">> %s\n", __FUNCTION__)
#elif defined(LOG_LEVEL_2)
#include <dlog.h>
#define LOG_TAG	"MM_OPENAL"
#define func_in() SLOG(LOG_VERBOSE, LOG_TAG, "<< %s\n", __FUNCTION__)
#define func_out() SLOG(LOG_VERBOSE, LOG_TAG, ">> %s\n", __FUNCTION__)
#endif
#ifdef USE_ASM_IN_AVSYSTEM
#include <mm_error.h>
#include <audio-session-manager.h>
#include <mm_session.h>
#endif


static const ALCchar avsystem_Device[] = "avsystem";

typedef struct {
	avsys_audio_param_t		param;
	avsys_handle_t			handle;
	int						data_size;
	ALubyte					*mix_data;
	volatile int			killNow;
	ALboolean				doCapture;
	ALvoid					*thread;
#ifdef USE_ASM_IN_AVSYSTEM
	int						asm_handle;
	ASM_sound_events_t	asm_event;
	int						is_mute;
#endif
} avsys_data;

ASM_cb_result_t asm_callback(int handle, ASM_event_sources_t event_src, ASM_sound_commands_t command, unsigned int sound_status, void* cb_data)
{
	ASM_cb_result_t result = ASM_CB_RES_NONE;
	avsys_data *data = (avsys_data *)cb_data;

	AL_PRINT("eventsrc[%d], command[%d], sound_status[%d], cb_data[%x]", event_src, command, sound_status, cb_data);

	switch(command) {
	case ASM_COMMAND_RESUME:
		result = ASM_CB_RES_PLAYING;
		/* unmute */
		data->is_mute = 0;
		AL_PRINT("do un-mute due to event_src[%d]", event_src);
		break;
	case ASM_COMMAND_PAUSE:
	case ASM_COMMAND_STOP:
		/* mute */
		data->is_mute = 1;
		AL_PRINT("do mute due to event_src[%d]", event_src);
		result = ASM_CB_RES_PAUSE;
		break;
	default:
		break;
	}

	return result;
}

static ALuint AvsysProc(ALvoid *ptr)
{
	ALCdevice *pDevice = (ALCdevice*)ptr;
	avsys_data *data;
	ALint remaining = 0;
	ALint wrote;
	ALint lenByte, lenSample;

	ALvoid* WritePtr = NULL;

	func_in();
	if (ptr == NULL) {
		AL_PRINT("__thread_input_parameter_is_null\n");
		return 1;
	}

	data = (avsys_data*)pDevice->ExtraData;
	if (data == NULL) {
		AL_PRINT("__thread_input_parameter_is_null\n");
		return 1;
	}
	if (data->mix_data == NULL) {
		AL_PRINT("____mix_data is null\n");
		return 1;
	}

	while(!data->killNow && pDevice->Connected) {
		lenByte = data->data_size;
		lenSample = lenByte / FrameSizeFromDevFmt(pDevice->FmtChans, pDevice->FmtType);
		WritePtr = data->mix_data;

		aluMixData(pDevice, data->mix_data, lenSample);

		while(lenByte > 0 && !data->killNow && !data->is_mute) {
			wrote = avsys_audio_write(data->handle, WritePtr, lenByte);
			if(wrote < 0) {
				lenByte =0;
				aluHandleDisconnect(pDevice);
				AL_PRINT("aluHandleDisconnect %d\n", data->handle);
			}
			lenByte -= wrote;
			WritePtr += wrote;
		}
	}

	func_out();
	return 0;
}

static ALuint AvsysCaptureProc(ALvoid *ptr)
{
    (void)ptr;
    return 0;
}

static int _get_asm_information(ASM_sound_events_t *type, int *options)
{
	int cur_session = MM_SESSION_TYPE_MEDIA;
	int session_options = 0;
	int ret = MM_ERROR_NONE;
	ASM_sound_events_t asm_event;

	if(type == NULL)
		return MM_ERROR_SOUND_INVALID_POINTER;

	/* read session information */
	if(_mm_session_util_read_information(-1, &cur_session, &session_options) < 0) {
		AL_PRINT("Read Session Information failed. Set default \"Media\" type\n");
		cur_session = MM_SESSION_TYPE_MEDIA;
		ret = _mm_session_util_write_type(-1, cur_session);
		if (ret) {
			AL_PRINT("_mm_session_util_write_type() failed\n");
			return MM_ERROR_SOUND_INTERNAL;
		}
	}
	/* convert MM_SESSION_TYPE to ASM_EVENT_TYPE */
	switch (cur_session) {
	case MM_SESSION_TYPE_MEDIA:
	case MM_SESSION_TYPE_MEDIA_RECORD:
		asm_event = ASM_EVENT_MEDIA_OPENAL;
		break;
	default:
		AL_PRINT("Unexpected %d\n", cur_session);
		return MM_ERROR_POLICY_RESTRICTED;
	}

	*type = asm_event;
	*options = session_options;
	return MM_ERROR_NONE;
}

static ALCboolean avsystem_open_playback(ALCdevice *device, const ALCchar *deviceName)
{
	avsys_data *data = NULL;
	int BufferSize =0;
	int	result = ALC_TRUE;
	int session_options = 0;
	int errorcode = MM_ERROR_NONE;

	func_in();

	if(deviceName) {
		if(strcmp(deviceName, avsystem_Device) != 0)
			return ALC_FALSE;
		device->szDeviceName = strdup(avsystem_Device);
	} else {
		device->szDeviceName = strdup(avsystem_Device);
	}

	data = (avsys_data*)calloc(1, sizeof(avsys_data));
	if(data == NULL)
		goto error;

	data->param.mode = AVSYS_AUDIO_MODE_OUTPUT_LOW_LATENCY;
	data->param.priority = AVSYS_AUDIO_PRIORITY_0;
	data->param.channels = ChannelsFromDevFmt(device->FmtChans);;
	data->param.samplerate = device->Frequency;
	data->param.handle_route = 0;
	data->param.vol_type = AVSYS_AUDIO_VOLUME_TYPE_MEDIA;

	switch(device->FmtType) {
	case DevFmtByte:
	case DevFmtUByte:
		data->param.format = AVSYS_AUDIO_FORMAT_8BIT;
		break;
	case DevFmtUShort:
		device->FmtType = DevFmtShort;
		/* fall-through */
	case DevFmtShort:
		data->param.format = AVSYS_AUDIO_FORMAT_16BIT;
		break;
#if defined(FORMAT_32)
	case DevFmtFloat:
		data->param.format = AVSYS_AUDIO_FORMAT_32BIT;
		break;
#endif
	default :
		AL_PRINT("Not supported format\n");
		break;
	}
#ifdef USE_ASM_IN_AVSYSTEM
	/* read session information */
	errorcode = _get_asm_information(&data->asm_event, &session_options);
	if (errorcode)
		goto error;

	if(!ASM_register_sound(-1, &data->asm_handle, data->asm_event, ASM_STATE_NONE, asm_callback, data, ASM_RESOURCE_NONE, &errorcode)) {
		AL_PRINT("failed to ASM_register_sound(), ASM_event(%d), error(%x)\n", data->asm_event, errorcode);
		goto error;
	}
	if (session_options) {
		if( !ASM_set_session_option(data->asm_handle, session_options, &errorcode)) {
			AL_PRINT("ASM_set_session_options() failed, error(%x)\n", errorcode);
			goto error;
		}
	}
#endif

	if(AVSYS_STATE_SUCCESS != avsys_audio_open(&data->param, &data->handle, &BufferSize)) {
		AL_PRINT("avsys_audio_open() failed\n");
		goto error;
	}
	data->data_size = BufferSize;
	device->ExtraData = data;

	AL_PRINT("avsystem openplayback:%x %x %d %d %d\n", device, data, data->killNow, device->Connected, data->handle);

	func_out();
	return ALC_TRUE;

error:
	if(data != NULL) {
		if(data->handle) {
			avsys_audio_close(data->handle);
		}
#if USE_ASM_IN_AVSYSTEM
		if (data->asm_handle != -1) {
			if(!ASM_unregister_sound(data->asm_handle, data->asm_event, &errorcode)) {
				AL_PRINT("failed to ASM_unregister_sound(), asm_handle(%d), asm_event(%d), error(%x)\n", data->asm_handle, data->asm_event, errorcode);
			}
		}
#endif
		free(data);
		data = NULL;
	}

	return ALC_FALSE;

}

static ALCboolean avsystem_reset_playback(ALCdevice *device)
{
	avsys_data *data = NULL;
	avsys_audio_volume_t avsys_volume;
	int loaded_volume = 9;
	int errorcode = MM_ERROR_NONE;

	func_in();
	if(device == NULL) {
		AL_PRINT("input parameter is null [%d][%s]\n", __LINE__,__func__);
		return ALC_FALSE;
	}
	if(device->ExtraData == NULL) {
		AL_PRINT("input parameter is null [%d][%s]\n", __LINE__,__func__);
		return ALC_FALSE;
	}

	data = (avsys_data*)device->ExtraData;

	data->mix_data = calloc(1, data->data_size);
	if(data->mix_data == NULL) {
		AL_PRINT("Memory Allocation failed\n");
		return ALC_FALSE;
	}
	device->UpdateSize = data->data_size /FrameSizeFromDevFmt(device->FmtChans, device->FmtType);
	SetDefaultChannelOrder(device);

#ifdef USE_ASM_IN_AVSYSTEM
	/* ASM set state to PLAYING */
	if(!ASM_set_sound_state(data->asm_handle, data->asm_event, ASM_STATE_PLAYING, ASM_RESOURCE_NONE, &errorcode)) {
		AL_PRINT("failed to ASM_set_sound_state(ASM_STATE_PLAYING), ASM_handle(%d), ASM_event(%d)", data->asm_handle, data->asm_event);
		return ALC_FALSE;
	}
#endif

	data->thread = StartThread(AvsysProc, device);
	if(data->thread == NULL) {
		AL_PRINT("Could not create playback thread\n");
		return ALC_FALSE;
	}
	func_out();
	return ALC_TRUE;
}

static void avsystem_stop_playback(ALCdevice *device)
{
	int errorcode = MM_ERROR_NONE;
	avsys_data *data = (avsys_data*)device->ExtraData;

	func_in();
	if(data->thread) {
		data->killNow = 1;
		StopThread(data->thread);
		AL_PRINT("Thread Stopped\n");
		data->thread = NULL;
	}

	free(data->mix_data);
	data->mix_data = NULL;

#ifdef USE_ASM_IN_AVSYSTEM
	if(!ASM_set_sound_state(data->asm_handle, data->asm_event, ASM_STATE_STOP, ASM_RESOURCE_NONE, &errorcode)) {
		AL_PRINT("failed to ASM_set_sound_state(ASM_STATE_STOP), ASM_handle(%d), ASM_event(%d)", data->asm_handle, data->asm_event);
	}
#endif

	func_out();
}

static void avsystem_close_playback(ALCdevice *device)
{
	int errorcode = MM_ERROR_NONE;
	avsys_data *data = (avsys_data*)device->ExtraData;

	func_in();

	avsys_audio_drain(data->handle);
	avsys_audio_close(data->handle);

#if USE_ASM_IN_AVSYSTEM
	if (data->asm_handle != -1) {
		if(!ASM_unregister_sound(data->asm_handle, data->asm_event, &errorcode)) {
			AL_PRINT("failed to ASM_unregister_sound(), asm_handle(%d), asm_event(%d), error(%x)\n", data->asm_handle, data->asm_event, errorcode);
		}
	}
#endif

	free(data);
	device->ExtraData = NULL;

	func_out();
}

static ALCboolean avsystem_open_capture(ALCdevice *device, const ALCchar *deviceName, ALCuint frequency, ALCenum format, ALCsizei SampleSize)
{
	func_in();
	(void)device;
	(void)deviceName;
	func_out();
	return ALC_FALSE;
}

static void avsystem_close_capture(ALCdevice *device)
{
	func_in();
	(void)device;
	func_out();
}

static void avsystem_start_capture(ALCdevice *pDevice)
{
	func_in();
	(void)pDevice;
	func_out();
}

static void avsystem_stop_capture(ALCdevice *pDevice)
{
	func_in();
	(void)pDevice;
	func_out();
}

static void avsystem_capture_samples(ALCdevice *pDevice, ALCvoid *pBuffer, ALCuint lSamples)
{
	func_in();
	(void)pDevice;
	(void)pBuffer;
	(void)lSamples;
	func_out();
}

static ALCuint avsystem_available_samples(ALCdevice *pDevice)
{
	func_in();
	(void)pDevice;
	return 0;
	func_out();
}

BackendFuncs avsys_funcs = {
    avsystem_open_playback,
    avsystem_close_playback,
    avsystem_reset_playback,
    avsystem_stop_playback,
    avsystem_open_capture,
    avsystem_close_capture,
    avsystem_start_capture,
    avsystem_stop_capture,
    avsystem_capture_samples,
    avsystem_available_samples,
};

void alc_avsystem_init(BackendFuncs *func_list)
{
	func_in();
	*func_list = avsys_funcs;
	func_out();
}

void alc_avsystem_deinit(void)
{
	func_in();
	func_out();
}

void alc_avsystem_probe(int type)
{
	if(type == DEVICE_PROBE)
		AppendDeviceList(avsystem_Device);
	else if(type == ALL_DEVICE_PROBE)
		AppendAllDeviceList(avsystem_Device);
	else if(type == CAPTURE_DEVICE_PROBE)
		AppendCaptureDeviceList(avsystem_Device);

}

ALCboolean alcDeviceSuspend_avsystem(ALCdevice *device)
{
	int errorcode;

	func_in();

	if (device == NULL)
		return ALC_FALSE;

	avsys_data *data = (avsys_data*)device->ExtraData;
	if (data == NULL)
		return ALC_FALSE;

	AL_PRINT("avsys: %x %x %d %d %d\n", device, data, data->thread, data->mix_data, data->handle);

	if(data->thread) {
		data->killNow = 1;
		StopThread(data->thread);
		AL_PRINT("Thread Stopped\n");
		data->thread = NULL;
	}

	if (data->mix_data) {
		free(data->mix_data);
		data->mix_data = NULL;
	}

	if (data->handle != NULL) {
		avsys_audio_drain(data->handle);
		avsys_audio_close(data->handle);
		AL_PRINT("avsys_audio_close:%d", data->handle);
		data->handle = NULL;
	}

	func_out();

	return ALC_TRUE;
}

ALCboolean alcDeviceResume_avsystem(ALCdevice *device)
{
	ALCboolean ret = ALC_TRUE;
	int BufferSize = 0;

	func_in();
	if (device == NULL) {
		AL_PRINT("alc_device_resume_avsystem() failed:device is null\n");
		return ALC_FALSE;
	}

	avsys_data *data = (avsys_data*)device->ExtraData;
	if (data == NULL) {
	AL_PRINT("alc_device_resume_avsystem() failed:data is null\n");
	return ALC_FALSE;
	}

	if(AVSYS_STATE_SUCCESS != avsys_audio_open(&data->param, &data->handle, &BufferSize)) {
		AL_PRINT("avsys_audio_open() failed\n");
		return ALC_FALSE;
	}
	data->data_size = BufferSize;
	data->killNow = 0;

	ret = avsystem_reset_playback(device);
	if (ret == ALC_FALSE) {
		AL_PRINT("avsystem_reset_playback() failed\n");
		return ALC_FALSE;
	}

	func_out();

	return ALC_TRUE;

}
