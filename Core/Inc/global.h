#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include <stdint.h>

#define TICK_MS 10

typedef enum {
    INIT_SYSTEM = 0,

    // automatic mode
    AUTO_RED1_GREEN2,
    AUTO_RED1_AMBER2,
    AUTO_GREEN1_RED2,
    AUTO_AMBER1_RED2,

    // manual mode
    MAN_RED1_GREEN2,
    MAN_RED1_AMBER2,
    MAN_GREEN1_RED2,
    MAN_AMBER1_RED2,

    // tuning mode
    TUNE_RED,
    TUNE_AMBER,
    TUNE_GREEN
} SystemState_t;

extern SystemState_t status;

extern int time_red;
extern int time_amber;
extern int time_green;

// đếm ngược hiển thị cho 2 tuyến đường
extern int countdown_road1;
extern int countdown_road2;

extern int temp_time;
extern uint8_t tune_error;
extern uint8_t tune_saved;
extern uint8_t show_dht_screen;
extern uint8_t dht20_ok;

extern float env_temperature;
extern float env_humidity;

// D3 = PB3, D4 = PB5 | D5 = PB4, D6 = PB10
#ifndef TL1_A_Pin
#define TL1_A_GPIO_Port GPIOB
#define TL1_A_Pin       GPIO_PIN_3
#endif
#ifndef TL1_B_Pin
#define TL1_B_GPIO_Port GPIOB
#define TL1_B_Pin       GPIO_PIN_5
#endif
#ifndef TL2_A_Pin
#define TL2_A_GPIO_Port GPIOB
#define TL2_A_Pin       GPIO_PIN_4
#endif
#ifndef TL2_B_Pin
#define TL2_B_GPIO_Port GPIOB
#define TL2_B_Pin       GPIO_PIN_10
#endif

// D7 = PA8, D8 = PA9 | D9 = PC7, D10 = PB6
#ifndef BTN_1_Pin
#define BTN_1_GPIO_Port GPIOA
#define BTN_1_Pin       GPIO_PIN_8
#endif
#ifndef BTN_2_Pin
#define BTN_2_GPIO_Port GPIOA
#define BTN_2_Pin       GPIO_PIN_9
#endif
#ifndef BTN_3_Pin
#define BTN_3_GPIO_Port GPIOC
#define BTN_3_Pin       GPIO_PIN_7
#endif
#ifndef BTN_4_Pin
#define BTN_4_GPIO_Port GPIOB
#define BTN_4_Pin       GPIO_PIN_6
#endif

#endif /* INC_GLOBAL_H_ */
