// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 23.12.2026.
// file: Gpio_Manager.hpp
//
// header file for class Gpio_Manager:
// handles initialization and releasing of the bcm2835 library
// this resource needs to be unique, not copied not shared,
// hence deleting all other construction/assignment except default
//

#ifndef GPIO_MANAGER_HPP
#define GPIO_MANAGER_HPP

namespace gpio
{
    class Gpio_Manager
    {
    public:
        Gpio_Manager();
        ~Gpio_Manager();

        Gpio_Manager(const Gpio_Manager&) = delete;
        Gpio_Manager& operator=(const Gpio_Manager&) = delete;
        Gpio_Manager(Gpio_Manager&&) = delete;
        Gpio_Manager& operator=(Gpio_Manager&&) = delete;
    };
} //gpio
#endif // GPIO_MANAGER_HPP
