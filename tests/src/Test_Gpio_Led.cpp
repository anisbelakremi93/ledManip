// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// File: Test_Gpio_Led.cpp
//

#include "Gpio_TestFixture.hpp"
#include "Gpio_Led.hpp"
#include "Config.hpp"

namespace test
{
    using ::testing::Return;
    using ::testing::InSequence;

    TEST_F(Gpio_TestFixture, SetGpio20AsLed)
    {
        EXPECT_CALL(m_Mock, gpioWrite(20, LOW))
            .Times(2);

        EXPECT_CALL(m_Mock, gpioFsel(20, BCM2835_GPIO_FSEL_OUTP))
            .Times(1);

        EXPECT_CALL(m_Mock, gpioFsel(20, BCM2835_GPIO_FSEL_INPT))
            .Times(1);

        {
            gpio::Gpio_Led led(20);
        }
    }

    TEST_F(Gpio_TestFixture, ToggleGpio20Led)
    {
        EXPECT_CALL(m_Mock, gpioWrite(20, LOW))
            .Times(2);

        EXPECT_CALL(m_Mock, gpioFsel(20, BCM2835_GPIO_FSEL_OUTP))
            .Times(1);

        EXPECT_CALL(m_Mock, gpioWrite(20, HIGH))
            .Times(1);
        EXPECT_CALL(m_Mock, gpioFsel(20, BCM2835_GPIO_FSEL_INPT))
            .Times(1);

        {
            gpio::Gpio_Led led(20);

            EXPECT_FALSE(led.isOn());

            led.toggle();

            EXPECT_TRUE(led.isOn());
        }
    }
}