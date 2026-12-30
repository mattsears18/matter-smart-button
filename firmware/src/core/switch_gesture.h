/*
 * SPDX-License-Identifier: MIT
 *
 * Turns debounced button states into single presses.
 *
 * Every accepted press is reported at once, on the way down, as a complete
 * press: InitialPress then ShortRelease (Matter Switch features MS | MSR).
 * There is no long or multi press on purpose: they would delay every single
 * press, and a toddler can't perform them. How long the pad is held does not
 * matter. See press_filter.h for the pause between presses.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum switch_event_type {
	/* Same values as the Matter Switch cluster event IDs. */
	SWITCH_EVENT_INITIAL_PRESS = 1,
	SWITCH_EVENT_SHORT_RELEASE = 3,
};

/* Switch positions: 0 = released, 1 = pressed. */
#define SWITCH_POSITION_OPEN   0
#define SWITCH_POSITION_CLOSED 1

struct switch_event {
	enum switch_event_type type;
	/* New position (press) or previous position (release). */
	uint8_t position;
};

typedef void (*switch_event_handler_t)(uint8_t index, const struct switch_event *evt);

void switch_gesture_init(uint8_t count, switch_event_handler_t handler);

/* Feed a debounced state change of button `index`. */
void switch_gesture_input(uint8_t index, bool active);

#ifdef __cplusplus
}
#endif
