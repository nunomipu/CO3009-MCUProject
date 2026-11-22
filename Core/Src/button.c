#include "button.h"

static GPIO_TypeDef* btn_ports[NUM_BUTTONS] = {
    BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port
};

static uint16_t btn_pins[NUM_BUTTONS] = {
    BTN_1_Pin, BTN_2_Pin, BTN_3_Pin, BTN_4_Pin
};

// bộ lọc chống dội 3 mẫu liên tiếp
static GPIO_PinState key_reg0[NUM_BUTTONS];
static GPIO_PinState key_reg1[NUM_BUTTONS];
static GPIO_PinState key_reg2[NUM_BUTTONS];
static GPIO_PinState key_stable[NUM_BUTTONS];

static int time_out_for_key_press[NUM_BUTTONS];
static int button_flag[NUM_BUTTONS] = {0};
static int button_long_flag[NUM_BUTTONS] = {0};
static uint8_t was_long_pressed[NUM_BUTTONS] = {0};
static int is_initialized = 0;

static void button_init_states(void) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        key_reg0[i]   = BUTTON_IS_RELEASED;
        key_reg1[i]   = BUTTON_IS_RELEASED;
        key_reg2[i]   = BUTTON_IS_RELEASED;
        key_stable[i] = BUTTON_IS_RELEASED;
        time_out_for_key_press[i] = 100;
        was_long_pressed[i] = 0;
    }
    is_initialized = 1;
}

int isButtonPressed(int index) {
    if (index < 0 || index >= NUM_BUTTONS) return 0;
    if (button_flag[index] == 1) {
        button_flag[index] = 0;
        return 1;
    }
    return 0;
}

int isButtonLongPressed(int index) {
    if (index < 0 || index >= NUM_BUTTONS) return 0;
    if (button_long_flag[index] == 1) {
        button_long_flag[index] = 0;
        return 1;
    }
    return 0;
}

void button_read(void) {
    if (!is_initialized) button_init_states();

    for (int i = 0; i < NUM_BUTTONS; i++) {
        key_reg2[i] = key_reg1[i];
        key_reg1[i] = key_reg0[i];
        key_reg0[i] = HAL_GPIO_ReadPin(btn_ports[i], btn_pins[i]);

        if ((key_reg0[i] == key_reg1[i]) && (key_reg1[i] == key_reg2[i])) {
            if (key_stable[i] != key_reg2[i]) {
                key_stable[i] = key_reg2[i];
                if (key_stable[i] == BUTTON_IS_PRESSED) {
                    was_long_pressed[i] = 0;
                    time_out_for_key_press[i] = (i == 0) ? 50 : 100;
                    if (i != 0) {
                        button_flag[i] = 1;
                    }
                } else {
                    if (i == 0 && !was_long_pressed[0]) {
                        button_flag[0] = 1;
                    }
                    was_long_pressed[i] = 0;
                }
            } else if (key_stable[i] == BUTTON_IS_PRESSED) {
                if (time_out_for_key_press[i] > 0) {
                    time_out_for_key_press[i]--;
                }
                if (time_out_for_key_press[i] <= 0) {
                    if (i == 0) {
                        if (!was_long_pressed[0]) {
                            button_long_flag[0] = 1;
                            was_long_pressed[0] = 1;
                        }
                    } else if (i == 1 || i == 2) {
                        button_long_flag[i] = 1;
                        button_flag[i] = 1;
                        time_out_for_key_press[i] = 25;
                    }
                }
            }
        }
    }
}
