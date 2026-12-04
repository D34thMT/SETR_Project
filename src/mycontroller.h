#ifndef H_MYCONTROLLER
#define H_MYCONTROLLER

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Phase duration
 * 
 */
#define T_GREEN     10000
#define T_YELLOW     2000
#define T_RED       10000
#define T_BOOT       1000
#define T_SAFE       1000
#define T_DEBOUNCE     50
#define J_MAX          50

/**
 * @brief Enumerate the traffic light state for car POV
 * 
 */
typedef enum {
    C_GREEN,
    C_YELLOW,
    C_RED
} car_traffic_state_t;

/**
 * @brief Enumerate the traffic light state for pedestrian POV
 * 
 */
typedef enum{
    P_GREEN,
    P_BLINK,
    P_RED
} ped_traffic_state_t;

/**
 * @brief Finite State Machine of the controller
 * 
 */
typedef struct {
    bool state_boot;
    bool state_disabled;
    car_traffic_state_t car;
    ped_traffic_state_t ped;
} fsm_traffic_t;

// Functions Prototypes
/**
 * @brief Initialize the finite state machine CAR->RED PED->RED BOOT->1 DISABLED->1
 * 
 * @param fsm 
 */
void fsm_init(fsm_traffic_t* fsm);
/**
 * @brief 
 * 
 * @param new_fsm 
 */
void fsm_enter_state(fsm_traffic_t* new_fsm,int64_t );
/**
 * @brief 
 * 
 * @param current_fsm 
 */
void fsm_next_state(fsm_traffic_t* current_fsm);



#endif