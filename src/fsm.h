#ifndef FSM_H
#define FSM_H

#include <stdbool.h>
#include <stdint.h>
#include "leds.h"
#include "button.h"



/**
 * @brief Enumerate the traffic light state
 * 
 */
typedef enum{
    C_GREEN_P_RED,
    C_YELLOW_P_RED,
    C_RED_P_RED_BEFORE_P,
    C_RED_P_GREEN,
    C_RED_P_BLINK,
    C_RED_P_RED_AFTER_P
} traffic_state_t;

/**
 * @brief Enumerate the possible modes in the controller
 * 
 */
typedef enum{
    BOOT,
    DISABLED,
    NORMAL
} traffic_mod;


/**
 * @brief Finite State Machine of the controller
 * 
 */
typedef struct {
    traffic_state_t ts;         // Traffic State
    traffic_mod tm;             // Traffic Mode
    bool leds[LED_COUNT];       // Led outputs given by enum led_id
    bool ped_request;           // Pedestrian Request
} fsm_traffic_t;

/**
 * @brief Enumerate the possible events
 * 
 */
typedef enum{
    ST_TIMEOUT_EV,      // State timeout event
    BLINK_PULSE_EV,     // The blink pulse
    PED_REQUEST_EV      // Pedestrian Request event - Button Pressed 
} fsm_event_t;

// Functions Prototypes
/**
 * @brief Init the finite state machine
 * 
 * @param state Variable with the struct with the finite state machine
 */
void fsm_init(fsm_traffic_t* state);

/**
 * @brief Logic function to "compute" the next state in the finite state machine
 * 
 * @param current_state Current state of the finite state machine
 * @return fsm_traffic_t Next state of the finite state machine
 */
fsm_traffic_t fsm_transition(fsm_traffic_t current_state, fsm_event_t event);

#endif