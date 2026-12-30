# Compiled draft 1: untested

> **This file has never run on a real board.** It compiles, and the button and battery logic pass tests on a computer. Pairing, radio, charging, battery readings, the low battery shutdown and battery life are all untested. Do the first test over USB with no battery connected.

[`slim-button-xiao-nrf52840-draft-1.uf2`](slim-button-xiao-nrf52840-draft-1.uf2) is for the plain Seeed Studio XIAO nRF52840 only. To load it, follow [step 1 of the assembly and bench guide](../../docs/assembly-and-bench-guide.md#step-1-load-the-firmware).

SHA-256: `fb396268de203a71168845b1c2784e52dcaf18c2d5e42e54805e99ce5137ffe4`

It uses Matter's public test certificates, so Apple Home will warn that the accessory isn't certified. Each board makes its own pairing code the first time it starts.

The compiled file also contains code from the nRF Connect SDK, Zephyr, OpenThread, Matter and other projects, under their own licenses. See [THIRD_PARTY_NOTICES.txt](THIRD_PARTY_NOTICES.txt). Nordic's license allows its code to be used only on Nordic chips.
