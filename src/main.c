#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define LED0_NODE DT_ALIAS(led0)




static const struct gpio_dt_spec p_green_led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);


int main(void)
{
        return 0;
}
