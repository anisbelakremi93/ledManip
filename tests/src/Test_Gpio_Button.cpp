// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// File: Test_Gpio_Button.cpp
//

#include "Gpio_TestFixture.hpp"
#include "Gpio_Button.hpp"
#include "Config.hpp"

#include <thread>

namespace test
{
    using ::testing::Return;
    using ::testing::InSequence;

    TEST_F(Gpio_TestFixture, SetGpio20AsButton)
    {
        EXPECT_CALL(m_Mock, gpioFsel(20, BCM2835_GPIO_FSEL_INPT))
            .Times(1);

        EXPECT_CALL(m_Mock, gpioSetPud(20, BCM2835_GPIO_PUD_UP))
            .Times(1);

        gpio::Gpio_Button button(20);
    }

    TEST_F(Gpio_TestFixture, PressGpio20Once)
    {
        std::uint8_t level{LOW}; //LOW
        const std::uint8_t pin{20};

        ON_CALL(m_Mock, gpioLev(pin))
            .WillByDefault(::testing::ReturnPointee(&level));

        EXPECT_CALL(m_Mock, gpioFsel(pin, BCM2835_GPIO_FSEL_INPT))
            .Times(1);

        EXPECT_CALL(m_Mock, gpioSetPud(pin, BCM2835_GPIO_PUD_UP))
            .Times(1);

        EXPECT_CALL(m_Mock, gpioLev(pin))
            .Times(2);

        gpio::Gpio_Button button(pin);

        EXPECT_TRUE(button.isPressed());
    }

    TEST_F(Gpio_TestFixture, SteadyPressGpio20)
    {
        std::uint8_t level{HIGH}; //HIGH
        const std::uint8_t pin{20};

        ON_CALL(m_Mock, gpioLev(pin))
            .WillByDefault(::testing::ReturnPointee(&level));

        EXPECT_CALL(m_Mock, gpioFsel(pin, BCM2835_GPIO_FSEL_INPT))
            .Times(1);

        EXPECT_CALL(m_Mock, gpioSetPud(pin, BCM2835_GPIO_PUD_UP))
            .Times(1);

        EXPECT_CALL(m_Mock, gpioLev(pin))
            .Times(4);

        gpio::Gpio_Button button(pin);

        level = LOW; //LOW

        EXPECT_FALSE(button.wasPressed());

        std::this_thread::sleep_for(config::timing::DEBOUNCE);

        EXPECT_TRUE(button.wasPressed());

        std::this_thread::sleep_for(config::timing::DEBOUNCE);

        EXPECT_FALSE(button.wasPressed());
    }
}