/*
 * SPDX-License-Identifier: MIT
 *
 * Runs the real button code (interrupt, debounce, held-down polling, press
 * filter) on a PC against simulated pins:
 *   west build -b native_sim/native/64 tests/buttons -d build-test -t run
 */

#include "core/app_loop.h"
#include "core/switch_gesture.h"
#include "core/switch_input.h"

#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/gpio/gpio_emul.h>
#include <zephyr/ztest.h>

#define LIGHT 0
#define FAN   1

static const struct device *const port = DEVICE_DT_GET(DT_NODELABEL(gpio0));
static int presses[2], releases[2];

static void on_event(uint8_t index, const struct switch_event *evt)
{
	if (evt->type == SWITCH_EVENT_INITIAL_PRESS) {
		presses[index]++;
	} else {
		zassert_equal(evt->type, SWITCH_EVENT_SHORT_RELEASE);
		releases[index]++;
	}
}

static void loop(void *a, void *b, void *c)
{
	for (;;) {
		struct app_evt evt;

		app_loop_wait(&evt);
		switch_input_process(&evt);
	}
}

K_THREAD_STACK_DEFINE(stack, 4096);
static struct k_thread thread;

static bool down[2];

/* Down is low: the pads connect the pins to GND. Fails while disconnected. */
static void apply(void)
{
	for (int i = 0; i < 2; i++) {
		gpio_flags_t flags = 0;

		if (gpio_emul_flags_get(port, 2 + i, &flags) == 0 && (flags & GPIO_INPUT)) {
			(void)gpio_emul_input_set(port, 2 + i, down[i] ? 0 : 1);
		}
	}
}

void __real_z_impl_k_busy_wait(uint32_t us);
void __wrap_z_impl_k_busy_wait(uint32_t us)
{
	apply();
	__real_z_impl_k_busy_wait(us);
}

static void pad(int index, bool is_down)
{
	down[index] = is_down;
	apply();
}

static void *setup(void)
{
	pad(LIGHT, false);
	pad(FAN, false);
	switch_gesture_init(switch_input_count(), on_event);
	zassert_ok(switch_input_init(switch_gesture_input));
	k_thread_create(&thread, stack, K_THREAD_STACK_SIZEOF(stack), loop, NULL, NULL, NULL,
			K_PRIO_PREEMPT(5), 0, K_NO_WAIT);
	return NULL;
}

static void before(void *f)
{
	pad(LIGHT, false);
	pad(FAN, false);
	k_msleep(6000);
	memset(presses, 0, sizeof(presses));
	memset(releases, 0, sizeof(releases));
}

ZTEST(buttons, test_press_is_reported_on_the_way_down)
{
	pad(LIGHT, true);
	k_msleep(40);
	zassert_equal(presses[LIGHT], 1);
	zassert_equal(releases[LIGHT], 1);
	pad(LIGHT, false);
	k_msleep(1000);
	zassert_equal(presses[LIGHT], 1);
	zassert_equal(presses[FAN], 0);
}

ZTEST(buttons, test_held_pad_is_one_press_then_works_again)
{
	pad(FAN, true);
	k_msleep(60000);
	zassert_equal(presses[FAN], 1);
	pad(FAN, false);
	k_msleep(300);
	pad(FAN, true);
	k_msleep(200);
	zassert_equal(presses[FAN], 2);
}

ZTEST(buttons, test_contact_bounce_is_one_press)
{
	for (int i = 0; i < 10; i++) {
		pad(LIGHT, i % 2 == 0);
		k_usleep(700);
	}
	pad(LIGHT, true);
	k_msleep(600);
	zassert_equal(presses[LIGHT], 1);
}

ZTEST(buttons, test_noise_spike_is_ignored)
{
	pad(LIGHT, true);
	k_usleep(200);
	pad(LIGHT, false);
	k_msleep(200);
	zassert_equal(presses[LIGHT], 0);
}

ZTEST(buttons, test_mashing_is_limited)
{
	/* 20 s of pressing both pads, 150 ms down and 150 ms up. */
	for (int i = 0; i < 67; i++) {
		pad(LIGHT, true);
		pad(FAN, true);
		k_msleep(150);
		pad(LIGHT, false);
		pad(FAN, false);
		k_msleep(150);
	}
	TC_PRINT("light %d, fan %d\n", presses[LIGHT], presses[FAN]);
	zassert_between_inclusive(presses[FAN], 4, 6);
	zassert_between_inclusive(presses[LIGHT], 25, 41);
	zassert_equal(presses[FAN], releases[FAN]);
}

ZTEST_SUITE(buttons, NULL, setup, before, NULL, NULL);
