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
* @file		utc_openal_soft.h
* @brief	This is a suite of unit test cases for openal-soft APIs.
* @author	Hyunseok Lee(hs7388.lee@samsung.com)
* @version	Initial Creation V0.1
* @date		2012.04.09
*/


#ifndef UTC_OPENAL_SOFT_H
#define UTC_OPENAL_SOFT_H


#include <al.h>
#include <alc.h>
#include <alext.h>
#include <stdio.h>
#include <string.h>
#include <tet_api.h>
#include <unistd.h>

#define INVALID_ENUM 0xff

void startup();
void cleanup();

void (*tet_startup)() = startup;
void (*tet_cleanup)() = cleanup;


/* state functions */
void utc_al_enable_p_01 (void);
void utc_al_enable_n_01 (void);
void utc_al_disable_p_01 (void);
void utc_al_disable_n_01 (void);
void utc_al_is_enabled_p_01 (void);
void utc_al_is_enabled_p_02 (void);
void utc_al_is_enabled_n_01 (void);
void utc_al_get_boolean_p_01 (void);
void utc_al_get_boolean_p_02 (void);
void utc_al_get_boolean_p_03 (void);
void utc_al_get_boolean_p_04 (void);
void utc_al_get_boolean_n_01 (void);
void utc_al_get_double_p_01 (void);
void utc_al_get_double_p_02 (void);
void utc_al_get_double_p_03 (void);
void utc_al_get_double_p_04 (void);
void utc_al_get_double_n_01 (void);
void utc_al_get_float_p_01 (void);
void utc_al_get_float_p_02 (void);
void utc_al_get_float_p_03 (void);
void utc_al_get_float_p_04 (void);
void utc_al_get_float_n_01 (void);
void utc_al_get_integer_p_01 (void);
void utc_al_get_integer_p_02 (void);
void utc_al_get_integer_p_03 (void);
void utc_al_get_integer_p_04 (void);
void utc_al_get_integer_n_01 (void);
void utc_al_get_booleanv_p_01 (void);
void utc_al_get_booleanv_p_02 (void);
void utc_al_get_booleanv_p_03 (void);
void utc_al_get_booleanv_p_04 (void);
void utc_al_get_booleanv_n_01 (void);
void utc_al_get_booleanv_n_02 (void);
void utc_al_get_doublev_p_01 (void);
void utc_al_get_doublev_p_02 (void);
void utc_al_get_doublev_p_03 (void);
void utc_al_get_doublev_p_04 (void);
void utc_al_get_doublev_n_01 (void);
void utc_al_get_doublev_n_02 (void);
void utc_al_get_floatv_p_01 (void);
void utc_al_get_floatv_p_02 (void);
void utc_al_get_floatv_p_03 (void);
void utc_al_get_floatv_p_04 (void);
void utc_al_get_floatv_n_01 (void);
void utc_al_get_floatv_n_02 (void);
void utc_al_get_integerv_p_01 (void);
void utc_al_get_integerv_p_02 (void);
void utc_al_get_integerv_p_03 (void);
void utc_al_get_integerv_p_04 (void);
void utc_al_get_integerv_n_01 (void);
void utc_al_get_integerv_n_02 (void);
void utc_al_get_string_p_01 (void);
void utc_al_get_string_p_02 (void);
void utc_al_get_string_p_03 (void);
void utc_al_get_string_p_04 (void);
void utc_al_get_string_p_05 (void);
void utc_al_get_string_p_06 (void);
void utc_al_get_string_p_07 (void);
void utc_al_get_string_p_08 (void);
void utc_al_get_string_p_09 (void);
void utc_al_get_string_p_10 (void);
void utc_al_get_string_n_01 (void);
void utc_al_distance_model_p_01 (void);
void utc_al_distance_model_n_01 (void);
void utc_al_distance_model_n_02 (void);
void utc_al_doppler_factor_p_01 (void);
void utc_al_doppler_factor_n_01 (void);
void utc_al_doppler_factor_n_02 (void);
void utc_al_speed_of_sound_p_01 (void);
void utc_al_speed_of_sound_n_01 (void);
void utc_al_speed_of_sound_n_02 (void);

