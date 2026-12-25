// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 23.12.2026.
// file: Gpio_Button.cpp
//

#include "Gpio_Button.hpp"
#include "Config.hpp"

#include <bcm2835.h>

namespace gpio
{
    Gpio_Button::Gpio_Button(std::uint8_t pin)
        : m_Pin(pin)
        , m_LastReading(false)
        , m_StableState(false)
        , m_LastChange(Clock::now())
    {
        bcm2835_gpio_fsel(m_Pin, BCM2835_GPIO_FSEL_INPT);

        bcm2835_gpio_set_pud(m_Pin, BCM2835_GPIO_PUD_UP);

        m_LastReading = isPressed();
        m_StableState = m_LastReading;
    }

    bool Gpio_Button::isPressed() const
    {
        return bcm2835_gpio_lev(m_Pin) == LOW;
    }

    bool Gpio_Button::wasPressed()
    {
        const auto now = Clock::now();
        const bool reading = isPressed();

        if (reading != m_LastReading)
        {
            m_LastChange = now;
            m_LastReading = reading;
        }

        if (now - m_LastChange >= config::timing::DEBOUNCE)
        {
            if (reading != m_StableState)
            {
                m_StableState = reading;

                return m_StableState;
            }
        }

        return false;
    }
} //gpio
