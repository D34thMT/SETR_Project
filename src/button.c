#include "button.h"
#include "mycontroller.h"
#include "zephyr/kernel.h"

/* SW0_NODE is the devicetree node identifier for the "sw0" alias */
#define SW0_NODE DT_ALIAS(sw0)
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(SW0_NODE, gpios);

static struct gpio_callback button_cb_data;
static struct k_work_delayable debounce_work;

static void debounce_handler(struct k_work *work);

void button_pressed(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    k_work_schedule(&debounce_work, K_MSEC(50));
    gpio_pin_interrupt_configure_dt(&button, GPIO_INT_DISABLE);
}

static void debounce_handler(struct k_work *work){
    if (gpio_pin_get_dt(&button) > 0){
        controller_ped_request();
    }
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

    k_work_init_delayable(&debounce_work, debounce_handler);

    return 0;
}

void button_enable(void)
{
    gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);
}





