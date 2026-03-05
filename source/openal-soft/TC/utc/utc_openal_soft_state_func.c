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
* @file uts_openal_soft_state_func.c
* @brief This is a suit of unit test cases to test openal_soft_state API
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
	{utc_al_enable_p_01, 1},
	{utc_al_enable_n_01, 2},
	{utc_al_disable_p_01, 3},
	{utc_al_disable_n_01, 4},
	{utc_al_is_enabled_p_01, 5},
	{utc_al_is_enabled_p_02, 6},
	{utc_al_is_enabled_n_01, 7},
	{utc_al_get_boolean_p_01, 8},
	{utc_al_get_boolean_p_02, 9},
	{utc_al_get_boolean_p_03, 10},
	{utc_al_get_boolean_p_04, 11},
	{utc_al_get_boolean_n_01, 12},
	{utc_al_get_double_p_01, 13},
	{utc_al_get_double_p_02, 14},
	{utc_al_get_double_p_03, 15},
	{utc_al_get_double_p_04, 16},
	{utc_al_get_double_n_01, 17},
	{utc_al_get_float_p_01, 18},
	{utc_al_get_float_p_02, 19},
	{utc_al_get_float_p_03, 20},
	{utc_al_get_float_p_04, 21},
	{utc_al_get_float_n_01, 22},
	{utc_al_get_integer_p_01, 23},
	{utc_al_get_integer_p_02, 24},
	{utc_al_get_integer_p_03, 25},
	{utc_al_get_integer_p_04, 26},
	{utc_al_get_integer_n_01, 27},
	{utc_al_get_booleanv_p_01, 28},
	{utc_al_get_booleanv_p_02, 29},
	{utc_al_get_booleanv_p_03, 30},
	{utc_al_get_booleanv_p_04, 31},
	{utc_al_get_booleanv_n_01, 32},
	{utc_al_get_booleanv_n_02, 33},
	{utc_al_get_doublev_p_01, 34},
	{utc_al_get_doublev_p_02, 35},
	{utc_al_get_doublev_p_03, 36},
	{utc_al_get_doublev_p_04, 37},
	{utc_al_get_doublev_n_01, 38},
	{utc_al_get_doublev_n_02, 39},
	{utc_al_get_floatv_p_01, 40},
	{utc_al_get_floatv_p_02, 41},
	{utc_al_get_floatv_p_03, 42},
	{utc_al_get_floatv_p_04, 43},
	{utc_al_get_floatv_n_01, 44},
	{utc_al_get_floatv_n_02, 45},
	{utc_al_get_integerv_p_01, 46},
	{utc_al_get_integerv_p_02, 47},
	{utc_al_get_integerv_p_03, 48},
	{utc_al_get_integerv_p_04, 49},
	{utc_al_get_integerv_n_01, 50},
	{utc_al_get_integerv_n_02, 51},
	{utc_al_get_string_p_01, 52},
	{utc_al_get_string_p_02, 53},
	{utc_al_get_string_p_03, 54},
	{utc_al_get_string_p_04, 55},
	{utc_al_get_string_p_05, 56},
	{utc_al_get_string_p_06, 57},
	{utc_al_get_string_p_07, 58},
	{utc_al_get_string_p_08, 59},
	{utc_al_get_string_p_09, 60},
	{utc_al_get_string_p_10, 61},
	{utc_al_get_string_n_01, 62},
	{utc_al_distance_model_p_01, 63},
	{utc_al_distance_model_n_01, 64},
	{utc_al_doppler_factor_p_01, 65},
	{utc_al_doppler_factor_n_01, 66},
	{utc_al_speed_of_sound_p_01, 67},
	{utc_al_speed_of_sound_n_01, 68},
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

static void __initialize_context (void)
{
	ALCdevice *device;
	ALCcontext *context;

	__finalize_context();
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
}

