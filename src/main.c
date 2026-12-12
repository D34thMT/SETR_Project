#include <zephyr/kernel.h>
#include "leds.h"



int main(void)
{

/*------------------  LED's TEST  ------------------*/
	int ret = leds_init();
	if (ret < 0) {
		printk("leds_init failed: %d\n", ret);
		return ret;
	}

	while(1){
		for (int i = 0; i < LED_COUNT; i++) {
			leds_set((enum led_id)i, true);
			k_msleep(500);
			leds_set((enum led_id)i, false);
		}
	}
/*------------------  END OF LED's TEST  ------------------*/
	
    return 0;
}
