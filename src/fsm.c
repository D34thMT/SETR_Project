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

    state->ped_request = false;
}
/*
***********************************************************************************
*/
fsm_traffic_t fsm_transition(fsm_traffic_t current_state, fsm_event_t event){

	fsm_traffic_t new_state = current_state;
	
	switch(current_state.tm)
	{
		case BOOT:
			switch(event)
			{
			case ST_TIMEOUT_EV:
		    		new_state.tm = NORMAL;
				    new_state.ts = C_GREEN_P_RED;

			    	new_state.leds[LED_C_RED] = false;
			    	new_state.leds[LED_C_YELLOW] = false;
			    	new_state.leds[LED_C_GREEN] = true;
			    	new_state.leds[LED_P_RED] = true;
			    	new_state.leds[LED_P_GREEN] = false;

				break;
			default:
				break;
			}
		case NORMAL:
			switch(event)
			{
			case PED_REQUEST_EV:
				if ((current_state.ts == C_GREEN_P_RED) || (current_state.ts == C_YELLOW_P_RED)){
					new_state.ped_request = true;
				}
				break;
			case BLINK_PULSE_EV:
				if (current_state.ts == C_RED_P_BLINK){
					new_state.leds[LED_P_GREEN] = !current_state.leds[LED_P_GREEN];
				}
				return new_state;
			case ST_TIMEOUT_EV:
			    	switch (current_state.ts)
			    	{
			    	case C_GREEN_P_RED:
                        new_state.ts = C_YELLOW_P_RED;

                        new_state.leds[LED_C_RED] = false;
                        new_state.leds[LED_C_YELLOW] = true;
                        new_state.leds[LED_C_GREEN] = false;
                        new_state.leds[LED_P_RED] = true;
                        new_state.leds[LED_P_GREEN] = false;                
					    break;
			    
			    	case C_YELLOW_P_RED:
                        new_state.ts = C_RED_P_RED_BEFORE_P;

                        new_state.leds[LED_C_RED] = true;
                        new_state.leds[LED_C_YELLOW] = false;
                        new_state.leds[LED_C_GREEN] = false;
                        new_state.leds[LED_P_RED] = true;
                        new_state.leds[LED_P_GREEN] = false;
	    				break;
			    
			    	case C_RED_P_RED_BEFORE_P:
                        if (current_state.ped_request == true){ current_state.ped_request = false; }
                        new_state.ts = C_RED_P_GREEN;

                        new_state.leds[LED_C_RED] = true;
                        new_state.leds[LED_C_YELLOW] = false;
                        new_state.leds[LED_C_GREEN] = false;
                        new_state.leds[LED_P_RED] = false;
                        new_state.leds[LED_P_GREEN] = true;                
                        break;
                    
			    	case C_RED_P_GREEN:
                        new_state.ts = C_RED_P_BLINK;

                        new_state.leds[LED_C_RED] = true;
                        new_state.leds[LED_C_YELLOW] = false;
                        new_state.leds[LED_C_GREEN] = false;
                        new_state.leds[LED_P_RED] = false;
                        new_state.leds[LED_P_GREEN] = true;                
                        break;
			    
			    	case C_RED_P_BLINK:
                        new_state.ts = C_RED_P_RED_AFTER_P;

                        new_state.leds[LED_C_RED] = true;
                        new_state.leds[LED_C_YELLOW] = false;
                        new_state.leds[LED_C_GREEN] = false;
                        new_state.leds[LED_P_RED] = true;
                        new_state.leds[LED_P_GREEN] = false;                
                        break;
			    
			    	case C_RED_P_RED_AFTER_P:
                        new_state.ts = C_GREEN_P_RED;

                        new_state.leds[LED_C_RED] = false;
                        new_state.leds[LED_C_YELLOW] = false;
                        new_state.leds[LED_C_GREEN] = true;
                        new_state.leds[LED_P_RED] = true;
                        new_state.leds[LED_P_GREEN] = false; 
                        break;

				    default:
					    break;
				}
			}
		case DISABLED:
			break;
		
		default:
			break;
	}
	
	return new_state;
}