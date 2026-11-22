#include "fsm_tuning.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"

// tuning mode:
// nut 0 (BTN_1) bam ngan: skip / chuyen tiep red -> green -> amber -> AUTO
// nut 0 (BTN_1) bam giu >= 1s: luu gia tri cua mau dang chon (khong tu dong can bang)
// nut 1 (BTN_2): tang temp_time
// nut 2 (BTN_3): giam temp_time

static void handle_tune_buttons(int *target_var, int min_val, int max_val) {
    if (isButtonPressed(1)) {
        tune_error = 0;
        tune_saved = 0;
        temp_time++;
        if (temp_time > max_val) temp_time = min_val;
    }
    if (isButtonPressed(2)) {
        tune_error = 0;
        tune_saved = 0;
        temp_time--;
        if (temp_time < min_val) temp_time = max_val;
    }
    if (isButtonLongPressed(0)) {
        tune_error = 0;
        tune_saved = 1;
        *target_var = temp_time;
    }
}

void fsm_tuning_run(void) {
    switch (status) {
        case TUNE_RED:
            if (timer_flag[2] == 1) {
                setTimer(2, 250);
                traffic_toggle(1, LIGHT_RED);
                traffic_toggle(2, LIGHT_RED);
            }
            handle_tune_buttons(&time_red, 2, 99);
            if (isButtonPressed(0)) {
                traffic_set(1, LIGHT_OFF);
                traffic_set(2, LIGHT_OFF);
                status = TUNE_GREEN;
                temp_time = time_green;
                tune_saved = 0;
                (void)isButtonLongPressed(0);
                setTimer(2, 250);
            }
            break;

        case TUNE_GREEN:
            if (timer_flag[2] == 1) {
                setTimer(2, 250);
                traffic_toggle(1, LIGHT_GREEN);
                traffic_toggle(2, LIGHT_GREEN);
            }
            handle_tune_buttons(&time_green, 1, 98);
            if (isButtonPressed(0)) {
                traffic_set(1, LIGHT_OFF);
                traffic_set(2, LIGHT_OFF);
                status = TUNE_AMBER;
                temp_time = time_amber;
                tune_saved = 0;
                (void)isButtonLongPressed(0);
                setTimer(2, 250);
            }
            break;

        case TUNE_AMBER:
            if (timer_flag[2] == 1) {
                setTimer(2, 250);
                traffic_toggle(1, LIGHT_AMBER);
                traffic_toggle(2, LIGHT_AMBER);
            }
            handle_tune_buttons(&time_amber, 1, 98);
            if (isButtonPressed(0)) {
                if (time_red == time_green + time_amber) {
                    tune_error = 0;
                    tune_saved = 0;
                    clearTimer(2);
                    status = INIT_SYSTEM;
                } else {
                    tune_error = 1;
                    tune_saved = 0;
                    traffic_set(1, LIGHT_OFF);
                    traffic_set(2, LIGHT_OFF);
                    status = TUNE_RED;
                    temp_time = time_red;
                    (void)isButtonLongPressed(0);
                    setTimer(2, 250);
                }
            }
            break;

        default:
            break;
    }
}
