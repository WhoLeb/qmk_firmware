// Copyright 2023 zzeneg (@zzeneg)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#include "../../../38keys/keymaps/hid/hid_display.h"
#include "display.h"
#include "raw_hid.h"
#include "transactions.h"

// enum layer_number {
//     // clang-format off
//     _QWERTY = 0,
//     _GAME,
//     _NAV,
//     _NUMBER,
//     _SYMBOL,
//     _FUNC,
//     _SYS
//     // clang-format on
// };

// Left-hand home row mods
#define HOME_A LGUI_T(KC_A)
#define HOME_S LALT_T(KC_S)
#define HOME_D LCTL_T(KC_D)
#define HOME_F LSFT_T(KC_F)

// Right-hand home row mods
#define HOME_J RSFT_T(KC_J)
#define HOME_K RCTL_T(KC_K)
#define HOME_L LALT_T(KC_L)
#define HOME_SCLN RGUI_T(KC_SCLN)

// bottom mods
#define SYM_SPC LT(_SYMBOL, KC_SPC)
#define SYM_BSPC LT(_SYMBOL, KC_BSPC)
#define NUM_TAB LT(_NUMBER, KC_TAB)
#define NUM_ENT LT(_NUMBER, KC_ENT)
#define NUM_ESC LT(_NUMBER, KC_ESC)
#define FUNC_DEL LT(_FUNC, KC_DEL)
#define FUNC_ESC LT(_FUNC, KC_ESC)
#define FUNC_ENT LT(_FUNC, KC_ENT)
#define NAV_BSPC LT(_NAV, KC_BSPC)
#define NAV_TAB LT(_NAV, KC_TAB)
#define RALT_DEL LALT_T(KC_DEL)

