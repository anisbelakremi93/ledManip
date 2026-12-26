// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 24.12.2026.
// file: Gpio_TestFixture.hpp
//
// header file of Gpio_TestFixture class:
// Create a GoogleTest fixture responsible for:
// - Creating a fresh mock object before each test.
// - Registering it as the active mock.
// - Keeping it alive until all GPIO objects are destroyed.
// - Clearing the active mock after each test.
//

#ifndef GPIO_TESTFIXTURE_HPP
#define GPIO_TESTFIXTURE_HPP

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "Mock_Bcm2835.hpp"

namespace test
{
    class Gpio_TestFixture : public ::testing::Test
    {
    protected:
        void SetUp() override
        {
            Mock_Bcm2835::setInstance(&m_Mock);
        }

        void TearDown() override
        {
            Mock_Bcm2835::setInstance(nullptr);
        }

        void on_call_bcm2835_init(bool success)
        {
            ON_CALL(m_Mock, init())
                .WillByDefault(::testing::Return(success));
        }

        Mock_Bcm2835 m_Mock;

    };
} // test
#endif //GPIO_TESTFIXTURE_HPP