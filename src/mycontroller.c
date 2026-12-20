#include "mycontroller.h"
#include "leds.h"
/**
 * @brief Flag used to know if we go to P_GREEN or C_GREEN
 * 
 * esta flag criava uma variável que descrevia de certa forma o estado e
 * estava fora da estrutura fsm_traffic_t, e isso trazia alguma complexidade 
 * desnecessária (explicado no word)
 */
//static bool pedestrian_transition = true;

/**
 * @brief Transform enum variable into a string
 * 
 * @param current_state Current state information 
 * @return const char*  String of the state
 */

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
void state_init(fsm_traffic_t* state){
    state->trans_time = 0;
    state->tm = BOOT;
    state->ts = C_RED_P_RED_BEFORE_P;
    state->state_time = T_BOOT;

    state->leds[LED_C_RED] = true;
    state->leds[LED_C_YELLOW] = false;
    state->leds[LED_C_GREEN] = false;
    state->leds[LED_P_RED] = true;
    state->leds[LED_P_GREEN] = false;
    
}

/*
********************************************************************************************
*/
// https://devzone.nordicsemi.com/f/nordic-q-a/80810/snprintf-int64_t-not-working
void construct_msg(char* msg, fsm_traffic_t current_state ){
    switch (current_state.tm)
    {
    case BOOT:
        snprintf(msg,MAX_MSG_SIZE,"STATE,%"PRId64",BOOT\n",current_state.trans_time);
        break;
    case DISABLED:
        snprintf(msg,MAX_MSG_SIZE,"\n");
        break;
    case NORMAL:
        snprintf(msg,MAX_MSG_SIZE,"STATE,%"PRId64",%s\n",current_state.trans_time,state_to_str(current_state.ts));
    break;

    default:
        break;
    }
}

 
/*
***********************************************************************************
*/
void enter_state(fsm_traffic_t* new_state, int64_t timestamp, char* msg){
    new_state->trans_time = timestamp;
    leds_update(new_state->leds);
    construct_msg(msg, *new_state);
}

/*
***********************************************************************************
*/

fsm_traffic_t next_state(fsm_traffic_t current_state){
    fsm_traffic_t new_state = current_state;

    switch (current_state.tm)
    {
    case BOOT:
            new_state.tm = NORMAL;
            new_state.ts = C_GREEN_P_RED;
            new_state.state_time = T_GREEN;

            new_state.leds[LED_C_RED] = false;
            new_state.leds[LED_C_YELLOW] = false;
            new_state.leds[LED_C_GREEN] = true;
            new_state.leds[LED_P_RED] = true;
            new_state.leds[LED_P_GREEN] = false;

        break;
    case DISABLED:
            /* O CODIGO ABAIXO É DO ESTADO ATUAL. não se sabe o proximo aqui
            new_state.leds[LED_C_RED] = false;
            new_state.leds[LED_C_YELLOW] = true; //initial value, it blinks
            new_state.leds[LED_C_GREEN] = false;
            new_state.leds[LED_P_RED] = false;
            new_state.leds[LED_P_GREEN] = false;
            */
        break;
    case NORMAL:
            switch (current_state.ts)
            {
            case C_GREEN_P_RED:
                new_state.ts = C_YELLOW_P_RED;
                new_state.state_time = T_YELLOW;

                new_state.leds[LED_C_RED] = false;
                new_state.leds[LED_C_YELLOW] = true;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = true;
                new_state.leds[LED_P_GREEN] = false;                
                break;
            
            case C_YELLOW_P_RED:
                new_state.ts = C_RED_P_RED_BEFORE_P;
                new_state.state_time = T_SAFE;

                new_state.leds[LED_C_RED] = true;
                new_state.leds[LED_C_YELLOW] = false;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = true;
                new_state.leds[LED_P_GREEN] = false;
                break;
            
            case C_RED_P_RED_BEFORE_P:
                new_state.ts = C_RED_P_GREEN;
                new_state.state_time = T_GREEN;

                new_state.leds[LED_C_RED] = true;
                new_state.leds[LED_C_YELLOW] = false;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = false;
                new_state.leds[LED_P_GREEN] = true;                
                break;
            
            case C_RED_P_GREEN:
                new_state.ts = C_RED_P_BLINK;
                new_state.state_time = T_BLINK;

                new_state.leds[LED_C_RED] = true;
                new_state.leds[LED_C_YELLOW] = false;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = false;
                new_state.leds[LED_P_GREEN] = true;                
                break;
            
            case C_RED_P_BLINK:
                new_state.ts = C_RED_P_RED_AFTER_P;
                new_state.state_time = T_SAFE;

                new_state.leds[LED_C_RED] = true;
                new_state.leds[LED_C_YELLOW] = false;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = true;
                new_state.leds[LED_P_GREEN] = false;                
                break;
            
            case C_RED_P_RED_AFTER_P:
                new_state.ts = C_GREEN_P_RED;
                new_state.state_time = T_GREEN;

                new_state.leds[LED_C_RED] = false;
                new_state.leds[LED_C_YELLOW] = false;
                new_state.leds[LED_C_GREEN] = true;
                new_state.leds[LED_P_RED] = true;
                new_state.leds[LED_P_GREEN] = false; 
                break;

            default:
                break;
            }
        break;
    default:
        break;
    }

    return new_state;
}
