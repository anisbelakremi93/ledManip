// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Anis Belakermi
//
// Created by anisb on 24.12.2026.
// file: Scenario_Led.hpp
//
// header file of Scenario_Led class:
// implements the different possible scenarios for LED display
//

#ifndef SCENARIO_LED
#define SCENARIO_LED

#include <cstdint>
#include <vector>
#include <memory>
#include <chrono>

#include "Gpio_Led.hpp"

namespace scenario
{
	using Clock = std::chrono::steady_clock;
	using Interval = std::chrono::milliseconds;

	enum class Mode : std::uint8_t {
		Off = 0,
		AllOn,
		Blink,
		Alternating,
		FastAlternating,
		Count
	};

	class Scenario_Led
	{
	public:
		explicit Scenario_Led(const std::vector<std::uint8_t>& pins);

		void nextScenario();
		void update();
		Mode currentScenario() const;

	private:
		void applyState();

	private:
		std::vector<std::unique_ptr<gpio::Gpio_Led>> m_Leds;

		Clock::time_point m_LastUpdate;

		Mode m_CurrentMode;
		bool m_Phase;
	};
} // scenario

#endif