void utc_al_enable_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALenum capability = AL_SOURCE_DISTANCE_MODEL;

	__initialize_context();

	//Target API
	alEnable(capability);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_enable_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALenum capability = INVALID_ENUM;

	__initialize_context();

	//Target API
	alEnable(capability);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_disable_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALenum capability = AL_SOURCE_DISTANCE_MODEL;

	__initialize_context();

	//Target API
	alDisable(capability);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_disable_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALenum capability = INVALID_ENUM;

	__initialize_context();

	//Target API
	alDisable(capability);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_is_enabled_p_01 (void)
{
	ALenum capability = AL_SOURCE_DISTANCE_MODEL;
	ALboolean IsEnabled = AL_FALSE;

	__initialize_context();

	//** case 1: Enable capability & call target API
	//Pre:enable capability
	alEnable(capability);
	//Target API
	IsEnabled = alIsEnabled(capability);
	dts_check_eq(__func__, IsEnabled, AL_TRUE);
}

void utc_al_is_enabled_p_02 (void)
{
	ALenum capability = AL_SOURCE_DISTANCE_MODEL;
	ALboolean IsEnabled = AL_FALSE;

	__initialize_context();

	//** case 2: Disable capability & call target API
	//Pre:disable capability
	alDisable(capability);
	//Target API
	IsEnabled = alIsEnabled(capability);
	dts_check_eq(__func__, IsEnabled, AL_FALSE);
}

