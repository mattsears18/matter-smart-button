/*
 * SPDX-License-Identifier: MIT
 *
 * Tests of the battery and press logic on a PC, no board needed:
 *   cc -Wall -Wextra -Werror -Isrc tests/test_logic.c -o /tmp/test_logic && /tmp/test_logic
 */

#include "core/battery_logic.h"
#include "core/press_filter.h"

#include <stdio.h>

static int failures, checks;

#define CHECK(c)                                                                                   \
	do {                                                                                       \
		checks++;                                                                          \
		if (!(c)) {                                                                        \
			failures++;                                                                \
			printf("FAILED line %d: %s\n", __LINE__, #c);                              \
		}                                                                                  \
	} while (0)

static bool near(int a, int b, int tolerance)
{
	return a - b <= tolerance && b - a <= tolerance;
}

int main(void)
{
	/* Divider: what the pin sees, and back. Always within the ADC's 3.6 V. */
	for (int mv = 3000; mv <= 4250; mv++) {
		int pin = mv * 510 / 1510;

		CHECK(near(battery_mv_from_pin(pin), mv, 3));
		CHECK(pin < 3600);
	}
	CHECK(battery_mv_from_pin(0) == 0);
	CHECK(battery_mv_from_pin(-5) == 0);

	/* Charge estimate: ends, and it never rises while the voltage falls. */
	CHECK(battery_percent_from_mv(4200) == 100);
	CHECK(battery_percent_from_mv(3400) == 0);
	CHECK(battery_percent_from_mv(0) == 0);
	CHECK(battery_percent_from_mv(UINT16_MAX) == 100);
	for (uint16_t mv = 3000; mv < 4300; mv++) {
		CHECK(battery_percent_from_mv(mv) <= battery_percent_from_mv(mv + 1));
	}
	/* The low battery warning (20 %) comes well before the shutdown voltage. */
	CHECK(battery_percent_from_mv(3710) == 20);

	/* Shutdown after three low readings in a row. */
	uint8_t low = 0;

	CHECK(!battery_should_shut_down(3390, false, 3400, 3, &low));
	CHECK(!battery_should_shut_down(3390, false, 3400, 3, &low));
	CHECK(battery_should_shut_down(3390, false, 3400, 3, &low));
	/* One good reading starts the count again. */
	low = 2;
	CHECK(!battery_should_shut_down(3400, false, 3400, 3, &low) && low == 0);
	/* Never on USB power, and never because of a failed reading. */
	low = 2;
	CHECK(!battery_should_shut_down(3000, true, 3400, 3, &low) && low == 0);
	low = 2;
	CHECK(!battery_should_shut_down(0, false, 3400, 3, &low) && low == 0);
	/* The counter does not wrap. */
	low = 0;
	for (int i = 0; i < 1000; i++) {
		(void)battery_should_shut_down(3000, false, 3400, 3, &low);
	}
	CHECK(low == UINT8_MAX);

	/* Fan pad: mashed ten times a second for 20 s, one press per 4 s. */
	struct press_filter fan = { 0 };
	int accepted = 0;

	for (int64_t t = 0; t < 20000; t += 100) {
		accepted += press_filter_accept(&fan, t, 4000);
	}
	CHECK(accepted == 5);
	/* The first press after start counts, even at time 0. */
	struct press_filter light = { 0 };

	CHECK(press_filter_accept(&light, 0, 500));
	CHECK(!press_filter_accept(&light, 499, 500));
	CHECK(press_filter_accept(&light, 500, 500));
	/* Pads do not affect each other. */
	struct press_filter a = { 0 }, b = { 0 };

	CHECK(press_filter_accept(&a, 10, 4000) && press_filter_accept(&b, 11, 500));

	printf("%d checks, %d failed\n", checks, failures);
	return failures != 0;
}
