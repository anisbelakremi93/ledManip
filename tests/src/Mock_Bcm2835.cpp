// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// File: Mock_Bcm2835.cpp
//

#include "Mock_Bcm2835.hpp"

#include <stdexcept>

namespace test
{
    void Mock_Bcm2835::setInstance(Mock_Bcm2835* instance)
    {
        s_Instance = instance;
    }

    Mock_Bcm2835& Mock_Bcm2835::getInstance()
    {
        if (s_Instance == nullptr)
        {
            throw std::logic_error(
                "No active Mock_Bcm2835 instance"
            );
        }

        return *s_Instance;
    }

    extern "C"
    {
        int bcm2835_init(void)
        {
            return test::Mock_Bcm2835::getInstance().init();
        }

        int bcm2835_close(void)
        {
            return test::Mock_Bcm2835::getInstance().close();
        }

        void bcm2835_gpio_fsel(
            std::uint8_t pin,
            std::uint8_t mode)
        {
            test::Mock_Bcm2835::getInstance().gpioFsel(
                pin, mode
            );
        }

        void bcm2835_gpio_write(
            std::uint8_t pin,
            std::uint8_t value)
        {
            test::Mock_Bcm2835::getInstance().gpioWrite(
                pin, value
            );
        }

        std::uint8_t bcm2835_gpio_lev(
            std::uint8_t pin)
        {
            return test::Mock_Bcm2835::getInstance().gpioLev(
                pin
            );
        }

        void bcm2835_gpio_set_pud(
            std::uint8_t pin,
            std::uint8_t pud)
        {
            test::Mock_Bcm2835::getInstance().gpioSetPud(
                pin, pud
            );
        }
    }
}