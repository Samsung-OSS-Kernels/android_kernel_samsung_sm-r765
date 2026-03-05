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
* @file uts_openal_soft_listener_func.c
* @brief This is a suit of unit test cases to test openal_soft_listener API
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
	{utc_al_listenerf_p_01, 1},
	{utc_al_listenerf_p_02, 2},
	{utc_al_listenerf_n_01, 3},
	{utc_al_listenerf_n_02, 4},
	{utc_al_listenerf_n_03, 5},
	{utc_al_listener3f_p_01, 6},
	{utc_al_listener3f_p_02, 7},
	{utc_al_listener3f_p_03, 8},
	{utc_al_listener3f_p_04, 9},
	{utc_al_listener3f_n_01, 10},
	{utc_al_listenerfv_p_01, 11},
	{utc_al_listenerfv_p_02, 12},
	{utc_al_listenerfv_p_03, 13},
	{utc_al_listenerfv_p_04, 14},
	{utc_al_listenerfv_p_05, 15},
	{utc_al_listenerfv_p_06, 16},
	{utc_al_listenerfv_p_07, 17},
	{utc_al_listenerfv_p_08, 18},
	{utc_al_listenerfv_n_01, 19},
	{utc_al_listenerfv_n_02, 20},
	{utc_al_listenerfv_n_03, 21},
	{utc_al_listenerfv_n_04, 22},
	{utc_al_listeneri_n_01, 23},
	{utc_al_listener3i_p_01, 24},
	{utc_al_listener3i_p_02, 25},
	{utc_al_listener3i_p_03, 26},
	{utc_al_listener3i_p_04, 27},
	{utc_al_listener3i_n_01, 28},
	{utc_al_listeneriv_p_01, 29},
	{utc_al_listeneriv_p_02, 30},
	{utc_al_listeneriv_p_03, 31},
	{utc_al_listeneriv_p_04, 32},
	{utc_al_listeneriv_p_05, 33},
	{utc_al_listeneriv_p_06, 34},
	{utc_al_listeneriv_n_01, 35},
	{utc_al_listeneriv_n_02, 36},
	{utc_al_get_listenerf_p_01, 37},
	{utc_al_get_listenerf_p_02, 38},
	{utc_al_get_listenerf_n_01, 39},
	{utc_al_get_listenerf_n_02, 40},
	{utc_al_get_listener3f_p_01, 41},
	{utc_al_get_listener3f_p_02, 42},
	{utc_al_get_listener3f_n_01, 43},
	{utc_al_get_listener3f_n_02, 44},
	{utc_al_get_listenerfv_p_01, 45},
	{utc_al_get_listenerfv_p_02, 46},
	{utc_al_get_listenerfv_p_03, 47},
	{utc_al_get_listenerfv_p_04, 48},
	{utc_al_get_listenerfv_p_05, 49},
	{utc_al_get_listenerfv_n_01, 50},
	{utc_al_get_listenerfv_n_02, 51},
	{utc_al_get_listener3i_p_01, 52},
	{utc_al_get_listener3i_p_02, 53},
	{utc_al_get_listener3i_n_01, 54},
	{utc_al_get_listener3i_n_02, 55},
	{utc_al_get_listeneriv_p_01, 56},
	{utc_al_get_listeneriv_p_02, 57},
	{utc_al_get_listeneriv_p_03, 58},
	{utc_al_get_listeneriv_n_01, 59},
	{utc_al_get_listeneriv_n_02, 60},
	{NULL, 0}
};

static void __initialize_context (void)
{
	ALCdevice *device;
	ALCcontext *context;

	device = alcOpenDevice(NULL);
	if (device == NULL) {
		return;
	}
	context = alcCreateContext(device, NULL);
	if (context == NULL) {
		alcCloseDevice(device);
		return;
	}
	if (!alcMakeContextCurrent(context))
	{
		alcDestroyContext(context);
		alcCloseDevice(device);
		return;
	}
	alGetError();
}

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
	__initialize_context();
}

