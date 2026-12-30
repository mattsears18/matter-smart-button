/*
 * SPDX-License-Identifier: MIT
 */

#include "switch_gesture.h"
#include "press_filter.h"
#include "switch_input.h"

#include <zephyr/kernel.h>
#include <zephyr/sys/util.h>

static struct press_filter filters[SWITCH_INPUT_MAX];
static uint8_t button_count;
static switch_event_handler_t event_handler;

void switch_gesture_input(uint8_t index, bool active)
{
	if (index >= button_count || !active ||
	    !press_filter_accept(&filters[index], k_uptime_get(), switch_input_lockout_ms(index))) {
		return;
	}

	static const struct switch_event press = {
		.type = SWITCH_EVENT_INITIAL_PRESS,
		.position = SWITCH_POSITION_CLOSED,
	};
	static const struct switch_event release = {
		.type = SWITCH_EVENT_SHORT_RELEASE,
		.position = SWITCH_POSITION_CLOSED,
	};

	event_handler(index, &press);
	event_handler(index, &release);
}

void switch_gesture_init(uint8_t count, switch_event_handler_t handler)
{
	button_count = MIN(count, SWITCH_INPUT_MAX);
	event_handler = handler;
}