/* context functions */
void utc_alc_open_device_p_01 (void);
void utc_alc_close_device_p_01 (void);
void utc_alc_close_device_n_01 (void);
void utc_alc_create_context_p_01 (void);
void utc_alc_create_context_n_01 (void);
void utc_alc_make_context_current_p_01 (void);
void utc_alc_make_context_current_n_01 (void);
void utc_alc_process_context_p_01 (void);
void utc_alc_suspend_context_p_01 (void);
void utc_alc_destroy_context_p_01 (void);
void utc_alc_destroy_context_n_01 (void);
void utc_alc_get_current_context_p_01 (void);
void utc_alc_get_contexts_device_p_01 (void);
void utc_alc_get_contexts_device_n_01 (void);

/* listener functions */
void utc_al_listenerf_p_01 (void);
void utc_al_listenerf_p_02 (void);
void utc_al_listenerf_n_01 (void);
void utc_al_listenerf_n_02 (void);
void utc_al_listenerf_n_03 (void);
void utc_al_listener3f_p_01 (void);
void utc_al_listener3f_p_02 (void);
void utc_al_listener3f_p_03 (void);
void utc_al_listener3f_p_04 (void);
void utc_al_listener3f_n_01 (void);
void utc_al_listenerfv_p_01 (void);
void utc_al_listenerfv_p_02 (void);
void utc_al_listenerfv_p_03 (void);
void utc_al_listenerfv_p_04 (void);
void utc_al_listenerfv_p_05 (void);
void utc_al_listenerfv_p_06 (void);
void utc_al_listenerfv_p_07 (void);
void utc_al_listenerfv_p_08 (void);
void utc_al_listenerfv_n_01 (void);
void utc_al_listenerfv_n_02 (void);
void utc_al_listenerfv_n_03 (void);
void utc_al_listenerfv_n_04 (void);
void utc_al_listeneri_n_01 (void);
void utc_al_listener3i_p_01 (void);
void utc_al_listener3i_p_02 (void);
void utc_al_listener3i_p_03 (void);
void utc_al_listener3i_p_04 (void);
void utc_al_listener3i_n_01 (void);
void utc_al_listeneriv_p_01 (void);
void utc_al_listeneriv_p_02 (void);
void utc_al_listeneriv_p_03 (void);
void utc_al_listeneriv_p_04 (void);
void utc_al_listeneriv_p_05 (void);
void utc_al_listeneriv_p_06 (void);
void utc_al_listeneriv_n_01 (void);
void utc_al_listeneriv_n_02 (void);
void utc_al_get_listenerf_p_01 (void);
void utc_al_get_listenerf_p_02 (void);
void utc_al_get_listenerf_n_01 (void);
void utc_al_get_listenerf_n_02 (void);
void utc_al_get_listener3f_p_01 (void);
void utc_al_get_listener3f_p_02 (void);
void utc_al_get_listener3f_n_01 (void);
void utc_al_get_listener3f_n_02 (void);
void utc_al_get_listenerfv_p_01 (void);
void utc_al_get_listenerfv_p_02 (void);
void utc_al_get_listenerfv_p_03 (void);
void utc_al_get_listenerfv_p_04 (void);
void utc_al_get_listenerfv_p_05 (void);
void utc_al_get_listenerfv_n_01 (void);
void utc_al_get_listenerfv_n_02 (void);
void utc_al_get_listener3i_p_01 (void);
void utc_al_get_listener3i_p_02 (void);
void utc_al_get_listener3i_n_01 (void);
void utc_al_get_listener3i_n_02 (void);
void utc_al_get_listeneriv_p_01 (void);
void utc_al_get_listeneriv_p_02 (void);
void utc_al_get_listeneriv_p_03 (void);
void utc_al_get_listeneriv_n_01 (void);
void utc_al_get_listeneriv_n_02 (void);