void utc_al_is_enabled_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALenum capability = INVALID_ENUM;
	ALboolean IsEnabled = AL_FALSE;

	__initialize_context();

	//Target API
	IsEnabled = alIsEnabled(capability);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_boolean_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API - case 1
	data = alGetBoolean(AL_DOPPLER_FACTOR);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_boolean_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API - case 2
	data = alGetBoolean(AL_DOPPLER_VELOCITY);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_boolean_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API - case 3
	data = alGetBoolean(AL_SPEED_OF_SOUND);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_boolean_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API - case 4
	data = alGetBoolean(AL_DISTANCE_MODEL);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_boolean_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API
	data = alGetBoolean(INVALID_ENUM);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_double_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0.0;

	__initialize_context();

	//Target API - case 1
	data = alGetDouble(AL_DOPPLER_FACTOR);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_double_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0.0;

	__initialize_context();

	//Target API - case 2
	data = alGetDouble(AL_DOPPLER_VELOCITY);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_double_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0.0;

	__initialize_context();

	//Target API - case 3
	data = alGetDouble(AL_SPEED_OF_SOUND);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_double_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0.0;

	__initialize_context();

	//Target API - case 4
	data = alGetDouble(AL_DISTANCE_MODEL);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_double_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0.0;

	__initialize_context();

	//Target API
	data = alGetDouble(INVALID_ENUM);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_float_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API - case 1
	data = alGetFloat(AL_DOPPLER_FACTOR);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_float_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API - case 2
	data = alGetFloat(AL_DOPPLER_VELOCITY);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_float_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API - case 3
	data = alGetFloat(AL_SPEED_OF_SOUND);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_float_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API - case 4
	data = alGetFloat(AL_DISTANCE_MODEL);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_float_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API
	data = alGetFloat(INVALID_ENUM);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_integer_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API - case 1
	data = alGetInteger(AL_DOPPLER_FACTOR);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_integer_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API - case 2
	data = alGetInteger(AL_DOPPLER_VELOCITY);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_integer_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API - case 3
	data = alGetInteger(AL_SPEED_OF_SOUND);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_integer_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API - case 4
	data = alGetInteger(AL_DISTANCE_MODEL);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_integer_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API
	data = alGetInteger(INVALID_ENUM);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_booleanv_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API - case 1
	alGetBooleanv(AL_DOPPLER_FACTOR, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_booleanv_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API - case 2
	alGetBooleanv(AL_DOPPLER_VELOCITY, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_booleanv_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API - case 3
	alGetBooleanv(AL_SPEED_OF_SOUND, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_booleanv_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API - case 4
	alGetBooleanv(AL_DISTANCE_MODEL, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_booleanv_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean data = AL_FALSE;

	__initialize_context();

	//Target API
	alGetBooleanv(INVALID_ENUM, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_booleanv_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALboolean *pdata = NULL;

	__initialize_context();

	//Target API
	alGetBooleanv(AL_DOPPLER_FACTOR, pdata);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_get_doublev_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0;

	__initialize_context();

	//Target API - case 1
	alGetDoublev(AL_DOPPLER_FACTOR, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_doublev_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0;

	__initialize_context();

	//Target API - case 2
	alGetDoublev(AL_DOPPLER_VELOCITY, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_doublev_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0;

	__initialize_context();

	//Target API - case 3
	alGetDoublev(AL_SPEED_OF_SOUND, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_doublev_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0;

	__initialize_context();

	//Target API - case 4
	alGetDoublev(AL_DISTANCE_MODEL, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_doublev_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble data = 0;

	__initialize_context();

	//Target API
	alGetDoublev(INVALID_ENUM, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_doublev_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALdouble *pdata = NULL;

	__initialize_context();

	//Target API
	alGetDoublev(AL_DOPPLER_FACTOR, pdata);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_get_floatv_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API - case 1
	alGetFloatv(AL_DOPPLER_FACTOR, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_floatv_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API - case 2
	alGetFloatv(AL_DOPPLER_VELOCITY, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_floatv_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API - case 3
	alGetFloatv(AL_SPEED_OF_SOUND, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_floatv_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API - case 4
	alGetFloatv(AL_DISTANCE_MODEL, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_floatv_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat data = 0.0f;

	__initialize_context();

	//Target API
	alGetFloatv(INVALID_ENUM, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_floatv_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat *pdata = NULL;

	__initialize_context();

	//Target API
	alGetFloatv(AL_DOPPLER_FACTOR, pdata);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_get_integerv_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API - case 1
	alGetIntegerv(AL_DOPPLER_FACTOR, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_integerv_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API - case 2
	alGetIntegerv(AL_DOPPLER_VELOCITY, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_integerv_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API - case 3
	alGetIntegerv(AL_SPEED_OF_SOUND, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_integerv_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API - case 4
	alGetIntegerv(AL_DISTANCE_MODEL, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_integerv_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint data = 0;

	__initialize_context();

	//Target API
	alGetIntegerv(INVALID_ENUM, &data);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_get_integerv_n_02 (void)
{
	ALenum res = AL_NO_ERROR;
	ALint *pdata = NULL;

	__initialize_context();

	//Target API
	alGetIntegerv(AL_DOPPLER_FACTOR, pdata);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_get_string_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 1
	str = alGetString(AL_VENDOR);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_p_02 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 2
	str = alGetString(AL_VERSION);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_p_03 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 3
	str = alGetString(AL_RENDERER);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_p_04 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 4
	str = alGetString(AL_EXTENSIONS);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_p_05 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 5
	str = alGetString(AL_NO_ERROR);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_p_06 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 6
	str = alGetString(AL_INVALID_NAME);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_p_07 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 7
	str = alGetString(AL_INVALID_ENUM);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_p_08 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 8
	str = alGetString(AL_INVALID_VALUE);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_p_09 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 9
	str = alGetString(AL_INVALID_OPERATION);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_p_10 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API - case 10
	str = alGetString(AL_OUT_OF_MEMORY);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_get_string_n_01 (void)
{
	ALenum res = AL_NO_ERROR;
	const ALchar *str = NULL;

	__initialize_context();

	//Target API
	str = alGetString(INVALID_ENUM);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_ENUM);
}

void utc_al_distance_model_p_01 (void)
{
	ALenum res = AL_NO_ERROR;

	__initialize_context();

	//Target API
	alDistanceModel(AL_LINEAR_DISTANCE);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_distance_model_n_01 (void)
{
	ALenum res = AL_NO_ERROR;

	__initialize_context();

	//Target API
	alDistanceModel(INVALID_ENUM);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_doppler_factor_p_01 (void)
{
	ALenum res = AL_NO_ERROR;

	__initialize_context();

	//Target API
	alDopplerFactor(1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_doppler_factor_n_01 (void)
{
	ALenum res = AL_NO_ERROR;

	__initialize_context();

	//Target API
	alDopplerFactor(-0.1f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

void utc_al_speed_of_sound_p_01 (void)
{
	ALenum res = AL_NO_ERROR;
	ALfloat speed = 0.0f;

	__initialize_context();

	//Pre:To get float value of sound speed
	speed = alGetFloat(AL_SPEED_OF_SOUND);

	//Target API
	alSpeedOfSound(speed);
	res = alGetError();
	dts_check_eq(__func__, res, AL_NO_ERROR);
}

void utc_al_speed_of_sound_n_01 (void)
{
	ALenum res = AL_NO_ERROR;

	__initialize_context();

	//Target API
	alSpeedOfSound(-1.0f);
	res = alGetError();
	dts_check_eq(__func__, res, AL_INVALID_VALUE);
}

/** @} */
