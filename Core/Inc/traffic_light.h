#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "global.h"

typedef enum {
    LIGHT_OFF = 0,
    LIGHT_GREEN,
    LIGHT_AMBER,
    LIGHT_RED
} LightColor_t;

// road: 1 hoặc 2
void traffic_set(int road, LightColor_t color);
void traffic_toggle(int road, LightColor_t color);

#endif /* INC_TRAFFIC_LIGHT_H_ */
