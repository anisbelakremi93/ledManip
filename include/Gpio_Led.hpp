// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 23.12.2026.
// file: Gpio_Led.hpp
//
// header file for class Gpio_Led:
// constructs an object for each added LED pin
// handles working with bcm2835 library for physical pin manipulation
// but not for initialization and releasing of the bcm2835 library
//

#ifndef GPIO_LED
#define GPIO_LED

#include <cstdint>

namespace gpio
{
	class Gpio_Led
	{
	public:
		explicit Gpio_Led(std::uint8_t pin);
		~Gpio_Led();

		Gpio_Led(const Gpio_Led&) = delete;
		Gpio_Led& operator=(const Gpio_Led&) = delete;

		void toggle();
		void setState(bool state);

		bool isOn() const;

	private:
		std::uint8_t m_Pin;
		bool		 m_State;
	};

} //gpio

#endif // GPIO_LED
