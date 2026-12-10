#include <zephyr/kernel.h>
#include <stdatomic.h>
#include "mycontroller.h"
#include "leds.h"

#define STACKSIZE 1024
#define CNTL_THD_PRIO 5

atomic_bool transition = false;
atomic_bool enter_thread = true;
fsm_traffic_t myfsm;
char format_msg[MAX_MSG_SIZE];
int64_t current_time,ti;

void controller_thread(void){
	
	if (enter_thread){
		ti = k_uptime_get();
		enter_thread = false;
	}

}


K_THREAD_DEFINE(control_thread_id, STACKSIZE, controller_thread, NULL, NULL, NULL, CNTL_THD_PRIO, 0, 0);

struct k_timer transition_timer;

static void my_expiry_fn(struct k_timer *timer){
	transition = true;
}


int main(void)
{
	// Verify if leds could be configured
	int ret = leds_init();
	if (ret < 0) {
		printk("leds_init falhou: %d\n", ret);
		return ret;
	}

	// Intialize the finite state machine 
	state_init(&myfsm);
	construct_msg(&format_msg,myfsm)
	printk("%s",format_msg);
	// Initialize the timer used for transistion
	k_timer_init(&transition_timer,my_expiry_fn,NULL);
	
    return 0;
}
