#include <zephyr/drivers/gpio.h>
#include <zephyr/device.h>
#include <errno.h>
#include "leds.h"


static const struct gpio_dt_spec leds[LED_COUNT] = 
{
    [LED_C_GREEN] = GPIO_DT_SPEC_GET(DT_ALIAS(car_green), gpios),
    [LED_C_YELLOW] = GPIO_DT_SPEC_GET(DT_ALIAS(car_yellow), gpios),
    [LED_C_RED] = GPIO_DT_SPEC_GET(DT_ALIAS(car_red), gpios),
    [LED_P_GREEN] = GPIO_DT_SPEC_GET(DT_ALIAS(ped_green), gpios),
    [LED_P_RED] = GPIO_DT_SPEC_GET(DT_ALIAS(ped_red), gpios)
};



int leds_init(void){
    for(int i = 0; i < LED_COUNT; i++){
        
        if(!gpio_is_ready_dt(&leds[i])){
            return -ENODEV;
        }

        int ret = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_INACTIVE);
        if (ret < 0) {
            return ret;
        }
    }
    return 0;
}


int leds_set(enum led_id led, bool on)
{
    if (led >= LED_COUNT) {
        return -EINVAL; //invalid argument
    }
    return gpio_pin_set_dt(&leds[led], on);
}


int leds_update(const bool state[LED_COUNT]){
    
    if(state == NULL){
        return -EINVAL; 
    }

    for(int i = 0; i < LED_COUNT; i++){
        int ret = leds_set((enum led_id)i, state[i]);
        if(ret < 0){
            return ret;
        }
    }
    return 0;
}