// game layer mods
#define LALT_EQL LALT_T(KC_EQL)
#define LSFT_MINS LSFT_T(KC_MINS)
#define LCTL_ESC LCTL_T(KC_ESC)
#define LGUI_GRV LGUI_T(KC_GRV)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* QWERTY
     *        .----------------------------------.                    .----------------------------------.
     *        |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  |
     * .------+------+------+------+------+------|                    |------+------+------+------+------+------.
     * |  `   |   A  |   S  |   D  |   F  |   G  |                    |   H  |   J  |   K  |   L  |   ;  |  '   |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |  -   |   Z  |   X  |   C  |   V  |   B  |--------.  .--------|   N  |   M  |   ,  |   .  |   /  |  \   |
     * '-----------------------------------------/       /    \       \-----------------------------------------'
     *                         | TAB  | SPC  |  / ENTER /      \ ESC   \  | Bsps | Del  |
     *                         |_NAV  | _SYM | /_NUMBER/        \_NUMBER\ | _SYM | FUNC |
     *                         `-------------''-------'          '-------''-------------'
     */
    // clang-format off
    [_QWERTY] = LAYOUT(
                   KC_Q,     KC_W,    KC_E,    KC_R,    KC_T,                KC_Y,    KC_U,    KC_I,     KC_O,    KC_P,
         KC_GRV, HOME_A,   HOME_S,  HOME_D,  HOME_F,    KC_G,                KC_H,    HOME_J,  HOME_K,   HOME_L,  HOME_SCLN,  KC_QUOT,
        KC_MINS,   KC_Z,     KC_X,    KC_C,    KC_V,    KC_B,                KC_N,    KC_M,    KC_COMM,  KC_DOT,  KC_SLSH,    KC_BSLS,
                                     NAV_TAB,  SYM_SPC,  NUM_ENT,     NUM_ESC,  SYM_BSPC, FUNC_DEL  
    ),

    [_GAME] = LAYOUT(
                    KC_Q,   KC_W,    KC_E,    KC_R,    KC_T,               KC_Y,    KC_U,    KC_I,     KC_O,    KC_P,
        KC_LSFT,   KC_A,   KC_S,    KC_D,    KC_F,    KC_G,               KC_H,    KC_J,    KC_K,     KC_L,    KC_SCLN,  KC_QUOT,
        KC_LCTL,   KC_Z,   KC_X,    KC_C,    KC_V,    KC_B,               KC_N,    KC_M,    KC_COMM,  KC_DOT,  KC_SLSH,  LGUI_GRV,
                            KC_SPC, KC_LALT, LT(_SYMBOL, KC_TAB) ,    NUM_ESC,  SYM_BSPC,  FUNC_DEL
    ),

    [_NAV] = LAYOUT(
                  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,             XXXXXXX,  KC_PGDN,  KC_PGUP,  XXXXXXX,  XXXXXXX,  
        XXXXXXX,  KC_LGUI,  KC_LALT,  KC_LCTL,  KC_LSFT,  XXXXXXX,             KC_LEFT,  KC_DOWN,  KC_UP,    KC_RGHT,  XXXXXXX,  XXXXXXX,
        XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,             XXXXXXX,  KC_HOME,  KC_END,   KC_INS,   KC_APP,   XXXXXXX,
                                       XXXXXXX,   NUM_TAB,   MO(_SYS),     XXXXXXX,  _______,  FUNC_DEL
    ),


    /* Numbers
     *        .----------------------------------.                    .----------------------------------.
     *        |   [  |   {  |  RMB | LMB  |      |                    |      |      |      |   }  |   ]  |
     * .------+------+------+------+------+------|                    |------+------+------+------+------+------.
     * |  +   |   !  |   @  |   #  |   $  |   %  |                    |   ^  |   &  |   *  |   (  |   )  |  -   |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |  =   |   1  |   2  |   3  |   4  |   5  |--------.  .--------|   6  |   7  |   8  |   9  |   0  |      |
     * '-----------------------------------------/       /    \       \-----------------------------------------'
     *                         | Esc  | Tab  |  / Space /      \ Enter \  | Bsps | Del  |
     *                         |_FUNC | _NUM | /_SYMBOL/        \ _FUNC \ | _NAV | RAlt |
     *                         `-------------''-------'          '-------''-------------'
     */
    [_NUMBER] = LAYOUT(
                          KC_LBRC,  LSFT(KC_LBRC),     XXXXXXX,     XXXXXXX,     XXXXXXX,               XXXXXXX,     XXXXXXX,     XXXXXXX,  LSFT(KC_RBRC),     KC_RBRC,
        LSFT(KC_EQL),  LSFT(KC_1),     LSFT(KC_2),  LSFT(KC_3),  LSFT(KC_4),  LSFT(KC_5),            LSFT(KC_6),  LSFT(KC_7),  LSFT(KC_8),     LSFT(KC_9),  LSFT(KC_0),  XXXXXXX,
              KC_EQL,        KC_1,           KC_2,        KC_3,        KC_4,        KC_5,                  KC_6,        KC_7,        KC_8,           KC_9,        KC_0,  XXXXXXX,
                                                        MO(_SYS),  LSFT_T(KC_SPC),    KC_ENT,      KC_ESC,  LSFT_T(KC_BSPC),  MO(_SYS)
    ),

    [_SYMBOL] = LAYOUT(
                        KC_GRV, KC_7, KC_8, KC_9,  LSFT(KC_GRV),           XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
              KC_LBRC,    KC_0, KC_4, KC_5, KC_6,       KC_RBRC,           XXXXXXX,  KC_RSFT,  KC_RCTL,  KC_LALT,  KC_RGUI,  XXXXXXX,
        LSFT(KC_LBRC), KC_BSLS, KC_1, KC_2, KC_3, LSFT(KC_RBRC),           XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
                                        KC_TAB,  KC_SPC, KC_ENT,     NUM_ESC,  NAV_BSPC,  FUNC_DEL
    ),

    [_FUNC] = LAYOUT(
                  KC_F2,   KC_F3,     KC_F4,   KC_F5,   KC_F6,              KC_F7,    KC_F8,    KC_F9,   KC_F10,  KC_F11,
         KC_F1, XXXXXXX, XXXXXXX,   KC_CAPS, KC_CAPS, KC_CAPS,             KC_NUM,  KC_PSCR,  KC_PAUS,  KC_LALT,  KC_RGUI,  KC_F12,
        KC_NUM, XXXXXXX, XXXXXXX, TG(_GAME), KC_CAPS, KC_CAPS,            XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
                                        XXXXXXX, KC_MNXT, KC_MPLY,     MO(_SYS), XXXXXXX, XXXXXXX
    ),

    [_SYS] = LAYOUT(
                  XXXXXXX,  BL_DOWN,  BL_UP,    BL_TOGG,  XXXXXXX,            XXXXXXX,  RGB_TOG,  RGB_MOD,  RGB_RMOD, XXXXXXX,
        XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,            XXXXXXX,  RGB_HUI,  RGB_SAI,  RGB_VAI,  RGB_SPI,  RGB_M_P,
        EH_LEFT,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  EH_RGHT,            EH_RGHT,  RGB_HUD,  RGB_SAD,  RGB_VAD,  RGB_SPD,  EH_LEFT,
                                            _______, QK_BOOT, _______,     _______, QK_BOOT, _______
    )
    // clang-format on
};


