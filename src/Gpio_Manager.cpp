// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 23.12.2026.
// file: Gpio_Manager.cpp
//

#include "Gpio_Manager.hpp"

#include <bcm2835.h>
#include <stdexcept>

namespace gpio
{
    Gpio_Manager::Gpio_Manager()
    {
        if (!bcm2835_init())
        {
            throw std::runtime_error("Failed to initialize BCM2835");
        }
    }

    Gpio_Manager::~Gpio_Manager()
    {
        bcm2835_close();
    }

}
