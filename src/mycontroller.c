#include "mycontroller.h"

static car_traffic_state_t next_car_state (car_traffic_state_t car){
    car_traffic_state_t next_car;
    if(car == C_GREEN){
        next_car = C_YELLOW;
    } else if (car == C_YELLOW){
        next_car = C_RED;
    } else{
        next_car = C_GREEN;
    }
    return next_car;
};

static ped_traffic_state_t next_ped_state (ped_traffic_state_t ped){
    ped_traffic_state_t next_ped;
    if(ped == P_GREEN){
        next_ped = P_BLINK;
    } else if (ped == P_BLINK){
        next_ped = P_RED;
    } else{
        next_ped = P_GREEN;
    }
    return next_ped;
};

void fsm_init(fsm_traffic_t* fsm){
    fsm->state_boot = true;
    fsm->state_boot = false;
    fsm->car = C_RED;
    fsm->ped = P_RED;
}

void fsm_enter_state(fsm_traffic_t* fsm,int64_t timestamp_ms){
    if (fsm->state_boot == true){
        
    }
}
