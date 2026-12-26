// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// File: Test_Gpio_Manager.cpp
//

#include "Gpio_TestFixture.hpp"
#include "Gpio_Manager.hpp"

#include <stdexcept>

namespace test
{
    using ::testing::Return;
    using ::testing::InSequence;

    TEST_F(Gpio_TestFixture, InitializeSuccessfully)
    {
        on_call_bcm2835_init(true);

        EXPECT_CALL(m_Mock, init())
            .Times(1);

        EXPECT_CALL(m_Mock, close())
            .Times(1);

        {
            gpio::Gpio_Manager manager;
        }
    }

    TEST_F(Gpio_TestFixture, InitializeFailed)
    {
        on_call_bcm2835_init(false);

        EXPECT_CALL(m_Mock, init())
            .Times(1);

        EXPECT_CALL(m_Mock, close())
            .Times(0);

        EXPECT_THROW({
            gpio::Gpio_Manager manager;
        }, std::runtime_error);
    }
}