/* buffer functions */
void utc_al_gen_buffers_p_01 (void);
void utc_al_gen_buffers_n_01 (void);
void utc_al_delete_buffers_p_01 (void);
void utc_al_delete_buffers_n_01 (void);
void utc_al_is_buffer_p_01 (void);
void utc_al_bufferf_n_01 (void);
void utc_al_bufferf_n_02 (void);
void utc_al_buffer3f_n_01 (void);
void utc_al_buffer3f_n_02 (void);
void utc_al_bufferfv_n_01 (void);
void utc_al_bufferfv_n_02 (void);
void utc_al_bufferfv_n_03 (void);
void utc_al_bufferi_n_01 (void);
void utc_al_bufferi_n_02 (void);
void utc_al_buffer3i_n_01 (void);
void utc_al_buffer3i_n_02 (void);
void utc_al_bufferiv_p_01 (void);
void utc_al_bufferiv_n_01 (void);
void utc_al_bufferiv_n_02 (void);
void utc_al_bufferiv_n_03 (void);
void utc_al_get_bufferf_n_01 (void);
void utc_al_get_bufferf_n_02 (void);
void utc_al_get_bufferf_n_03 (void);
void utc_al_get_buffer3f_n_01 (void);
void utc_al_get_buffer3f_n_02 (void);
void utc_al_get_buffer3f_n_03 (void);
void utc_al_get_bufferfv_n_01 (void);
void utc_al_get_bufferfv_n_02 (void);
void utc_al_get_bufferfv_n_03 (void);
void utc_al_get_bufferi_p_01 (void);
void utc_al_get_bufferi_p_02 (void);
void utc_al_get_bufferi_p_03 (void);
void utc_al_get_bufferi_p_04 (void);
void utc_al_get_bufferi_n_01 (void);
void utc_al_get_bufferi_n_02 (void);
void utc_al_get_bufferi_n_03 (void);
void utc_al_get_buffer3i_n_01 (void);
void utc_al_get_buffer3i_n_02 (void);
void utc_al_get_buffer3i_n_03 (void);
void utc_al_get_bufferiv_p_01 (void);
void utc_al_get_bufferiv_p_02 (void);
void utc_al_get_bufferiv_p_03 (void);
void utc_al_get_bufferiv_p_04 (void);
void utc_al_get_bufferiv_p_05 (void);
void utc_al_get_bufferiv_n_01 (void);
void utc_al_get_bufferiv_n_02 (void);
void utc_al_get_bufferiv_n_03 (void);

