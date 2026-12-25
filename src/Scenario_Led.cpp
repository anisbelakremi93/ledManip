// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 23.12.2026.
// file: Scenario_Led.cpp
//

#include "Scenario_Led.hpp"
#include "Config.hpp"

namespace scenario
{
    Scenario_Led::Scenario_Led(const std::vector<std::uint8_t>& pins)
        : m_LastUpdate(Clock::now())
        , m_CurrentMode(Mode::Off)
        , m_Phase(false)
    {
        m_Leds.reserve(pins.size());

        for (const auto pin : pins)
        {
            m_Leds.push_back(std::make_unique<gpio::Gpio_Led>(pin));
        }

        applyState();
    }

    void Scenario_Led::nextScenario()
    {
        const int next =
            (static_cast<int>(m_CurrentMode) + 1)
            % static_cast<int>(Mode::Count);

        m_CurrentMode = static_cast<Mode>(next);
        m_Phase = true;
        m_LastUpdate = Clock::now();

        applyState();
    }

    void Scenario_Led::update()
    {
        if (m_CurrentMode == Mode::Off || m_CurrentMode == Mode::AllOn)
        {
            return;
        }

        const Clock::time_point now = Clock::now();

        const Interval interval =
            (m_CurrentMode == Mode::FastAlternating) ?
            config::timing::FAST_BLINK : config::timing::NORMAL_BLINK;

        if (now - m_LastUpdate >= interval)
        {
            m_LastUpdate = now;

            m_Phase = !m_Phase;

            applyState();
        }
    }

    void Scenario_Led::applyState()
    {
        bool alternatingState = m_Phase;

        for (const auto& led : m_Leds)
        {
            switch (m_CurrentMode)
            {
                case Mode::Off :
                    led->setState(false);
                    break;

                case Mode::AllOn :
                    led->setState(true);
                    break;

                case Mode::Blink :
                    led->setState(m_Phase);
                    break;

                case Mode::Alternating :
                case Mode::FastAlternating :
                    led->setState(alternatingState);
                    alternatingState = !alternatingState;
                    break;

                case Mode::Count:
                    break;
                // no default on purpose to get compiler warnings
            }
        }
    }

    Mode Scenario_Led::currentScenario() const
    {
        return m_CurrentMode;
    }

} //scenario
