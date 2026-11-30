#ifndef H_MYCONTROLLER
#define H_MYCONTROLLER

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
typedef enum car_traffic_state{
    C_GREEN,
    C_YELLOW,
    C_RED
};

/**
 * @brief Enumerate the traffic light state for pedestrian POV
 * 
 */
typedef enum ped_traffic_state{
    P_GREEN,
    P_BLINK,
    P_RED
};


#endif