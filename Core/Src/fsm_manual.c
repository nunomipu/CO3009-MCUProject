#include "fsm_manual.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"

// manual mode:
// nut 0 (BTN_1): chuyen sang che do TUNE_RED
// nut 1 (BTN_2): doi pha den thu cong

static void enter_tuning_mode(void) {
    traffic_set(1, LIGHT_OFF);
    traffic_set(2, LIGHT_OFF);
    status = TUNE_RED;
    temp_time = time_red;
    tune_error = 0;
    tune_saved = 0;
    (void)isButtonLongPressed(0);
    setTimer(2, 250);
}

void fsm_manual_run(void) {
    switch (status) {
        case MAN_RED1_GREEN2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_GREEN);

            if (isButtonPressed(1)) {
                status = MAN_RED1_AMBER2;
            }
            if (isButtonPressed(0)) {
                enter_tuning_mode();
            }
            break;

        case MAN_RED1_AMBER2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_AMBER);

            if (isButtonPressed(1)) {
                status = MAN_GREEN1_RED2;
            }
            if (isButtonPressed(0)) {
                enter_tuning_mode();
            }
            break;

        case MAN_GREEN1_RED2:
            traffic_set(1, LIGHT_GREEN);
            traffic_set(2, LIGHT_RED);

            if (isButtonPressed(1)) {
                status = MAN_AMBER1_RED2;
            }
            if (isButtonPressed(0)) {
                enter_tuning_mode();
            }
            break;

        case MAN_AMBER1_RED2:
            traffic_set(1, LIGHT_AMBER);
            traffic_set(2, LIGHT_RED);

            if (isButtonPressed(1)) {
                status = MAN_RED1_GREEN2;
            }
            if (isButtonPressed(0)) {
                enter_tuning_mode();
            }
            break;

        default:
            break;
    }
}
