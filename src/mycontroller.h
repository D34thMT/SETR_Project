#ifndef H_MYCONTROLLER
#define H_MYCONTROLLER

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h> 

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h> 

/**
 * @brief Phase duration
 * 
 */
#define T_GREEN      5000
#define T_GREEN      5000
#define T_YELLOW     2000
#define T_RED        5000
#define T_BLINK      2000
#define T_BOOT       1000
#define T_SAFE       1000
#define T_DEBOUNCE     50
#define J_MAX          50

#define MAX_MSG_SIZE   80

#define MAX_MSG_SIZE   80

/**
 * @brief Enumerate the traffic light state
 * @brief Enumerate the traffic light state
 * 
 */
typedef enum {
    C_GREEN_P_RED,
    C_YELLOW_P_RED,
    C_RED_P_RED,
    C_RED_P_GREEN,
    C_RED_P_BLINK
} traffic_state_t;
typedef enum {
    C_GREEN_P_RED,
    C_YELLOW_P_RED,
    C_RED_P_RED,
    C_RED_P_GREEN,
    C_RED_P_BLINK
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
    int64_t trans_time;         // Transistion Timestamp
    int64_t state_time;         // Duration in each state
} fsm_traffic_t;

// Functions Prototypes
/**
 * @brief Init the finite state machine
 * 
 * @param state Variable with the struct with the finite state machine
 */
void state_init(fsm_traffic_t* state);
/**
 * @brief Compact and format the available info into the structured message for logging
 * 
 * @param msg Buffer for the structured message
 * @param current_state Information about the current state for logging
 */
void construct_msg(char* msg, fsm_traffic_t current_state);
/**
 * @brief Logs, updates and enters the new state of the finite state machine
 * 
 * @param new_state New State of the finite state machine
 * @param timestamp Timestamp of the transition 
 */
void enter_state(fsm_traffic_t* new_state, int64_t timestamp, char* msg);
/**
 * @brief Logic function to "compute" the next state in the finite state machine
 * 
 * @param current_state Current state of the finite state machine
 * @return fsm_traffic_t Next state of the finite state machine
 */
fsm_traffic_t next_state(fsm_traffic_t current_state);

#endif