# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.20.0)
set(DTS_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../..)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(button_tests)
set(CORE ${CMAKE_CURRENT_SOURCE_DIR}/../../src/core)
target_include_directories(app PRIVATE ${CORE}/..)
target_sources(app PRIVATE src/main.c ${CORE}/app_loop.c ${CORE}/switch_input.c ${CORE}/switch_gesture.c)

# The simulated pins forget their level while disconnected. The code under test
# waits for the pull-up after connecting a pin: the test sets the level there.
zephyr_ld_options(-Wl,--wrap=z_impl_k_busy_wait)
