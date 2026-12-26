// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// File: Test_Scenario_Led.cpp
//

#include "Gpio_TestFixture.hpp"
#include "Scenario_Led.hpp"
#include "Config.hpp"

namespace test
{
    using ::testing::Return;
    using ::testing::InSequence;
    using ::testing::_;

    TEST_F(Gpio_TestFixture, ScenarioOff)
    {
        std::vector<std::uint8_t> pins{22, 23, 24};

        //three times for each led:
        // * on Gpio_Led creation
        // * on setting default scenario OFF
        // * on Gpio_Led destruction
        EXPECT_CALL(m_Mock, gpioWrite(_, LOW))
            .Times(9);

        EXPECT_CALL(m_Mock, gpioFsel(_, BCM2835_GPIO_FSEL_OUTP))
            .Times(3);

        EXPECT_CALL(m_Mock, gpioFsel(_, BCM2835_GPIO_FSEL_INPT))
            .Times(3);

        {
            scenario::Scenario_Led scenario(pins);

            EXPECT_EQ(scenario.currentScenario(), scenario::Mode::Off);
        }
    }

    TEST_F(Gpio_TestFixture, ScenarioAllOn)
    {
        std::vector<std::uint8_t> pins{22, 23, 24};

        //three times for each led:
        // * on Gpio_Led creation
        // * on setting default scenario OFF
        // * on Gpio_Led destruction
        EXPECT_CALL(m_Mock, gpioWrite(_, LOW))
            .Times(9);

        // on setting scenario AllOn
        EXPECT_CALL(m_Mock, gpioWrite(_, HIGH))
            .Times(3);

        EXPECT_CALL(m_Mock, gpioFsel(_, BCM2835_GPIO_FSEL_OUTP))
            .Times(3);

        EXPECT_CALL(m_Mock, gpioFsel(_, BCM2835_GPIO_FSEL_INPT))
            .Times(3);

        {
            scenario::Scenario_Led scenario(pins);

            EXPECT_EQ(scenario.currentScenario(), scenario::Mode::Off);

            scenario.nextScenario();

            EXPECT_EQ(scenario.currentScenario(), scenario::Mode::AllOn);
        }
    }
}