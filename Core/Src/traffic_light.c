#include "traffic_light.h"

static uint8_t toggle_state[2] = {0, 0};

static void decode_color(LightColor_t color, GPIO_PinState *pinA, GPIO_PinState *pinB) {
    switch (color) {
        case LIGHT_OFF:
            *pinA = GPIO_PIN_RESET;
            *pinB = GPIO_PIN_RESET;
            break;
        case LIGHT_GREEN:
            *pinA = GPIO_PIN_SET;
            *pinB = GPIO_PIN_RESET;
            break;
        case LIGHT_AMBER:
            *pinA = GPIO_PIN_RESET;
            *pinB = GPIO_PIN_SET;
            break;
        case LIGHT_RED:
            *pinA = GPIO_PIN_SET;
            *pinB = GPIO_PIN_SET;
            break;
        default:
            *pinA = GPIO_PIN_RESET;
            *pinB = GPIO_PIN_RESET;
            break;
    }
}

void traffic_set(int road, LightColor_t color) {
    GPIO_PinState pinA, pinB;
    decode_color(color, &pinA, &pinB);

    if (road == 1) {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, pinA);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, pinB);
    } else if (road == 2) {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, pinA);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, pinB);
    }
}

void traffic_toggle(int road, LightColor_t color) {
    if (road < 1 || road > 2) return;
    int idx = road - 1;
    toggle_state[idx] = !toggle_state[idx];
    if (toggle_state[idx]) {
        traffic_set(road, color);
    } else {
        traffic_set(road, LIGHT_OFF);
    }
}
