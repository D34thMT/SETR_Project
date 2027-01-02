#include "mycontroller.h"
#include "leds.h"
/**
 * @brief Phase duration
 * 
 */
#define T_GREEN         5000
#define T_RED           5000
#define T_YELLOW        2000
#define T_BLINK         2000
#define T_BOOT          1000
#define T_SAFE          1000
#define T_BLINK_PULSE   250
#define T_WAIT          5000 

#define MAX_MSG_SIZE    80 // Compute the string which will hold the formatted message

#define CTRL_THD_STACKSIZE	2048// Controller Thread Stacksize
#define CTRL_THD_PRIO	    4		// Controller Thread Priority
/*FALTA DOCUMENTAR AS FUNÇÕES AQUI COM O DOXYGEN*/


//https://docs.zephyrproject.org/latest/kernel/services/data_passing/message_queues.html
K_MSGQ_DEFINE(my_msgq, sizeof( fsm_event_t), 10, 1);


struct k_timer trans_timer;			// Timer that will expiry in each transition
struct k_timer blink_timer;			// Timer to blink


static void expiry_transition_timer(struct k_timer *timer);
static void expiry_blink_timer(struct k_timer *timer);
static const char* state_to_str(traffic_state_t current_state);
static void construct_event_msg(char* msg, int64_t timestamp, char* event_msg);
static void timers_start(const fsm_traffic_t *fsm);

/*
***********************************************************************************
*/

static void controller_thread(void){

    fsm_traffic_t myfsm;
    fsm_event_t ev;    
    int64_t served_time = 0;

    // Verify if leds could be configured
	int ret = leds_init();
	if (ret < 0) {
		printk("leds_init failed: %d\n", ret);
	}

    ret = button_init();
    if (ret < 0) {
        printk("button init failed: %d\n", ret);
    }

    // Initialize the timer used for transistion
	k_timer_init(&trans_timer,expiry_transition_timer,NULL);
	// Initialize the timer used for blinking
	k_timer_init(&blink_timer,expiry_blink_timer,NULL);
	// Intialize the finite state machine 
	fsm_init(&myfsm);

    char format_msg[MAX_MSG_SIZE]; 
    int64_t ti = k_uptime_get();

    enter_state(&myfsm, 0, format_msg);
    timers_start(&myfsm);
    printk("%s", format_msg);

    while(1){
        k_msgq_get(&my_msgq, &ev, K_FOREVER);

        int64_t now = k_uptime_get() - ti;
        fsm_traffic_t next = fsm_transition(myfsm, ev);

        bool state_change = (next.tm != myfsm.tm || next.ts != myfsm.ts);

        if (ev == PED_REQUEST_EV) {
            construct_event_msg(format_msg, now, "PEDESTRIAN_BUTTON");
            printk("%s", format_msg);
        }

        if (!myfsm.ped_request && next.ped_request) {
            construct_event_msg(format_msg, now, "PEDESTRIAN_REQUEST_PENDING");
            printk("%s", format_msg);
        }        

        if (myfsm.ped_request && !next.ped_request) {
            served_time = k_uptime_get();
            construct_event_msg(format_msg, now, "PEDESTRIAN_REQUEST_SERVED");
            printk("%s", format_msg);
        }

        if (now - served_time >= T_WAIT){button_enable();}

        myfsm = next;

        if(!state_change){
            leds_update(myfsm.leds);
            continue; //prox iteração
        }

        enter_state(&myfsm, now, format_msg);
        timers_start(&myfsm);
        printk("%s", format_msg);
    }
}
K_THREAD_DEFINE(ctrl_thd_id,CTRL_THD_STACKSIZE,controller_thread,NULL,NULL,NULL,CTRL_THD_PRIO,0,0);

//não sei se isto tudo é equovalente em termos de jitter com o que tinhamos

/*
********************************************************************************************
*/
static const char* state_to_str(traffic_state_t current_state){
    switch (current_state)
    {
    case C_GREEN_P_RED:
        return "C_GREEN, P_RED";
    case C_YELLOW_P_RED:
        return "C_YELLOW, P_RED";
    case C_RED_P_RED_BEFORE_P:
    case C_RED_P_RED_AFTER_P:    
        return "C_RED, P_RED";
    case C_RED_P_GREEN:
        return "C_RED, P_GREEN";
    case C_RED_P_BLINK:
        return "C_RED, P_BLINK";        
    default:
        return "NADA";
    }
}
/*
********************************************************************************************
*/
void enter_state(fsm_traffic_t* new_state, int64_t timestamp, char* msg){
    leds_update(new_state->leds);
    construct_msg(msg, *new_state, timestamp);
}

/*
********************************************************************************************
*/
// https://devzone.nordicsemi.com/f/nordic-q-a/80810/snprintf-int64_t-not-working
void construct_msg(char* msg, fsm_traffic_t current_state, int64_t timestamp){
    switch (current_state.tm)
    {
    case BOOT:
        snprintf(msg,MAX_MSG_SIZE,"STATE,%"PRId64",BOOT\n",timestamp);
        break;
    case DISABLED:
        snprintf(msg,MAX_MSG_SIZE,"\n");
        break;
    case NORMAL:
        snprintf(msg,MAX_MSG_SIZE,"STATE,%"PRId64",%s\n",timestamp,state_to_str(current_state.ts));
    break;

    default:
        break;
    }
}

static void construct_event_msg(char* msg, int64_t timestamp, char* event_msg){
	snprintf(msg,MAX_MSG_SIZE,"EVENT,%"PRId64",%s\n",timestamp,event_msg);
}

 
/*
***********************************************************************************
*/

int64_t state_duration(const fsm_traffic_t* fsm_state){

    if(fsm_state->tm == BOOT){
        return T_BOOT;
    }
    if(fsm_state->tm == DISABLED){
        return 0; /*não tem limite de tempo este modo*/
    }

    switch(fsm_state->ts){
        case C_GREEN_P_RED:
            return T_GREEN;
        case C_YELLOW_P_RED:
            return T_YELLOW;
        case C_RED_P_RED_BEFORE_P:
        case C_RED_P_RED_AFTER_P:
            return T_SAFE;
        case C_RED_P_GREEN:
            return T_RED;
        case C_RED_P_BLINK:
            return T_BLINK;
        default:
        return 0;
        break;
    }
}

/*
***********************************************************************************
*/

static void timers_start(const fsm_traffic_t *fsm){
    int64_t duration = state_duration(fsm);
    
    bool blink;
    
    if(fsm->tm == DISABLED || (fsm->tm == NORMAL && fsm->ts == C_RED_P_BLINK)){
        blink = true;
    } else {
        blink = false;
    }

    if(duration > 0){
        k_timer_start(&trans_timer, K_MSEC(duration), K_NO_WAIT);
    }else{
        k_timer_stop(&trans_timer);
    }

    if(blink){
        k_timer_start(&blink_timer, K_MSEC(T_BLINK_PULSE), K_MSEC(T_BLINK_PULSE));
    }else{
        k_timer_stop(&blink_timer);
    }
}

void controller_ped_request(){
    fsm_event_t ev = PED_REQUEST_EV;
    k_msgq_put(&my_msgq, &ev, K_NO_WAIT);
}