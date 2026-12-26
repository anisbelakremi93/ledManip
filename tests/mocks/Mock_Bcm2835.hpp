// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
// Created by anisb on 25.12.2026.
// file: Mock_Bcm2835.hpp
//
// Mock header file containing:
//- GPIO constants.
// BCM2835 C function declarations.
// GoogleMock methods.
// Active mock instance management.

#ifndef MOCK_BCM2835_HPP
#define MOCK_BCM2835_HPP

#include <gmock/gmock.h>
#include <cstdint>

// GPIO levels
inline constexpr std::uint8_t LOW{0};
inline constexpr std::uint8_t HIGH{1};

// GPIO function selection
inline constexpr std::uint8_t BCM2835_GPIO_FSEL_INPT{0};
inline constexpr std::uint8_t BCM2835_GPIO_FSEL_OUTP{1};

// GPIO pull-up configuration
inline constexpr std::uint8_t BCM2835_GPIO_PUD_UP{2};

// BCM2835 C API
extern "C"
{
    int bcm2835_init(void);

    int bcm2835_close(void);

    void bcm2835_gpio_fsel(
        std::uint8_t pin,
        std::uint8_t mode
    );

    void bcm2835_gpio_write(
        std::uint8_t pin,
        std::uint8_t value
    );

    std::uint8_t bcm2835_gpio_lev(
        std::uint8_t pin
    );

    void bcm2835_gpio_set_pud(
        std::uint8_t pin,
        std::uint8_t pud
    );
}

namespace test
{
    class Mock_Bcm2835
    {
    public:
        MOCK_METHOD(int, init, (), ());

        MOCK_METHOD(int, close, (), ());

        MOCK_METHOD(void, gpioFsel,
                    (std::uint8_t pin, std::uint8_t mode), ());

        MOCK_METHOD(void, gpioWrite,
                    (std::uint8_t pin, std::uint8_t value), ());

        MOCK_METHOD(std::uint8_t, gpioLev,
                    (std::uint8_t pin), ());

        MOCK_METHOD(void, gpioSetPud,
                    (std::uint8_t pin, std::uint8_t pud), ());

        static void setInstance(Mock_Bcm2835* instance);

        static Mock_Bcm2835& getInstance();

    private:
        inline static Mock_Bcm2835* s_Instance{nullptr};

    }; // Mock_Bcm2835
} // test

#endif //MOCK_BCM2835_HPP