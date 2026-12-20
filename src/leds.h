#ifndef LEDS_H
#define LEDS_H

#include <stdbool.h>

enum led_id{
    LED_C_RED,
    LED_C_YELLOW,
    LED_C_GREEN,
    LED_P_RED,
    LED_P_GREEN,
    LED_COUNT,
};

int leds_init(void);
int leds_set(enum led_id led, bool on);
int leds_update(const bool state[LED_COUNT]);

#endif