#include <zephyr/kernel.h>
#include "mycontroller.h"
#include <zephyr/sys/printk.h>
#include "leds.h"

// Define the stacksize used
#define CTRL_THD_STACKSIZE	2048// Controller Thread Stacksize

// Define prioritys
#define CTRL_THD_PRIO	4		// Controller Thread Priority
#define BLINK_THD_PRIO	5		// Blink Thread Priority 

K_SEM_DEFINE(trans_sem, 0, 1);

// Initialize globals variables used
fsm_traffic_t myfsm;				// Compute the traffic finite state machine
char format_msg[MAX_MSG_SIZE];		// Compute the string which will hold the formatted message
struct k_timer trans_timer;			// Timer that will expiry in each transition
int64_t	ti;

static void my_expiry_fn(struct k_timer *timer){
	k_sem_give(&trans_sem);
}

void controller_thread(void){
	
	// Verify if leds could be configured
	int ret = leds_init();
	if (ret < 0) {
		printk("leds_init failed: %d\n", ret);
		return ret;
	}

	// Initialize the timer used for transistion
	k_timer_init(&trans_timer,my_expiry_fn,NULL);
	// Intialize the finite state machine 
	state_init(&myfsm);
	construct_msg(format_msg,myfsm);
	printk("%s",format_msg);
	ti = k_uptime_get();
	k_timer_start(&trans_timer,K_MSEC(T_BOOT),K_NO_WAIT);

	while(1){
		k_sem_take(&trans_sem,K_FOREVER);
		myfsm = next_state(myfsm);
		enter_state(&myfsm, (k_uptime_get()-ti), format_msg);
		printk("%s",format_msg);
		 // Ativar blinking se o novo estado o exigir
		if (myfsm.tm == DISABLED) {
			blink_start(LED_C_YELLOW);
		}
		else if (myfsm.tm == NORMAL && myfsm.ts == C_RED_P_BLINK) {
			blink_start(LED_P_GREEN);
		}
		k_timer_start(&trans_timer,K_MSEC(myfsm.state_time),K_NO_WAIT);

	}

}

K_THREAD_DEFINE(ctrl_thd_id,CTRL_THD_STACKSIZE,controller_thread,NULL,NULL,NULL,CTRL_THD_PRIO,0,0);