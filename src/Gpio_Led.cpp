// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 23.12.2026.
// file: Gpio_Led.cpp
//

#include "Gpio_Led.hpp"
#include <bcm2835.h>

namespace gpio
{
	Gpio_Led::Gpio_Led(std::uint8_t pin)
		: m_Pin(pin)
		, m_State(false)
	{
		bcm2835_gpio_write(m_Pin, LOW);

		bcm2835_gpio_fsel(m_Pin, BCM2835_GPIO_FSEL_OUTP);
	}

	Gpio_Led::~Gpio_Led()
	{
		setState(false);

		bcm2835_gpio_fsel(m_Pin, BCM2835_GPIO_FSEL_INPT);
	}

	void Gpio_Led::toggle()
	{
		setState(!m_State);
	}

	void Gpio_Led::setState(bool state)
	{
		bcm2835_gpio_write(m_Pin, state? HIGH : LOW);

		m_State = state;
	}

	bool Gpio_Led::isOn() const
	{
		return m_State;
	}

} //gpio
