#ifndef H_MYCONTROLLER
#define H_MYCONTROLLER

#include <stdint.h>
#include <inttypes.h> 
#include <zephyr/kernel.h>

#include "fsm.h"



/**
 * @brief Compact and format the available info into the structured message for logging
 * 
 * @param msg Buffer for the structured message
 * @param current_state Information about the current state for logging
 */
static void construct_msg(char* msg, fsm_traffic_t current_state, int64_t timestamp);


/**
 * @brief Logs, updates and enters the new state of the finite state machine
 * 
 * @param new_state New State of the finite state machine
 * @param timestamp Timestamp of the transition 
 */
static void enter_state(fsm_traffic_t* new_state, int64_t timestamp, char* msg);

static int64_t state_duration(const fsm_traffic_t* fsm_state);


#endif