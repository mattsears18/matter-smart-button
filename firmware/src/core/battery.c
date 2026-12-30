/*
 * SPDX-License-Identifier: MIT
 *
 * The cell is on the XIAO's BAT pads, behind a 3.3 V regulator. The nRF52840
 * supply therefore reads 3.3 V until the cell is nearly empty and says
 * nothing about the charge. The board has a divider for this instead:
 *
 *   BAT --- 1 MOhm --- P0.31 (AIN7) --- 510 kOhm --- P0.14
 *
 * P0.14 has to be low to measure. It is KEPT low: with P0.14 high or
 * disconnected, P0.31 rises towards the battery voltage, which is above what
 * the pin may see (Seeed warns about this). The price is about 2.5 uA.
 */

#include "battery.h"
#include "battery_logic.h"

#include <zephyr/devicetree.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/poweroff.h>
#include <zephyr/sys/util.h>

#include <hal/nrf_gpio.h>
#include <hal/nrf_power.h>

LOG_MODULE_REGISTER(battery, CONFIG_LOG_DEFAULT_LEVEL);

#define USER_NODE DT_PATH(zephyr_user)

static const struct adc_dt_spec channel = ADC_DT_SPEC_GET(USER_NODE);
static const struct gpio_dt_spec divider = GPIO_DT_SPEC_GET(USER_NODE, battery_divider_gpios);
static const struct gpio_dt_spec fast_charge = GPIO_DT_SPEC_GET(USER_NODE, fast_charge_gpios);
static const struct gpio_dt_spec charging = GPIO_DT_SPEC_GET(USER_NODE, charging_gpios);

static uint8_t low_count;

static bool usb_power(void)
{
	return nrf_power_usbregstatus_vbusdet_get(NRF_POWER);
}

static enum battery_charge charge_state(void)
{
	if (!usb_power()) {
		/* Leave the pin alone: its pull-up would feed the charge LED. */
		return BATTERY_NOT_CHARGING;
	}

	(void)gpio_pin_configure_dt(&charging, GPIO_INPUT);
	k_busy_wait(20);

	bool active = gpio_pin_get_dt(&charging) > 0;

	(void)gpio_pin_configure(charging.port, charging.pin, GPIO_DISCONNECTED);
	return active ? BATTERY_CHARGING : BATTERY_CHARGE_DONE;
}

int battery_init(void)
{
	int err;

	if (!adc_is_ready_dt(&channel) || !gpio_is_ready_dt(&divider)) {
		return -ENODEV;
	}

	/* Low, and never anything else (see above). */
	err = gpio_pin_configure_dt(&divider, GPIO_OUTPUT_ACTIVE);
	if (err) {
		return err;
	}

	/* Low selects 100 mA. Left open, the charger uses 50 mA. */
	err = gpio_pin_configure_dt(&fast_charge, GPIO_OUTPUT_ACTIVE);
	if (err) {
		return err;
	}

	return adc_channel_setup_dt(&channel);
}

int battery_measure(struct battery_state *state)
{
	int16_t sample = 0;
	struct adc_sequence sequence = {
		.buffer = &sample,
		.buffer_size = sizeof(sample),
	};
	int32_t mv;
	int err;

	err = adc_sequence_init_dt(&channel, &sequence);
	if (err) {
		return err;
	}

	err = adc_read_dt(&channel, &sequence);
	if (err) {
		LOG_ERR("ADC read failed (%d)", err);
		return err;
	}

	mv = MAX(sample, 0);
	err = adc_raw_to_millivolts_dt(&channel, &mv);
	if (err) {
		return err;
	}

	state->voltage_mv = battery_mv_from_pin(mv);
	state->percent = battery_percent_from_mv(state->voltage_mv);
	state->charge = charge_state();

	if (state->percent <= CONFIG_APP_BATTERY_CRITICAL_PERCENT) {
		state->level = BATTERY_LEVEL_CRITICAL;
	} else if (state->percent <= CONFIG_APP_BATTERY_WARNING_PERCENT) {
		state->level = BATTERY_LEVEL_WARNING;
	} else {
		state->level = BATTERY_LEVEL_OK;
	}

	LOG_INF("Battery: %u mV, %u %%", state->voltage_mv, state->percent);

	return 0;
}

bool battery_is_empty(const struct battery_state *state)
{
	return battery_should_shut_down(state->voltage_mv, usb_power(),
					CONFIG_APP_BATTERY_CUTOFF_MV,
					CONFIG_APP_BATTERY_CUTOFF_READINGS, &low_count);
}

void battery_shut_down(void)
{
	/*
	 * Disconnect every pin that could wake the chip, so that a press can't
	 * restart it on an empty cell. USB power (VBUS) wakes it regardless.
	 * The divider pin stays low, which System OFF keeps.
	 */
	for (uint32_t pin = 0; pin < 48; pin++) {
		uint32_t abs = pin < 32 ? NRF_GPIO_PIN_MAP(0, pin) : NRF_GPIO_PIN_MAP(1, pin - 32);

		nrf_gpio_cfg_sense_set(abs, NRF_GPIO_PIN_NOSENSE);
	}

	sys_poweroff();
}

void battery_check_at_boot(void)
{
	struct battery_state state;

	for (int i = 0; i < CONFIG_APP_BATTERY_CUTOFF_READINGS; i++) {
		if (battery_measure(&state) != 0 || usb_power() || state.voltage_mv == 0 ||
		    state.voltage_mv >= CONFIG_APP_BATTERY_RESTART_MV) {
			return;
		}
		k_msleep(10);
	}

	battery_shut_down();
}
