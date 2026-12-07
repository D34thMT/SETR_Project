#include <zephyr/kernel.h>
<<<<<<< HEAD
#include <zephyr/drivers/gpio.h>
#include "mycontroller.h"
=======
#include "leds.h"


>>>>>>> william

int main(void)
{

	int ret = leds_init();
	if (ret < 0) {
		printk("leds_init falhou: %d\n", ret);
		return ret;
	}

	while(1){
		for (int i = 0; i < LED_COUNT; i++) {
			leds_set((enum led_id)i, true);
			k_msleep(500);
			leds_set((enum led_id)i, false);
		}
	}

	
    return 0;
}
