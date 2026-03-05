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


/**
* @file uts_openal_soft_context_func.c
* @brief This is a suit of unit test cases to test openal_soft_context API
* @author Hyunseok Lee (hs7388.lee@samsung.com)
* @version Initial Creation Version 0.1
* @date 2012.04.09
*/


#include "utc_openal_soft.h"


///////////////////////////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////////////////////////
// Declare the global variables and registers and Internal Funntions
//-------------------------------------------------------------------------------------------------

struct tet_testlist tet_testlist[] = {
	{utc_alc_open_device_p_01, 1},
	{utc_alc_close_device_p_01, 2},
	{utc_alc_close_device_n_01, 3},
	{utc_alc_create_context_p_01, 4},
	{utc_alc_create_context_n_01, 5},
	{utc_alc_make_context_current_p_01, 6},
	{utc_alc_make_context_current_n_01, 7},
	{utc_alc_process_context_p_01, 8},
	{utc_alc_suspend_context_p_01, 9},
	{utc_alc_destroy_context_p_01, 10},
	{utc_alc_destroy_context_n_01, 11},
	{utc_alc_get_current_context_p_01, 12},
	{utc_alc_get_contexts_device_p_01, 13},
	{utc_alc_get_contexts_device_n_01, 14},
	{NULL, 0}
};

static void __finalize_context (void)
{
	ALCdevice *device;
	ALCcontext *context;

	context = alcGetCurrentContext();
	device = alcGetContextsDevice(context);
	alcMakeContextCurrent(NULL);
	alcDestroyContext(context);
	alcCloseDevice(device);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/* Initialize TCM data structures */

/* Start up function for each test purpose */
void
startup ()
{
}

/* Clean up function for each test purpose */
void
cleanup ()
{
	__finalize_context();
}

static const char *devs = NULL;

void utc_alc_open_device_p_01 (void)
{
	ALCdevice *device = NULL;

	__finalize_context();

	//Target API
	device = alcOpenDevice(devs);
	dts_check_ne(__func__, device, NULL);
}

void utc_alc_close_device_p_01 (void)
{
	ALCdevice *device = NULL;
	ALCboolean res = ALC_FALSE;

	__finalize_context();

	device = alcOpenDevice(devs);

	//Target API
	res = alcCloseDevice(device);
	dts_check_eq(__func__, res, ALC_TRUE);
}

void utc_alc_close_device_n_01 (void)
{
	ALCdevice *device = (ALCdevice *)0x867;;
	ALCboolean res = ALC_FALSE;

	__finalize_context();

	//Target API
	res = alcCloseDevice(device);
	dts_check_eq(__func__, res, ALC_FALSE);
}

void utc_alc_create_context_p_01 (void)
{
	ALCcontext *context = NULL;
	ALCdevice *device = NULL;

	__finalize_context();

	device = alcOpenDevice(devs);

	//Target API
	context = alcCreateContext(device, NULL);
	dts_check_ne(__func__, context, NULL);
}

void utc_alc_create_context_n_01 (void)
{
	ALCcontext *context = NULL;
	ALCdevice *device = (ALCdevice *)0x789;

	__finalize_context();

	//Target API
	context = alcCreateContext(device, NULL);
	dts_check_eq(__func__, context, NULL);
}

void utc_alc_make_context_current_p_01 (void)
{
	ALCcontext *context = NULL;
	ALCdevice *device = NULL;
	ALCboolean res = ALC_FALSE;

	__finalize_context();

	device = alcOpenDevice(devs);
	context = alcCreateContext(device, NULL);

	//Target API
	res = alcMakeContextCurrent(context);
	dts_check_eq(__func__, res, ALC_TRUE);
}

void utc_alc_make_context_current_n_01 (void)
{
	ALCcontext *context = (ALCcontext *)0x897;
	ALCboolean res = ALC_FALSE;

	__finalize_context();

	//Target API
	res = alcMakeContextCurrent(context);
	dts_check_eq(__func__, res, ALC_FALSE);
}

void utc_alc_process_context_p_01 (void)
{
	ALCcontext *context = NULL;
	ALCdevice *device = NULL;
	ALCenum res = ALC_NO_ERROR;

	__finalize_context();

	device = alcOpenDevice(devs);
	context = alcCreateContext(device, NULL);
	alcMakeContextCurrent(context);

	//Target API
	alcProcessContext(context);
	res = alcGetError(device);
	dts_check_eq(__func__, res, ALC_NO_ERROR);
}

void utc_alc_suspend_context_p_01 (void)
{
	ALCcontext *context = NULL;
	ALCdevice *device = NULL;
	ALCenum res = ALC_NO_ERROR;

	__finalize_context();

	device = alcOpenDevice(devs);
	context = alcCreateContext(device, NULL);
	alcMakeContextCurrent(context);
	alcProcessContext(context);

	//Target API
	alcSuspendContext(context);
	res = alcGetError(device);
	dts_check_eq(__func__, res, ALC_NO_ERROR);
}

void utc_alc_destroy_context_p_01 (void)
{
	ALCcontext *context = NULL;
	ALCdevice *device = NULL;
	ALCenum res = ALC_NO_ERROR;

	__finalize_context();

	device = alcOpenDevice(devs);
	context = alcCreateContext(device, NULL);
	alcMakeContextCurrent(context);
	alcProcessContext(context);
	alcSuspendContext(context);
	alcMakeContextCurrent(NULL);

	//Target API
	alcDestroyContext(context);
	res = alcGetError(device);
	dts_check_eq(__func__, res, ALC_NO_ERROR);
}

void utc_alc_destroy_context_n_01 (void)
{
	ALCcontext *context = (ALCcontext *) 0x897;
	ALCenum res = ALC_NO_ERROR;

	__finalize_context();

	//Target API
	alcDestroyContext(context);
	res = alcGetError(NULL);
	dts_check_eq(__func__, res, ALC_INVALID_CONTEXT);
}

void utc_alc_get_current_context_p_01 (void)
{
	ALCcontext *context = NULL;
	ALCdevice *device = NULL;
	ALCenum res = ALC_NO_ERROR;

	__finalize_context();

	device = alcOpenDevice(devs);
	context = alcCreateContext(device, NULL);
	alcMakeContextCurrent(context);
	alcProcessContext(context);

	//Target API
	context = alcGetCurrentContext();
	res = alcGetError(device);
	dts_check_eq(__func__, res, ALC_NO_ERROR);
}

void utc_alc_get_contexts_device_p_01 (void)
{
	ALCcontext *context = NULL;
	ALCdevice *device = NULL;
	ALCenum res = ALC_NO_ERROR;

	__finalize_context();

	device = alcOpenDevice(devs);
	context = alcCreateContext(device, NULL);
	alcMakeContextCurrent(context);

	//Target API
	device = alcGetContextsDevice(context);
	res = alcGetError(device);
	dts_check_eq(__func__, res, ALC_NO_ERROR);
}

void utc_alc_get_contexts_device_n_01 (void)
{
	ALCcontext *context = (ALCcontext *) 0x897;
	ALCdevice *device = NULL;
	ALCenum res = ALC_NO_ERROR;

	__finalize_context();

	device = alcOpenDevice(devs);

	//Target API
	device = alcGetContextsDevice(context);
	res = alcGetError(device);
	dts_check_eq(__func__, res, ALC_INVALID_CONTEXT);
}

/** @} */
