#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "global.h"

#define NUM_BUTTONS 4

#define BUTTON_IS_PRESSED  GPIO_PIN_RESET
#define BUTTON_IS_RELEASED GPIO_PIN_SET

// 0: BTN_1 (D7 - Mode / Short: Skip, Hold 1s: Save)
// 1: BTN_2 (D8 - Increase / Manual Switch)
// 2: BTN_3 (D9 - Decrease)
// 3: BTN_4 (D10 - Toggle DHT20 Temp/Humi Screen)

void button_read(void);
int  isButtonPressed(int index);
int  isButtonLongPressed(int index);

#endif /* INC_BUTTON_H_ */
