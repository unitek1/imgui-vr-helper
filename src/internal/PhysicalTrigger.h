// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
#pragma once

#include "ImGuiVRHelperTypes.h"

namespace ImGuiVRHelper
{
	struct PhysicalTrigger
	{
		static constexpr uint32_t bit = 1u << static_cast<uint32_t>(ImGuiVRHelperPluginAPI::Button::TriggerClick);
		uint32_t device = 0;
		bool armed = false;
		bool physical = false;
		bool held = false;

		void Update(ImGuiVRHelperPluginAPI::Hand& hand, bool valid, bool down, bool allowPress, bool poke)
		{
			const bool previous = held;
			if (!valid || device != hand.haptic_token)
				*this = { hand.haptic_token };

			// Require a fresh press after focus changes, reconnects and off-panel holds.
			physical = down && (physical || (armed && allowPress));
			armed = valid && !down;
			held = valid && (physical || poke);
			hand.buttons_held = (hand.buttons_held & ~bit) | (held ? bit : 0u);
			hand.buttons_pressed = (hand.buttons_pressed & ~bit) | (held && !previous ? bit : 0u);
			hand.buttons_released = (hand.buttons_released & ~bit) | (!held && previous ? bit : 0u);
			hand.trigger = held ? 1.0f : 0.0f;
		}
	};
}
