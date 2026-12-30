#include <stdbool.h>

#include "fsm.h"


/*
********************************************************************************************
*/
void fsm_init(fsm_traffic_t* state){
    state->tm = BOOT;
    state->ts = C_RED_P_RED_BEFORE_P;

    state->leds[LED_C_RED] = true;
    state->leds[LED_C_YELLOW] = false;
    state->leds[LED_C_GREEN] = false;
    state->leds[LED_P_RED] = true;
    state->leds[LED_P_GREEN] = false;
    
}
/*
***********************************************************************************
*/
fsm_traffic_t fsm_transition(fsm_traffic_t current_state, fsm_event_t event){
    fsm_traffic_t new_state = current_state;


    if(event == BLINK_PULSE_EV){
        if(current_state.tm == NORMAL && current_state.ts == C_RED_P_BLINK){
            new_state.leds[LED_P_GREEN] = !current_state.leds[LED_P_GREEN];
        }
        return new_state; //que é o mesmo
    } //adicionar aqui depois o modo disabled


    switch (current_state.tm)
    {
    case BOOT:
            new_state.tm = NORMAL;
            new_state.ts = C_GREEN_P_RED;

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
                //new_state.state_time = T_YELLOW;

                new_state.leds[LED_C_RED] = false;
                new_state.leds[LED_C_YELLOW] = true;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = true;
                new_state.leds[LED_P_GREEN] = false;                
                break;
            
            case C_YELLOW_P_RED:
                new_state.ts = C_RED_P_RED_BEFORE_P;
                //new_state.state_time = T_SAFE;

                new_state.leds[LED_C_RED] = true;
                new_state.leds[LED_C_YELLOW] = false;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = true;
                new_state.leds[LED_P_GREEN] = false;
                break;
            
            case C_RED_P_RED_BEFORE_P:
                new_state.ts = C_RED_P_GREEN;
                //new_state.state_time = T_GREEN;

                new_state.leds[LED_C_RED] = true;
                new_state.leds[LED_C_YELLOW] = false;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = false;
                new_state.leds[LED_P_GREEN] = true;                
                break;
            
            case C_RED_P_GREEN:
                new_state.ts = C_RED_P_BLINK;
                //new_state.state_time = T_BLINK;

                new_state.leds[LED_C_RED] = true;
                new_state.leds[LED_C_YELLOW] = false;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = false;
                new_state.leds[LED_P_GREEN] = true;                
                break;
            
            case C_RED_P_BLINK:
                new_state.ts = C_RED_P_RED_AFTER_P;
                //new_state.state_time = T_SAFE;

                new_state.leds[LED_C_RED] = true;
                new_state.leds[LED_C_YELLOW] = false;
                new_state.leds[LED_C_GREEN] = false;
                new_state.leds[LED_P_RED] = true;
                new_state.leds[LED_P_GREEN] = false;                
                break;
            
            case C_RED_P_RED_AFTER_P:
                new_state.ts = C_GREEN_P_RED;
                //new_state.state_time = T_GREEN;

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
