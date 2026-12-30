/*
 * SPDX-License-Identifier: MIT
 *
 * Battery arithmetic for a single 3.7 V lithium polymer cell, free of any
 * hardware access so that tests/ can run it on a PC.
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* XIAO nRF52840: 1 MOhm from the battery, 510 kOhm to P0.14 (held low). */
#define BATTERY_DIVIDER_TOP_KOHM    1000
#define BATTERY_DIVIDER_BOTTOM_KOHM 510

static inline uint16_t battery_mv_from_pin(int32_t pin_mv)
{
	if (pin_mv <= 0) {
		return 0;
	}

	int32_t mv = (pin_mv * (BATTERY_DIVIDER_TOP_KOHM + BATTERY_DIVIDER_BOTTOM_KOHM) +
		      BATTERY_DIVIDER_BOTTOM_KOHM / 2) /
		     BATTERY_DIVIDER_BOTTOM_KOHM;

	return mv > UINT16_MAX ? UINT16_MAX : (uint16_t)mv;
}

/*
 * Voltage of a nearly unloaded cell at room temperature against the charge
 * left. An ESTIMATE from typical lithium polymer curves, not measured on the
 * cell this button uses. The middle of the curve is flat, so expect an error
 * of 10 points or more there.
 */
static inline uint8_t battery_percent_from_mv(uint16_t mv)
{
	static const struct {
		uint16_t mv;
		uint8_t percent;
	} curve[] = {
		{ 4180, 100 }, { 4080, 90 }, { 3980, 80 }, { 3910, 70 }, { 3850, 60 },
		{ 3810, 50 },  { 3780, 40 }, { 3750, 30 }, { 3710, 20 }, { 3680, 10 },
		{ 3600, 5 },   { 3400, 0 },
	};
	const size_t n = sizeof(curve) / sizeof(curve[0]);

	if (mv >= curve[0].mv) {
		return 100;
	}
	for (size_t i = 1; i < n; i++) {
		if (mv >= curve[i].mv) {
			return curve[i].percent + (mv - curve[i].mv) *
							  (curve[i - 1].percent - curve[i].percent) /
							  (curve[i - 1].mv - curve[i].mv);
		}
	}
	return 0;
}

/*
 * Protective shutdown. Below cutoff_mv, `needed` readings in a row switch the
 * device off; one good reading, a failed reading (0 mV) or USB power starts
 * the count again. `low_count` is the caller's counter.
 */
static inline bool battery_should_shut_down(uint16_t mv, bool usb_power, uint16_t cutoff_mv,
					    uint8_t needed, uint8_t *low_count)
{
	if (usb_power || mv == 0 || mv >= cutoff_mv) {
		*low_count = 0;
		return false;
	}
	if (*low_count < UINT8_MAX) {
		(*low_count)++;
	}
	return *low_count >= needed;
}