/* source functions */
void utc_al_gen_sources_p_01 (void);
void utc_al_gen_sources_n_01 (void);
void utc_al_delete_sources_p_01 (void);
void utc_al_delete_sources_n_01 (void);
void utc_al_delete_sources_n_02 (void);
void utc_al_is_source_p_01 (void);
void utc_al_sourcef_p_01 (void);
void utc_al_sourcef_p_02 (void);
void utc_al_sourcef_p_03 (void);
void utc_al_sourcef_p_04 (void);
void utc_al_sourcef_p_05 (void);
void utc_al_sourcef_p_06 (void);
void utc_al_sourcef_p_07 (void);
void utc_al_sourcef_p_08 (void);
void utc_al_sourcef_p_09 (void);
void utc_al_sourcef_p_10 (void);
void utc_al_sourcef_p_11 (void);
void utc_al_sourcef_p_12 (void);
void utc_al_sourcef_p_13 (void);
void utc_al_sourcef_p_14 (void);
void utc_al_sourcef_p_15 (void);
void utc_al_sourcef_p_16 (void);
void utc_al_sourcef_p_17 (void);
void utc_al_sourcef_n_01 (void);
void utc_al_sourcef_n_02 (void);
void utc_al_sourcef_n_03 (void);
void utc_al_sourcef_n_04 (void);
void utc_al_sourcef_n_05 (void);
void utc_al_sourcef_n_06 (void);
void utc_al_sourcef_n_07 (void);
void utc_al_sourcef_n_08 (void);
void utc_al_sourcef_n_09 (void);
void utc_al_sourcef_n_10 (void);
void utc_al_sourcef_n_11 (void);
void utc_al_sourcef_n_12 (void);
void utc_al_sourcef_n_13 (void);
void utc_al_sourcef_n_14 (void);
void utc_al_sourcef_n_15 (void);
void utc_al_sourcef_n_16 (void);
void utc_al_sourcef_n_17 (void);
void utc_al_sourcef_n_18 (void);
void utc_al_sourcef_n_19 (void);
void utc_al_sourcef_n_20 (void);
void utc_al_sourcef_n_21 (void);
void utc_al_sourcef_n_22 (void);
void utc_al_sourcef_n_23 (void);
void utc_al_sourcef_n_24 (void);
void utc_al_sourcef_n_25 (void);
void utc_al_sourcef_n_26 (void);
void utc_al_sourcef_n_27 (void);
void utc_al_sourcef_n_28 (void);
void utc_al_source3f_p_01 (void);
void utc_al_source3f_p_02 (void);
void utc_al_source3f_p_03 (void);
void utc_al_source3f_p_04 (void);
void utc_al_source3f_p_05 (void);
void utc_al_source3f_p_06 (void);
void utc_al_source3f_n_01 (void);
void utc_al_source3f_n_02 (void);
void utc_al_sourcefv_p_01 (void);
void utc_al_sourcefv_p_02 (void);
void utc_al_sourcefv_p_03 (void);
void utc_al_sourcefv_p_04 (void);
void utc_al_sourcefv_p_05 (void);
void utc_al_sourcefv_p_06 (void);
void utc_al_sourcefv_p_07 (void);
void utc_al_sourcefv_p_08 (void);
void utc_al_sourcefv_p_09 (void);
void utc_al_sourcefv_p_10 (void);
void utc_al_sourcefv_p_11 (void);
void utc_al_sourcefv_p_12 (void);
void utc_al_sourcefv_p_13 (void);
void utc_al_sourcefv_p_14 (void);
void utc_al_sourcefv_p_15 (void);
void utc_al_sourcefv_p_16 (void);
void utc_al_sourcefv_p_17 (void);
void utc_al_sourcefv_p_18 (void);
void utc_al_sourcefv_p_19 (void);
void utc_al_sourcefv_p_20 (void);
void utc_al_sourcefv_p_21 (void);
void utc_al_sourcefv_p_22 (void);
void utc_al_sourcefv_n_01 (void);
void utc_al_sourcefv_n_02 (void);
void utc_al_sourcefv_n_03 (void);
void utc_al_sourcei_p_01 (void);
void utc_al_sourcei_p_02 (void);
void utc_al_sourcei_p_03 (void);
void utc_al_sourcei_p_04 (void);
void utc_al_sourcei_p_05 (void);
void utc_al_sourcei_p_06 (void);
void utc_al_sourcei_p_07 (void);
void utc_al_sourcei_p_08 (void);
void utc_al_sourcei_p_09 (void);
void utc_al_sourcei_p_10 (void);
void utc_al_sourcei_p_11 (void);
void utc_al_sourcei_p_12 (void);
void utc_al_sourcei_p_13 (void);
void utc_al_sourcei_p_14 (void);
void utc_al_sourcei_p_15 (void);
void utc_al_sourcei_p_16 (void);
void utc_al_sourcei_p_17 (void);
void utc_al_sourcei_p_18 (void);
void utc_al_sourcei_p_19 (void);
void utc_al_sourcei_p_20 (void);
void utc_al_sourcei_n_01 (void);
void utc_al_sourcei_n_02 (void);
void utc_al_sourcei_n_03 (void);
void utc_al_sourcei_n_04 (void);
void utc_al_sourcei_n_05 (void);
void utc_al_sourcei_n_06 (void);
void utc_al_sourcei_n_07 (void);
void utc_al_sourcei_n_08 (void);
void utc_al_sourcei_n_09 (void);
void utc_al_sourcei_n_10 (void);
void utc_al_sourcei_n_11 (void);
void utc_al_sourcei_n_12 (void);
void utc_al_sourcei_n_13 (void);
void utc_al_sourcei_n_14 (void);
void utc_al_sourcei_n_15 (void);
void utc_al_sourcei_n_16 (void);
void utc_al_source3i_p_01 (void);
void utc_al_source3i_p_02 (void);
void utc_al_source3i_p_03 (void);
void utc_al_source3i_p_04 (void);
void utc_al_source3i_p_05 (void);
void utc_al_source3i_p_06 (void);
void utc_al_source3i_n_01 (void);
void utc_al_source3i_n_02 (void);
void utc_al_sourceiv_p_01 (void);
void utc_al_sourceiv_p_02 (void);
void utc_al_sourceiv_p_03 (void);
void utc_al_sourceiv_p_04 (void);
void utc_al_sourceiv_p_05 (void);
void utc_al_sourceiv_p_06 (void);
void utc_al_sourceiv_p_07 (void);
void utc_al_sourceiv_p_08 (void);
void utc_al_sourceiv_p_09 (void);
void utc_al_sourceiv_p_10 (void);
void utc_al_sourceiv_p_11 (void);
void utc_al_sourceiv_p_12 (void);
void utc_al_sourceiv_p_13 (void);
void utc_al_sourceiv_p_14 (void);
void utc_al_sourceiv_p_15 (void);
void utc_al_sourceiv_p_16 (void);
void utc_al_sourceiv_p_17 (void);
void utc_al_sourceiv_p_18 (void);
void utc_al_sourceiv_p_19 (void);
void utc_al_sourceiv_p_20 (void);
void utc_al_sourceiv_p_21 (void);
void utc_al_sourceiv_p_22 (void);
void utc_al_sourceiv_p_23 (void);
void utc_al_sourceiv_p_24 (void);
void utc_al_sourceiv_p_25 (void);
void utc_al_sourceiv_p_26 (void);
void utc_al_sourceiv_n_01 (void);
void utc_al_sourceiv_n_02 (void);
void utc_al_sourceiv_n_03 (void);
void utc_al_sourceiv_n_04 (void);
void utc_al_sourceiv_n_05 (void);
void utc_al_sourceiv_n_06 (void);
void utc_al_sourceiv_n_07 (void);
void utc_al_sourceiv_n_08 (void);
void utc_al_sourceiv_n_09 (void);
void utc_al_sourceiv_n_10 (void);
void utc_al_sourceiv_n_11 (void);
void utc_al_sourceiv_n_12 (void);
void utc_al_sourceiv_n_13 (void);
void utc_al_sourceiv_n_14 (void);
void utc_al_sourceiv_n_15 (void);
void utc_al_sourceiv_n_16 (void);
void utc_al_sourceiv_n_17 (void);
void utc_al_get_sourcef_p_01 (void);
void utc_al_get_sourcef_p_02 (void);
void utc_al_get_sourcef_p_03 (void);
void utc_al_get_sourcef_p_04 (void);
void utc_al_get_sourcef_p_05 (void);
void utc_al_get_sourcef_p_06 (void);
void utc_al_get_sourcef_p_07 (void);
void utc_al_get_sourcef_p_08 (void);
void utc_al_get_sourcef_p_09 (void);
void utc_al_get_sourcef_p_10 (void);
void utc_al_get_sourcef_p_11 (void);
void utc_al_get_sourcef_p_12 (void);
void utc_al_get_sourcef_p_13 (void);
void utc_al_get_sourcef_p_14 (void);
void utc_al_get_sourcef_p_15 (void);
void utc_al_get_sourcef_p_16 (void);
void utc_al_get_sourcef_p_17 (void);
void utc_al_get_sourcef_n_01 (void);
void utc_al_get_sourcef_n_02 (void);
void utc_al_get_sourcef_n_03 (void);
void utc_al_get_source3f_p_01 (void);
void utc_al_get_source3f_p_02 (void);
void utc_al_get_source3f_p_03 (void);
void utc_al_get_source3f_n_01 (void);
void utc_al_get_source3f_n_02 (void);
void utc_al_get_source3f_n_03 (void);
void utc_al_get_sourcefv_p_01 (void);
void utc_al_get_sourcefv_p_02 (void);
void utc_al_get_sourcefv_p_03 (void);
void utc_al_get_sourcefv_p_04 (void);
void utc_al_get_sourcefv_p_05 (void);
void utc_al_get_sourcefv_p_06 (void);
void utc_al_get_sourcefv_p_07 (void);
void utc_al_get_sourcefv_p_08 (void);
void utc_al_get_sourcefv_p_09 (void);
void utc_al_get_sourcefv_p_10 (void);
void utc_al_get_sourcefv_p_11 (void);
void utc_al_get_sourcefv_p_12 (void);
void utc_al_get_sourcefv_p_13 (void);
void utc_al_get_sourcefv_p_14 (void);
void utc_al_get_sourcefv_p_15 (void);
void utc_al_get_sourcefv_p_16 (void);
void utc_al_get_sourcefv_p_17 (void);
void utc_al_get_sourcefv_p_18 (void);
void utc_al_get_sourcefv_p_19 (void);
void utc_al_get_sourcefv_p_20 (void);
void utc_al_get_sourcefv_p_21 (void);
void utc_al_get_sourcefv_p_22 (void);
void utc_al_get_sourcefv_n_01 (void);
void utc_al_get_sourcefv_n_02 (void);
void utc_al_get_sourcefv_n_03 (void);
void utc_al_get_sourcei_p_01 (void);
void utc_al_get_sourcei_p_02 (void);
void utc_al_get_sourcei_p_03 (void);
void utc_al_get_sourcei_p_04 (void);
void utc_al_get_sourcei_p_05 (void);
void utc_al_get_sourcei_p_06 (void);
void utc_al_get_sourcei_p_07 (void);
void utc_al_get_sourcei_p_08 (void);
void utc_al_get_sourcei_p_09 (void);
void utc_al_get_sourcei_p_10 (void);
void utc_al_get_sourcei_p_11 (void);
void utc_al_get_sourcei_p_12 (void);
void utc_al_get_sourcei_p_13 (void);
void utc_al_get_sourcei_p_14 (void);
void utc_al_get_sourcei_p_15 (void);
void utc_al_get_sourcei_p_16 (void);
void utc_al_get_sourcei_p_17 (void);
void utc_al_get_sourcei_n_01 (void);
void utc_al_get_sourcei_n_02 (void);
void utc_al_get_sourcei_n_03 (void);
void utc_al_get_source3i_p_01 (void);
void utc_al_get_source3i_p_02 (void);
void utc_al_get_source3i_p_03 (void);
void utc_al_get_source3i_n_01 (void);
void utc_al_get_source3i_n_02 (void);
void utc_al_get_source3i_n_03 (void);
void utc_al_get_sourceiv_p_01 (void);
void utc_al_get_sourceiv_p_02 (void);
void utc_al_get_sourceiv_p_03 (void);
void utc_al_get_sourceiv_p_04 (void);
void utc_al_get_sourceiv_p_05 (void);
void utc_al_get_sourceiv_p_06 (void);
void utc_al_get_sourceiv_p_07 (void);
void utc_al_get_sourceiv_p_08 (void);
void utc_al_get_sourceiv_p_09 (void);
void utc_al_get_sourceiv_p_10 (void);
void utc_al_get_sourceiv_p_11 (void);
void utc_al_get_sourceiv_p_12 (void);
void utc_al_get_sourceiv_p_13 (void);
void utc_al_get_sourceiv_p_14 (void);
void utc_al_get_sourceiv_p_15 (void);
void utc_al_get_sourceiv_p_16 (void);
void utc_al_get_sourceiv_p_17 (void);
void utc_al_get_sourceiv_p_18 (void);
void utc_al_get_sourceiv_p_19 (void);
void utc_al_get_sourceiv_p_20 (void);
void utc_al_get_sourceiv_p_21 (void);
void utc_al_get_sourceiv_p_22 (void);
void utc_al_get_sourceiv_n_01 (void);
void utc_al_get_sourceiv_n_02 (void);
void utc_al_get_sourceiv_n_03 (void);

#endif /* UTC_OPENAL_SOFT_H */
