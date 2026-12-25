// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 23.12.2026.
// file: Gpio_Button.hpp
//
// header file of class Gpio_Button:
// informs if a button was pressed or not: handles debouncing logic
//

#ifndef GPIO_BUTTON_HPP
#define GPIO_BUTTON_HPP

#include <chrono>
#include <cstdint>

namespace gpio
{
    using Clock = std::chrono::steady_clock;

    class Gpio_Button
    {
    public:
        explicit Gpio_Button(std::uint8_t pin);

        bool isPressed() const;

        bool wasPressed();

    private:
        std::uint8_t m_Pin;
        bool m_LastReading;
        bool m_StableState;

        Clock::time_point m_LastChange;
    };
} // gpio
#endif //GPIO_BUTTON_HPP
