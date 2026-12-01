#include "fsm_automatic.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "lcd.h"

// timer 0: điều khiển chuyển pha đèn giao thông
// timer 1: đếm ngược từng giây (1000ms)
void fsm_automatic_run(void) {
    switch (status) {
        case INIT_SYSTEM:
            status = AUTO_RED1_GREEN2;
            countdown_road1 = time_red;
            countdown_road2 = time_green;
            setTimer(0, time_green * 1000);
            setTimer(1, 1000);
            // xóa cờ nút nhấn tồn đọng khi khởi tạo
            (void)isButtonPressed(0);
            (void)isButtonPressed(1);
            (void)isButtonPressed(2);
            (void)isButtonPressed(3);
            break;

        case AUTO_RED1_GREEN2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_GREEN);

            if (timer_flag[1] == 1) {
                setTimer(1, 1000);
                if (countdown_road1 > 0) countdown_road1--;
                if (countdown_road2 > 0) countdown_road2--;
            }

            if (timer_flag[0] == 1) {
                status = AUTO_RED1_AMBER2;
                countdown_road2 = time_amber;
                setTimer(0, time_amber * 1000);
            }

            if (isButtonPressed(0)) {
                status = MAN_RED1_GREEN2;
                clearTimer(0);
                clearTimer(1);
            }
            break;

        case AUTO_RED1_AMBER2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_AMBER);

            if (timer_flag[1] == 1) {
                setTimer(1, 1000);
                if (countdown_road1 > 0) countdown_road1--;
                if (countdown_road2 > 0) countdown_road2--;
            }

            if (timer_flag[0] == 1) {
                status = AUTO_GREEN1_RED2;
                countdown_road1 = time_green;
                countdown_road2 = time_red;
                setTimer(0, time_green * 1000);
            }

            if (isButtonPressed(0)) {
                status = MAN_RED1_AMBER2;
                clearTimer(0);
                clearTimer(1);
            }
            break;

        case AUTO_GREEN1_RED2:
            traffic_set(1, LIGHT_GREEN);
            traffic_set(2, LIGHT_RED);

            if (timer_flag[1] == 1) {
                setTimer(1, 1000);
                if (countdown_road1 > 0) countdown_road1--;
                if (countdown_road2 > 0) countdown_road2--;
            }

            if (timer_flag[0] == 1) {
                status = AUTO_AMBER1_RED2;
                countdown_road1 = time_amber;
                setTimer(0, time_amber * 1000);
            }

            if (isButtonPressed(0)) {
                status = MAN_GREEN1_RED2;
                clearTimer(0);
                clearTimer(1);
            }
            break;

        case AUTO_AMBER1_RED2:
            traffic_set(1, LIGHT_AMBER);
            traffic_set(2, LIGHT_RED);

            if (timer_flag[1] == 1) {
                setTimer(1, 1000);
                if (countdown_road1 > 0) countdown_road1--;
                if (countdown_road2 > 0) countdown_road2--;
            }

            if (timer_flag[0] == 1) {
                status = AUTO_RED1_GREEN2;
                countdown_road1 = time_red;
                countdown_road2 = time_green;
                setTimer(0, time_green * 1000);
            }

            if (isButtonPressed(0)) {
                status = MAN_AMBER1_RED2;
                clearTimer(0);
                clearTimer(1);
            }
            break;

        default:
            break;
    }
}
