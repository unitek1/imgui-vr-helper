// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
#include <catch2/catch_test_macros.hpp>

#include "internal/PhysicalTrigger.h"

using ImGuiVRHelper::PhysicalTrigger;

TEST_CASE("physical trigger replaces stale event bits and releases off panel")
{
	PhysicalTrigger trigger;
	ImGuiVRHelperPluginAPI::Hand hand{};
	hand.haptic_token = 1;
	hand.buttons_held = hand.buttons_pressed = hand.buttons_released = PhysicalTrigger::bit | 1u;
	trigger.Update(hand, true, false, true, false);
	REQUIRE(hand.buttons_held == 1);
	REQUIRE(hand.buttons_pressed == 1);
	trigger.Update(hand, true, true, true, false);
	REQUIRE(hand.buttons_pressed == (PhysicalTrigger::bit | 1u));
	REQUIRE(hand.trigger == 1.f);
	trigger.Update(hand, true, true, false, false);
	REQUIRE(hand.buttons_pressed == 1);
	REQUIRE(hand.buttons_held == (PhysicalTrigger::bit | 1u));
	trigger.Update(hand, true, false, false, false);
	REQUIRE(hand.buttons_released == (PhysicalTrigger::bit | 1u));
	REQUIRE(hand.trigger == 0.f);
}

TEST_CASE("physical trigger requires a fresh press and merges touch")
{
	PhysicalTrigger trigger;
	ImGuiVRHelperPluginAPI::Hand hand{};
	hand.haptic_token = 1;
	trigger.Update(hand, true, true, true, false);
	REQUIRE_FALSE(hand.buttons_held);
	trigger.Update(hand, true, false, true, false);
	trigger.Update(hand, true, true, false, false);
	trigger.Update(hand, true, true, true, false);
	REQUIRE_FALSE(hand.buttons_held);
	trigger.Update(hand, true, false, true, true);
	REQUIRE(hand.buttons_pressed == PhysicalTrigger::bit);
	trigger.Update(hand, true, true, true, false);
	REQUIRE_FALSE(hand.buttons_pressed);
	REQUIRE(hand.buttons_held == PhysicalTrigger::bit);
	trigger.Update(hand, false, true, true, false);
	REQUIRE(hand.buttons_released == PhysicalTrigger::bit);
	trigger.Update(hand, true, true, true, false);
	REQUIRE_FALSE(hand.buttons_held);
}
