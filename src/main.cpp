// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 23.12.2026.
// file: main.cpp
//

#include "Led_Manip.hpp"

#include <cstdint>
#include <cstdlib>
#include <exception>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <string_view>

int main(int argc, char* argv[])
{
    try
    {
        if (argc > 1)
        {
            if (argc == 2)
            {
                const std::string_view arg{argv[1]};

                if (arg == "--help" || arg == "-h")
                {
                    app::Led_Manip::printHelp();

                    return EXIT_SUCCESS;
                }
            }

            const std::vector<std::uint8_t> pins = app::Led_Manip::parseArguments(argc, argv);

            app::Led_Manip application(pins);

            application.run();
        }
        else
        {
            throw std::invalid_argument("Missing GPIO arguments. Use --help");
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "ledmanip: " << e.what() << std::endl;

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
