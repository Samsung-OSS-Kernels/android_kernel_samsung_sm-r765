/*
 *  Copyright (C) 2013 Samsung Electronics.  All rights reserved.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public License
 *  along with this library; see the file COPYING.LIB.  If not, write to
 *  the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 *  Boston, MA 02110-1301, USA.
 */

#include <device/haptic.h>
#include "VibrationSupportTizen.h"

namespace WebCore {

VibrationSupport::VibrationSupport()
    : m_initialized(false)
    , m_handle(0)
    , m_effect_handle(0)
{
}

VibrationSupport::~VibrationSupport()
{
}

void VibrationSupport::initialize(void)
{
    initializeVibration();
}

void VibrationSupport::deinitialize(void)
{
      if (m_initialized) {
        int ret = device_haptic_close(m_handle);

        if (DEVICE_ERROR_NONE == ret) {
            m_initialized = false;
        } else {
            m_initialized = true;
        }
    }
}

void VibrationSupport::startVibration(const long vibrationTime)
{
    if (m_initialized == false) {
        if (initializeVibration() == false) {
            return;
        }
    }

    int time = static_cast<int>(vibrationTime);
    int settingFbLevel = 3 * 17;

    // scaling vibration level received by 20 to obtain a 0-100 ranged feedback

    device_haptic_vibrate(m_handle, time, settingFbLevel, &m_effect_handle);
}

void VibrationSupport::stopVibration(void)
{
    if (m_initialized == false) {
        if (initializeVibration() == false) {
            return;
        }
    }

    device_haptic_stop(m_handle, m_effect_handle);
}

bool VibrationSupport::initializeVibration(void)
{
     if (m_initialized == false) {
        haptic_device_h handle = 0;
        int ret = device_haptic_open(0, &handle);

        if (ret == DEVICE_ERROR_NONE) {
            m_initialized = true;
            m_handle = handle;
        } else {
            m_initialized = false;
            m_handle = 0;
        }
    }

    return m_initialized;
}
} // namespace WebCore
