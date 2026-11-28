/* SPDX-License-Identifier: MIT */

#define DT_DRV_COMPAT nxtkb_adafruit_ble_dfu

#include <hal/nrf_power.h>
#include <zephyr/devicetree.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/util.h>
#include <zmk/events/position_state_changed.h>

BUILD_ASSERT(DT_NUM_INST_STATUS_OKAY(DT_DRV_COMPAT) == 1);
BUILD_ASSERT(DT_INST_PROP(0, hold_ms) > 0);

#if IS_ENABLED(CONFIG_ZMK_SPLIT) && !IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL) && \
    DT_INST_NODE_HAS_PROP(0, peripheral_key_positions)
static const uint32_t chord_positions[] = DT_INST_PROP(0, peripheral_key_positions);
#else
static const uint32_t chord_positions[] = DT_INST_PROP(0, key_positions);
#endif

BUILD_ASSERT(ARRAY_SIZE(chord_positions) >= 2 && ARRAY_SIZE(chord_positions) < 32);
#define CHORD_MASK BIT_MASK(ARRAY_SIZE(chord_positions))
#define ADAFRUIT_BLE_DFU_MAGIC 0xa8

/* The matrix events and delayed work both run on the system work queue. */
static uint32_t held;

static void enter_adafruit_ble_dfu(struct k_work *work) {
    ARG_UNUSED(work);
    if (held == CHORD_MASK) {
        /* Enter BLE DFU without changing ZMK's USB bootloader reset path. */
        irq_lock();
        nrf_power_gpregret_set(NRF_POWER, 0, ADAFRUIT_BLE_DFU_MAGIC);
        NVIC_SystemReset();
    }
}
K_WORK_DELAYABLE_DEFINE(adafruit_ble_dfu_work, enter_adafruit_ble_dfu);

static int adafruit_ble_dfu_listener(const zmk_event_t *event) {
    const struct zmk_position_state_changed *key = as_zmk_position_state_changed(event);
    if (key == NULL || key->source != ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    for (size_t index = 0; index < ARRAY_SIZE(chord_positions); index++) {
        if (chord_positions[index] != key->position) {
            continue;
        }

        if (key->state) {
            held |= BIT(index);
            if (held == CHORD_MASK) {
                k_work_schedule(&adafruit_ble_dfu_work, K_MSEC(DT_INST_PROP(0, hold_ms)));
            }
        } else {
            held &= ~BIT(index);
            k_work_cancel_delayable(&adafruit_ble_dfu_work);
        }
        break;
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(adafruit_ble_dfu, adafruit_ble_dfu_listener);
ZMK_SUBSCRIPTION(adafruit_ble_dfu, zmk_position_state_changed);
