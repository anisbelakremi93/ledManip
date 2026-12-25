// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 24.12.2026.
// file: Led_Manip.cpp
//

#include "Led_Manip.hpp"
#include "Config.hpp"

#include <stdexcept>
#include <algorithm>
#include <string>
#include <string_view>
#include <iostream>
#include <thread>
#include <csignal>
#include <charconv>

namespace
{
    volatile std::sig_atomic_t running = 1;

    void signalHandler(int)
    {
        running = 0;
    }
}

namespace app
{
    Led_Manip::Led_Manip(const std::vector<std::uint8_t>& pins)
        : m_Button(config::pin::BUTTON)
        , m_Controller(pins)
    {
    }

    void Led_Manip::run()
    {
        std::signal(SIGINT, signalHandler);
        std::signal(SIGTERM, signalHandler);

        std::clog << "LedManip started" << std::endl;

        while (running)
        {
            poll();

            std::this_thread::sleep_for(config::timing::POLLING_INTERVAL);
        }

        std::clog << "ledManip stopped" << std::endl;
    }

    void Led_Manip::poll()
    {
        if (m_Button.wasPressed())
        {
            m_Controller.nextScenario();

            std::clog << "Scenario: "
                << static_cast<int>(m_Controller.currentScenario())
                << std::endl;
        }

        m_Controller.update();
    }

    std::vector<std::uint8_t> Led_Manip::parseArguments(
        int argc, const char* const argv[])
    {
        if (argc < 2)
        {
            throw std::invalid_argument("Missing GPIO arguments. Use --help");
        }

        std::vector<std::uint8_t> pins;

        pins.reserve(argc - 1);

        for (int i = 1; i < argc; ++i)
        {
            const std::string_view arg{argv[i]};

            unsigned int pin;

            const auto result = std::from_chars(
                arg.data(),
                arg.data() + arg.size(),
                pin);

            if (result.ec != std::errc{} ||
                result.ptr != arg.data() + arg.size())
            {
                throw std::invalid_argument("Invalid GPIO number: "
                                            + std::string(arg));
            }

            if (pin < config::pin::MIN_GPIO ||
                pin > config::pin::MAX_GPIO)
            {
                throw std::invalid_argument("GPIO out of range: "
                                            + std::string(arg));
            }

            if (pin == config::pin::BUTTON)
            {
                throw std::invalid_argument("GPIO reserved for button : "
                                            + std::string(arg));
            }

            if (std::find(pins.begin(), pins.end(), pin)
                    != pins.end())
            {
                throw std::invalid_argument("Duplicate GPIO : "
                                            + std::string(arg));
            }

            pins.push_back(static_cast<std::uint8_t>(pin));
        }

        return pins;
    }

    void Led_Manip::printHelp()
    {
        std::cout << R"(
        LedManip - Raspberry Pi LED scenario controller

        DESCRIPTION
            Control multiple LEDs using a push button.
            Each button press selects the next lighting scenario.

        USAGE
            ledmanip <GPIO1> [GPIO2] [GPIO3] ...
            ledmanip --help
            ledmanip -h

        ARGUMENTS
            GPIO            LED GPIO number using BCM numbering.
                            At least one GPIO is required.
                            Duplicate GPIO numbers are forbidden.

        OPTIONS
            -h, --help      Display this help message and exit.

        SCENARIOS
            0               All LEDs off
            1               All LEDs on
            2               Simultaneous blinking
            3               Alternating LEDs
            4               Fast alternating LEDs

        EXAMPLES
            ledmanip 17 27
            ledmanip 17 27 23
            ledmanip 17 27 23 24

        CONTROLS
            Button          Select next scenario
            Ctrl+C          Stop application

        LICENSE
            Copyright (C) 2026 Anis Belakermi
            GNU GPL version 3 only (GPL-3.0-only). No warranty.
            Uses the bcm2835 library by Mike McCauley.

        )";

        std::cout
            << "CONFIGURATION\n"
            << "    Button GPIO      "
            << static_cast<unsigned>(config::pin::BUTTON)
            << '\n'
            << "    Normal interval  "
            << config::timing::NORMAL_BLINK.count()
            << " ms\n"
            << "    Fast interval    "
            << config::timing::FAST_BLINK.count()
            << " ms\n"
            << "    Debounce         "
            << config::timing::DEBOUNCE.count()
            << " ms\n\n";
    }
}