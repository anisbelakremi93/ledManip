// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 23.12.2026.
// file: Config.hpp
//
// shared header file containing definitions of compile-time constants
//

#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstdint>
#include <chrono>

namespace config
{
    namespace pin
    {
        inline constexpr std::uint8_t BUTTON = 22;

        inline constexpr std::uint8_t MIN_GPIO{2};
        inline constexpr std::uint8_t MAX_GPIO{27};
    } // pin

    namespace timing
    {
        using Interval = std::chrono::milliseconds;

        inline constexpr Interval DEBOUNCE{30};
        inline constexpr Interval NORMAL_BLINK{500};
        inline constexpr Interval FAST_BLINK{150};
        inline constexpr Interval POLLING_INTERVAL{5};
    } // timing

} // config
#endif // CONFIG_HPP
