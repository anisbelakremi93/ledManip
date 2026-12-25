// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 24.12.2026.
// file: Led_Manip.hpp
//
// header file of Led_Manip class:
// contains the actual application implementation:
// takes arguments input from main loop and handles user interaction
// polls the button state to switch to the next led scenario
//

#ifndef LED_MANIP_HPP
#define LED_MANIP_HPP

#include "Gpio_Manager.hpp"
#include "Gpio_Button.hpp"
#include "Scenario_Led.hpp"

#include <vector>
#include <cstdint>

namespace app
{
    class Led_Manip
    {
    public:
        explicit Led_Manip(const std::vector<std::uint8_t>& pins);

        void run();

        static std::vector<std::uint8_t> parseArguments(int argc, const char* const argv[]);

        static void printHelp();

    private:
        void poll();

        gpio::Gpio_Manager m_GpioManager;
        gpio::Gpio_Button  m_Button;
        scenario::Scenario_Led m_Controller;
    };
}
#endif //LED_MANIP_HPP