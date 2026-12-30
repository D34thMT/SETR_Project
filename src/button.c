#include <zephyr/drivers/gpio.h>
#include <zephyr/device.h>
#include <errno.h>
#include "button.h"


/* SW0_NODE is the devicetree node identifier for the "sw0" alias */
#define SW0_NODE DT_ALIAS(sw0)
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(SW0_NODE, gpios);

static struct gpio_callback button_cb_data;

void button_pressed(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    
}

int button_init(void){

    if (!device_is_ready(button.port)) {
        return -1;
    }

    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT);

	if (ret < 0) {
		return -1;
	}

/* Configure the interrupt on the button's pin */
ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);

/* Initialize the static struct gpio_callback variable   */
gpio_init_callback(&button_cb_data, button_pressed, BIT(button.pin));

/* Add the callback function by calling gpio_add_callback()   */
gpio_add_callback(button.port, &button_cb_data);

}





