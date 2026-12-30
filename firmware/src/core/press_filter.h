/*
 * SPDX-License-Identifier: MIT
 *
 * Limits how often a pad is reported, so that a child pressing quickly does
 * not switch the fan on and off. Free of hardware access, see tests/.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

struct press_filter {
	bool any;
	int64_t last_ms;
};

/*
 * True if a press at now_ms is to be reported. Ignored presses do not extend
 * the pause, so a child who keeps pressing still gets a response.
 */
static inline bool press_filter_accept(struct press_filter *f, int64_t now_ms, uint32_t lockout_ms)
{
	if (f->any && now_ms - f->last_ms < (int64_t)lockout_ms) {
		return false;
	}
	f->any = true;
	f->last_ms = now_ms;
	return true;
}
