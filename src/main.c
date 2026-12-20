#include <zephyr/kernel.h>
#include "mycontroller.h"
#include <zephyr/sys/printk.h>
//#include "leds.h"

// Define the stacksize used
#define CTRL_THD_STACKSIZE	2048// Controller Thread Stacksize
#define BLINK_THD_STACKSIZE 512	// Blink Thread StackSize

// Define prioritys
#define CTRL_THD_PRIO	4		// Controller Thread Priority
#define BLINK_THD_PRIO  7		// Blink Thread Priority

K_SEM_DEFINE(trans_sem, 0, 1);
K_SEM_DEFINE(blink_sem,0,1);

K_MUTEX_DEFINE(mutex);

// Initialize globals variables used
fsm_traffic_t myfsm;				// Compute the traffic finite state machine
char format_msg[MAX_MSG_SIZE];		// Compute the string which will hold the formatted message
struct k_timer trans_timer;			// Timer that will expiry in each transition
struct k_timer blink_timer;			// Timer to blink
int64_t	ti;							// Initial Time
bool blink = true;					// Blink led

static void expiry_transition_timer(struct k_timer *timer){
	k_sem_give(&trans_sem);
}

static void expiry_blink_timer(struct k_timer *timer){
	k_sem_give(&blink_sem);
}

void controller_thread(void){
	
	// Verify if leds could be configured
	int ret = leds_init();
	if (ret < 0) {
		printk("leds_init failed: %d\n", ret);
	}

	// Initialize the timer used for transistion
	k_timer_init(&trans_timer,expiry_transition_timer,NULL);
	// Initialize the timer used for blinking
	k_timer_init(&blink_timer,expiry_blink_timer,NULL);
	// Intialize the finite state machine 
	state_init(&myfsm);
	enter_state(&myfsm,0,format_msg);
	printk("%s",format_msg);
	ti = k_uptime_get();
	k_timer_start(&trans_timer,K_MSEC(T_BOOT),K_NO_WAIT);

	while(1){
		k_sem_take(&trans_sem,K_FOREVER);//usa-se K_FOREVER porque a thread não tem mais nada para fazer enquanto o sem não estiver disponível.

		k_mutex_lock(&mutex, K_FOREVER);

		myfsm = next_state(myfsm);
		k_timer_start(&trans_timer,K_MSEC(myfsm.state_time),K_NO_WAIT);		
		
		if(myfsm.ts == C_RED_P_RED_AFTER_P || myfsm.ts == C_RED_P_RED_BEFORE_P){
			k_timer_stop(&blink_timer);
			k_sem_take(&blink_sem, K_NO_WAIT);//evita que a blink_thread seja executada para nada
		}		

		enter_state(&myfsm, (k_uptime_get()- ti), format_msg);
		
		if (myfsm.ts == C_RED_P_BLINK){
			k_timer_start(&blink_timer,K_MSEC(250),K_MSEC(250));
		}

		k_mutex_unlock(&mutex);		
		printk("%s",format_msg);
	}
}

void blink_thread(void){
	while(1){
		k_sem_take(&blink_sem,K_FOREVER);
		k_mutex_lock(&mutex, K_FOREVER);

		if(myfsm.ts == C_RED_P_BLINK){
		myfsm.leds[LED_P_GREEN] = !myfsm.leds[LED_P_GREEN];
		leds_set(LED_P_GREEN, myfsm.leds[LED_P_GREEN]);
		}

		k_mutex_unlock(&mutex);
	}
}

K_THREAD_DEFINE(ctrl_thd_id,CTRL_THD_STACKSIZE,controller_thread,NULL,NULL,NULL,CTRL_THD_PRIO,0,0);
K_THREAD_DEFINE(blink_thd_id,BLINK_THD_STACKSIZE,blink_thread,NULL,NULL,NULL,BLINK_THD_PRIO,0,0);