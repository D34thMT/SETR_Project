#include "unity.h"
#include "mycontroller.h"

fsm_traffic_t teste;

void setUp(void){}
void tearDown(void){}

void testControllerInit(void){
    state_init(&teste);
    TEST_ASSERT_EQUAL_INT(0,teste.trans_time);
    TEST_ASSERT_EQUAL_INT(BOOT,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_RED,teste.ts);
    TEST_ASSERT_EQUAL_INT(T_BOOT,teste.state_time);
}

void testControllerNextState(void){
    state_init(&teste);

    teste = next_state(teste);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_GREEN_P_RED,teste.ts);
    TEST_ASSERT_EQUAL_INT(T_GREEN,teste.state_time);    

    teste = next_state(teste);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_YELLOW_P_RED,teste.ts);  
    TEST_ASSERT_EQUAL_INT(T_YELLOW,teste.state_time);  

    teste = next_state(teste);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_RED,teste.ts);
    TEST_ASSERT_EQUAL_INT(T_RED,teste.state_time);    
    
    teste = next_state(teste);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_GREEN,teste.ts);    
    TEST_ASSERT_EQUAL_INT(T_GREEN,teste.state_time);    

    teste = next_state(teste);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_BLINK,teste.ts);
    TEST_ASSERT_EQUAL_INT(T_BLINK,teste.state_time);    

    teste = next_state(teste);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_RED,teste.ts);    
    TEST_ASSERT_EQUAL_INT(T_RED,teste.state_time);

    teste = next_state(teste);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_GREEN_P_RED,teste.ts);   
    TEST_ASSERT_EQUAL_INT(T_GREEN,teste.state_time);     
}  

void testControllerConstructMSG(void){
    char msg[MAX_MSG_SIZE];
    
    state_init(&teste);
    construct_msg(msg,teste);
    TEST_ASSERT_EQUAL_STRING("STATE,0,BOOT\n",msg);

    teste = next_state(teste);
    construct_msg(msg,teste);
    TEST_ASSERT_EQUAL_STRING("STATE,0,C_GREEN, P_RED\n",msg);

    teste = next_state(teste);
    construct_msg(msg,teste);
    TEST_ASSERT_EQUAL_STRING("STATE,0,C_YELLOW, P_RED\n",msg);

    teste = next_state(teste);
    construct_msg(msg,teste);
    TEST_ASSERT_EQUAL_STRING("STATE,0,C_RED, P_RED\n",msg);
    
    teste = next_state(teste);
    construct_msg(msg,teste);
    TEST_ASSERT_EQUAL_STRING("STATE,0,C_RED, P_GREEN\n",msg);   
    
    teste = next_state(teste);
    construct_msg(msg,teste);
    TEST_ASSERT_EQUAL_STRING("STATE,0,C_RED, P_BLINK\n",msg);
    
    teste = next_state(teste);
    construct_msg(msg,teste);
    TEST_ASSERT_EQUAL_STRING("STATE,0,C_RED, P_RED\n",msg);

    teste = next_state(teste);
    construct_msg(msg,teste);
    TEST_ASSERT_EQUAL_STRING("STATE,0,C_GREEN, P_RED\n",msg);
}

void testControllerEnterState(void){
    char msg[MAX_MSG_SIZE];
    
    state_init(&teste);
    TEST_ASSERT_EQUAL_INT(BOOT,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_RED,teste.ts);
    TEST_ASSERT_EQUAL_INT(T_BOOT,teste.state_time);
    construct_msg(msg,teste);
    TEST_ASSERT_EQUAL_STRING("STATE,0,BOOT\n",msg);
    
    
    teste = next_state(teste);
    enter_state(&teste,1000,msg);
    TEST_ASSERT_EQUAL_INT(T_GREEN,teste.state_time);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_GREEN_P_RED,teste.ts);    
    TEST_ASSERT_EQUAL_STRING("STATE,1000,C_GREEN, P_RED\n",msg);

    teste = next_state(teste);
    enter_state(&teste,6000,msg);
    TEST_ASSERT_EQUAL_INT(T_YELLOW,teste.state_time);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_YELLOW_P_RED,teste.ts);    
    TEST_ASSERT_EQUAL_STRING("STATE,6000,C_YELLOW, P_RED\n",msg);

    teste = next_state(teste);
    enter_state(&teste,8000,msg);
    TEST_ASSERT_EQUAL_INT(T_RED,teste.state_time);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_RED,teste.ts);    
    TEST_ASSERT_EQUAL_STRING("STATE,8000,C_RED, P_RED\n",msg);

    teste = next_state(teste);
    enter_state(&teste,9000,msg);
    TEST_ASSERT_EQUAL_INT(T_GREEN,teste.state_time);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_GREEN,teste.ts);    
    TEST_ASSERT_EQUAL_STRING("STATE,9000,C_RED, P_GREEN\n",msg);

    teste = next_state(teste);
    enter_state(&teste,14000,msg);
    TEST_ASSERT_EQUAL_INT(T_BLINK,teste.state_time);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_BLINK,teste.ts);    
    TEST_ASSERT_EQUAL_STRING("STATE,14000,C_RED, P_BLINK\n",msg);

    teste = next_state(teste);
    enter_state(&teste,15000,msg);
    TEST_ASSERT_EQUAL_INT(T_RED,teste.state_time);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_RED_P_RED,teste.ts);    
    TEST_ASSERT_EQUAL_STRING("STATE,15000,C_RED, P_RED\n",msg);

    teste = next_state(teste);
    enter_state(&teste,16000,msg);
    TEST_ASSERT_EQUAL_INT(T_GREEN,teste.state_time);
    TEST_ASSERT_EQUAL_INT(NORMAL,teste.tm);
    TEST_ASSERT_EQUAL_INT(C_GREEN_P_RED,teste.ts);    
    TEST_ASSERT_EQUAL_STRING("STATE,16000,C_GREEN, P_RED\n",msg);
}

int main(void)
{
	UNITY_BEGIN();

    RUN_TEST(testControllerInit);
    RUN_TEST(testControllerNextState);
    RUN_TEST(testControllerConstructMSG);
    RUN_TEST(testControllerEnterState);

	return UNITY_END();
}