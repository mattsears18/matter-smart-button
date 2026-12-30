/*
 * SPDX-License-Identifier: MIT
 *
 * Slim two-pad wall button: light and fan, on a rechargeable cell.
 *
 * Everything the application does happens in this loop: interrupts and
 * timers only post events. Between events the CPU sleeps.
 */

#include "core/app_loop.h"
#include "core/battery.h"
#include "core/crash.h"
#include "core/diag.h"
#include "core/reset_pin.h"
#include "core/status_led.h"
#include "core/usb_info.h"
#include "core/switch_gesture.h"
#include "core/switch_input.h"
#include "transport/transport.h"

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/pm/device.h>

LOG_MODULE_REGISTER(main, CONFIG_LOG_DEFAULT_LEVEL);

static void battery_timer_expiry(struct k_timer *timer)
{
	app_loop_post(APP_EVT_BATTERY, 0, 0);
}

static K_TIMER_DEFINE(battery_timer, battery_timer_expiry, NULL);

/* Called when the reset pad has been held to GND for CONFIG_APP_FACTORY_RESET_HOLD_MS. */
static void factory_reset(void)
{
	LOG_WRN("Factory reset");
	diag_event("Factory reset: erasing pairing and network settings, then restarting");
#ifdef CONFIG_APP_USB_INFO
	usb_info_retain();
#endif
	status_led_flash(5);
	transport_factory_reset();
}

/* First diagnostic event of every start: separates it from a kept history. */
static void report_start(void)
{
	const char *reason = transport_boot_reason();
	struct crash_info crash;

#ifdef CONFIG_APP_USB_INFO
	if (usb_info_history_restored()) {
		diag_event("---- Restarted. The events above are from before the restart. ----");
	}
#endif
	diag_event("Device started: firmware %s, restart reason: %s", CONFIG_APP_FIRMWARE_VERSION,
		   reason ? reason : "unknown");
	if (crash_get_last(&crash)) {
		diag_event("  -> The previous run CRASHED (%s at PC 0x%08x) and restarted.",
			   crash_reason_name(crash.reason), (unsigned int)crash.pc);
	}
}

static void on_switch_event(uint8_t index, const struct switch_event *evt)
{
	transport_switch_event(index, evt);
}

static void on_input(uint8_t index, bool active)
{
	/* Any switch activity makes an unprovisioned device discoverable again. */
	if (!transport_is_provisioned()) {
		transport_start_pairing();
	}

	switch_gesture_input(index, active);
}

/* A terminal opened the USB serial port. */
static void show_pairing_info(void)
{
#ifdef CONFIG_APP_USB_INFO
	usb_info_print();
#else
	/* Development builds with the USB console (usb-logging.conf) print it there. */
	struct transport_pairing_info info = { 0 };

	transport_get_pairing_info(&info);
	printk("Firmware %s, hardware %s (%s)\n", CONFIG_APP_FIRMWARE_VERSION, APP_BOARD_NAME,
	       CONFIG_BOARD_TARGET);
	printk("Serial number %s, pairing code %s, QR code %s\n", info.serial, info.code, info.qr);
#endif
}

static void measure_battery(void)
{
	struct battery_state state;

	if (battery_measure(&state) != 0) {
		return;
	}

	transport_battery_update(&state);

	if (battery_is_empty(&state)) {
		diag_event("Battery empty (%u mV): switching off until USB power is connected",
			   state.voltage_mv);
		/* Give the last battery report a moment to go out. */
		k_sleep(K_SECONDS(5));
		battery_shut_down();
	}
}

static void suspend_external_flash(void)
{
	/*
	 * Boards like the XIAO and the Feather have a 2 MB QSPI flash that is
	 * not used. Put it into deep power-down, otherwise it idles in standby
	 * and wastes current.
	 */
#if defined(CONFIG_NORDIC_QSPI_NOR) && defined(CONFIG_PM_DEVICE) &&                                \
	DT_HAS_COMPAT_STATUS_OKAY(nordic_qspi_nor)
	const struct device *flash = DEVICE_DT_GET(DT_COMPAT_GET_ANY_STATUS_OKAY(nordic_qspi_nor));

	if (device_is_ready(flash)) {
		(void)pm_device_action_run(flash, PM_DEVICE_ACTION_SUSPEND);
	}
#endif
}

int main(void)
{
	struct transport_switch_config switches = { 0 };
	int err;

	suspend_external_flash();
	report_start();

	err = battery_init();
	if (err) {
		LOG_WRN("Battery measurement init failed (%d)", err);
	} else {
		battery_check_at_boot();
	}

	err = status_led_init();
	if (err) {
		LOG_WRN("Status LED init failed (%d)", err);
	}
#if CONFIG_APP_BOOT_FLASHES > 0
	status_led_flash(CONFIG_APP_BOOT_FLASHES);
#endif

	err = switch_input_init(on_input);
	if (err) {
		LOG_ERR("Switch input init failed (%d)", err);
		return err;
	}

	switches.count = switch_input_count();

	switch_gesture_init(switches.count, on_switch_event);

	err = transport_init(&switches);
	if (err) {
		LOG_ERR("Transport init failed (%d)", err);
		return err;
	}

	err = reset_pin_init(factory_reset);
	if (err) {
		LOG_WRN("No factory reset pad (%d)", err);
	}

#ifdef CONFIG_APP_USB_INFO
	err = usb_info_init(factory_reset);
	if (err) {
		LOG_WRN("USB init failed (%d)", err);
	}
#endif

	measure_battery();
	k_timer_start(&battery_timer, K_SECONDS(CONFIG_APP_BATTERY_MEASURE_INTERVAL_S),
		      K_SECONDS(CONFIG_APP_BATTERY_MEASURE_INTERVAL_S));

	for (;;) {
		struct app_evt evt;

		app_loop_wait(&evt);

		switch (evt.type) {
		case APP_EVT_INPUT_IRQ:
		case APP_EVT_INPUT_DEBOUNCE:
		case APP_EVT_INPUT_POLL:
			switch_input_process(&evt);
			break;
		case APP_EVT_BATTERY:
			measure_battery();
			break;
		case APP_EVT_RESET_PIN:
		case APP_EVT_FACTORY_RESET_TIMER:
			reset_pin_process(&evt);
			break;
		case APP_EVT_USB_TERMINAL:
			show_pairing_info();
			break;
#ifdef CONFIG_APP_USB_INFO
		case APP_EVT_USB_KEY:
			usb_info_key();
			break;
		case APP_EVT_USB_LINE:
			usb_info_line();
			break;
		case APP_EVT_USB_DIAG:
			usb_info_flush();
			break;
#endif
		default:
			break;
		}
	}

	return 0;
}