/* Clean up function for each test purpose */
void
cleanup ()
{
	__finalize_context();
}

void utc_al_listenerf_p_01 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListenerf(AL_GAIN, 1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerf_p_02 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListenerf(AL_METERS_PER_UNIT, 1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerf_n_01 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListenerf(AL_GAIN, -1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_listenerf_n_02 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListenerf(AL_METERS_PER_UNIT, 0.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_listenerf_n_03 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListenerf(INVALID_ENUM, 0.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_listener3f_p_01 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3f(AL_POSITION, 1.0f, 1.0f, 1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listener3f_p_02 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3f(AL_POSITION, -1.0f, -1.0f, -1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listener3f_p_03 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3f(AL_VELOCITY, 1.0f, 1.0f, 1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listener3f_p_04 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3f(AL_VELOCITY, -1.0f, -1.0f, -1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listener3f_n_01 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3f(INVALID_ENUM, 1.0f, 1.0f, 1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_listenerfv_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values = 1.0f;

	//Target API call
	alListenerfv(AL_GAIN, &values);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerfv_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values = 1.0f;

	//Target API call
	alListenerfv(AL_METERS_PER_UNIT, &values);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerfv_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values[] = {1.0f, 1.0f, 1.0f};

	//Target API call
	alListenerfv(AL_POSITION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerfv_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values[] = {-1.0f, -1.0f, -1.0f};

	//Target API call
	alListenerfv(AL_POSITION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerfv_p_05 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values[] = {1.0f, 1.0f, 1.0f};

	//Target API call
	alListenerfv(AL_VELOCITY, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerfv_p_06 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values[] = {-1.0f, -1.0f, -1.0f};

	//Target API call
	alListenerfv(AL_VELOCITY, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerfv_p_07 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values[] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};

	//Target API call
	alListenerfv(AL_ORIENTATION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerfv_p_08 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values[] = {-1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f};

	//Target API call
	alListenerfv(AL_ORIENTATION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listenerfv_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values = -1.0f;

	//Target API call
	alListenerfv(AL_GAIN, &values);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_listenerfv_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values = 0.0f;

	//Target API call
	alListenerfv(AL_METERS_PER_UNIT, &values);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_listenerfv_n_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values = 1.0f;

	//Target API call
	alListenerfv(INVALID_ENUM, &values);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_listenerfv_n_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat *pvalues = NULL;

	//Target API call
	alListenerfv(AL_GAIN, pvalues);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_listeneri_n_01 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListeneri(INVALID_ENUM, 1);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_listener3i_p_01 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3i(AL_POSITION, 1, 1, 1);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listener3i_p_02 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3i(AL_POSITION, -1, -1, -1);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listener3i_p_03(void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3i(AL_VELOCITY, 1, 1, 1);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listener3i_p_04 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3i(AL_VELOCITY, -1, -1, -1);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listener3i_n_01 (void)
{
	ALenum res = AL_NO_ERROR;

	//Target API call
	alListener3i(INVALID_ENUM, 1, 1, 1);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_listeneriv_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {1, 1, 1};

	//Target API call
	alListeneriv(AL_POSITION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listeneriv_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {-1, -1, -1};

	//Target API call
	alListeneriv(AL_POSITION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listeneriv_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {1, 1, 1};

	//Target API call
	alListeneriv(AL_VELOCITY, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listeneriv_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {-1, -1, -1};

	//Target API call
	alListeneriv(AL_VELOCITY, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listeneriv_p_05 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {1, 1, 1, 1, 1, 1};

	//Target API call
	alListeneriv(AL_ORIENTATION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listeneriv_p_06 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {-1, -1, -1, -1, -1, -1};

	//Target API call
	alListeneriv(AL_ORIENTATION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_listeneriv_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values = 1;

	//Target API call
	alListeneriv(INVALID_ENUM, &values);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_listeneriv_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint *pvalues = NULL;

	//Target API call
	alListeneriv(AL_POSITION, pvalues);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_get_listenerf_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat value = 0.0f;

	//Target API call
	alGetListenerf(AL_GAIN, &value);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listenerf_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat value = 0.0f;

	//Target API call
	alGetListenerf(AL_METERS_PER_UNIT, &value);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listenerf_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat value = 0.0f;

	//Target API call
	alGetListenerf(INVALID_ENUM, &value);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_listenerf_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat *pvalue = NULL;

	//Target API call
	alGetListenerf(AL_GAIN, pvalue);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_get_listener3f_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat v1 = 0.0f;
	ALfloat v2 = 0.0f;
	ALfloat v3 = 0.0f;

	//Target API call
	alGetListener3f(AL_POSITION, &v1, &v2, &v3);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listener3f_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat v1 = 0.0f;
	ALfloat v2 = 0.0f;
	ALfloat v3 = 0.0f;

	//Target API call
	alGetListener3f(AL_VELOCITY, &v1, &v2, &v3);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listener3f_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat v1 = 0.0f;
	ALfloat v2 = 0.0f;
	ALfloat v3 = 0.0f;

	//Target API call
	alGetListener3f(INVALID_ENUM, &v1, &v2, &v3);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_listener3f_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat *pv1 = NULL;
	ALfloat *pv2 = NULL;
	ALfloat *pv3 = NULL;

	//Target API call
	alGetListener3f(AL_POSITION, pv1, pv2, pv3);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_get_listenerfv_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values = 0.0f;

	//Target API call
	alGetListenerfv(AL_GAIN, &values);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listenerfv_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values = 0.0f;

	//Target API call
	alGetListenerfv(AL_METERS_PER_UNIT, &values);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listenerfv_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values[] = {0.0f, 0.0f, 0.0f};

	//Target API call
	alGetListenerfv(AL_POSITION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listenerfv_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values[] = {0.0f, 0.0f, 0.0f};

	//Target API call
	alGetListenerfv(AL_VELOCITY, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listenerfv_p_05 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values[] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

	//Target API call
	alGetListenerfv(AL_ORIENTATION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listenerfv_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat values = 0.0f;

	//Target API call
	alGetListenerfv(INVALID_ENUM, &values);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_listenerfv_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat *pvalues = NULL;

	//Target API call
	alGetListenerfv(AL_GAIN, pvalues);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_get_listener3i_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint v1 = 0;
	ALint v2 = 0;
	ALint v3 = 0;

	//Target API call
	alGetListener3i(AL_POSITION, &v1, &v2, &v3);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listener3i_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint v1 = 0;
	ALint v2 = 0;
	ALint v3 = 0;

	//Target API call
	alGetListener3i(AL_VELOCITY, &v1, &v2, &v3);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listener3i_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint v1 = 0;
	ALint v2 = 0;
	ALint v3 = 0;

	//Target API call
	alGetListener3i(INVALID_ENUM, &v1, &v2, &v3);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_listener3i_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint *pv1 = NULL;
	ALint *pv2 = NULL;
	ALint *pv3 = NULL;

	//Target API call
	alGetListener3i(AL_POSITION, pv1, pv2, pv3);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_get_listeneriv_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {0, 0, 0};

	//Target API call
	alGetListeneriv(AL_POSITION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listeneriv_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {0, 0, 0};

	//Target API call
	alGetListeneriv(AL_VELOCITY, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listeneriv_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {0, 0, 0, 0, 0, 0};

	//Target API call
	alGetListeneriv(AL_ORIENTATION, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_listeneriv_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint values[] = {0, 0, 0};

	//Target API call
	alGetListeneriv(INVALID_ENUM, &values[0]);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_listeneriv_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint *pvalues = NULL;

	//Target API call
	alGetListeneriv(AL_POSITION, pvalues);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

/** @} */
