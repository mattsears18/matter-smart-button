/*
 * SPDX-License-Identifier: MIT
 *
 * Battery voltage, charge estimate, charger control and protective shutdown
 * for a single lithium polymer cell on the BAT pads of the XIAO nRF52840.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum battery_level {
	BATTERY_LEVEL_OK,
	BATTERY_LEVEL_WARNING,
	BATTERY_LEVEL_CRITICAL,
};

enum battery_charge {
	/* No USB power. */
	BATTERY_NOT_CHARGING,
	BATTERY_CHARGING,
	/* USB power is present, but the charger has stopped. */
	BATTERY_CHARGE_DONE,
};

struct battery_state {
	uint16_t voltage_mv;
	/* Estimated remaining charge, 0..100. */
	uint8_t percent;
	enum battery_level level;
	enum battery_charge charge;
};

/* Sets the charge current and enables the voltage measurement. */
int battery_init(void);

int battery_measure(struct battery_state *state);

/*
 * Counts low readings. True when the cell must not be discharged further:
 * then call battery_shut_down().
 */
bool battery_is_empty(const struct battery_state *state);

/*
 * Switches everything off until USB power is connected. The switches do not
 * wake the device. Does not return.
 */
void battery_shut_down(void);

/*
 * At startup, before the radio: goes straight back to sleep if the cell is
 * still empty and there is no USB power.
 */
void battery_check_at_boot(void);

#ifdef __cplusplus
}
#endif