/* Caps Word processing */
#ifdef CAPS_WORD_ENABLE
void caps_word_set_user(bool active) {
    if (is_display_enabled()) {
        display_process_caps(active);
    } else if (is_keyboard_master() && !is_display_side()) {
        dprintf("RPC_ID_USER_CAPS_WORD_SYNC: %s\n", active ? "active" : "inactive");
        transaction_rpc_send(RPC_ID_USER_CAPS_WORD_SYNC, 1, &active);
    }
}
#endif

/* Active Layer processing */
layer_state_t layer_state_set_user(layer_state_t state) {
    if (is_display_enabled()) {
        display_process_layer_state(get_highest_layer(state));
    } else if (is_keyboard_master() && !is_display_side()) {
        uint8_t layer = get_highest_layer(state);
        dprintf("RPC_ID_USER_LAYER_SYNC: %u\n", layer);
        transaction_rpc_send(RPC_ID_USER_LAYER_SYNC, 1, &layer);
    }

    return state;
}

/* Raw HID processing*/
void raw_hid_receive(uint8_t *data, uint8_t length) {
    dprintf("raw_hid_receive - received %u bytes \n", length);

    if (is_display_enabled()) {
        display_process_raw_hid_data(data, length);
    } else if (is_keyboard_master() && !is_display_side()) {
        dprint("RPC_ID_USER_HID_SYNC \n");
        transaction_rpc_send(RPC_ID_USER_HID_SYNC, length, data);
    }
}

void hid_sync(uint8_t initiator2target_buffer_size, const void *initiator2target_buffer, uint8_t target2initiator_buffer_size, void *target2initiator_buffer) {
    if (is_display_enabled()) {
        display_process_raw_hid_data((uint8_t *)initiator2target_buffer, initiator2target_buffer_size);
    }
}

void layer_sync(uint8_t initiator2target_buffer_size, const void *initiator2target_buffer, uint8_t target2initiator_buffer_size, void *target2initiator_buffer) {
    if (is_display_enabled()) {
        display_process_layer_state(*(uint8_t *)initiator2target_buffer);
    }
}

void caps_word_sync(uint8_t initiator2target_buffer_size, const void *initiator2target_buffer, uint8_t target2initiator_buffer_size, void *target2initiator_buffer) {
    if (is_display_enabled()) {
        display_process_caps(*(bool *)initiator2target_buffer);
    }
}

void keyboard_post_init_user() {
    // sync received hid data
    transaction_register_rpc(RPC_ID_USER_HID_SYNC, hid_sync);
    // sync highest layer (a bit more performant than standard SPLIT_LAYER_STATE_ENABLE)
    transaction_register_rpc(RPC_ID_USER_LAYER_SYNC, layer_sync);
    // sync caps word state
    transaction_register_rpc(RPC_ID_USER_CAPS_WORD_SYNC, caps_word_sync);
}
