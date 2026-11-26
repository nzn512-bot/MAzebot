#include "YEEP144.h"
#include "YEEP144_DCMotor.h"
#include "stm32h563xx.h"
#include "stm32h5xx_hal.h"
#include "YEEP144_DebugUART.h"
#include "stm32h5xx_hal_uart_ex.h"
#include"YEEP144_BluetoothUART.h"
#include"YEEP144_I2C.h"
#include"YEEP144_PushButton.h"
#include"stdbool.h"

bool YellowPressed = false;
bool BluePressed = false;


void spin(int speed, int direction){
    YEEP144_DCMotor_SetSpeed(4, speed);
    YEEP144_DCMotor_SetSpeed(2, speed);
    YEEP144_DCMotor_SetDirection(DCMOTOR4, direction);
    YEEP144_DCMotor_SetDirection(DCMOTOR2, direction);
}
void stop(){
    YEEP144_DCMotor_SetSpeed(4, 0);
    YEEP144_DCMotor_SetSpeed(2, 0);
    YEEP144_DCMotor_SetDirection(DCMOTOR4, DCMOTOR_STOP);
    YEEP144_DCMotor_SetDirection(DCMOTOR2, DCMOTOR_STOP);
}
void delay(int ms){
    HAL_Delay(ms);
}
void foward(int speed, int ms){
    YEEP144_DCMotor_SetSpeed(4, speed);
    YEEP144_DCMotor_SetSpeed(2, speed);
    YEEP144_DCMotor_SetDirection(DCMOTOR4, DCMOTOR_CCW);
    YEEP144_DCMotor_SetDirection(DCMOTOR2, DCMOTOR_CW);
}



int main(void){
    YEEP144_Init();
    YEEP144_DCMotor_Init();
    YEEP144_DebugUART_Init();
    YEEP144_Encoder1_Init();
    YEEP144_Encoder2_Init();
    YEEP144_PushButton_YellowInit();
    YEEP144_PushButton_BlueInit();



        
    while(1){
     

        if(YellowPressed){
            YellowPressed = false;
            BluePressed = false;
            stop();
        }
        if(BluePressed){
            BluePressed = false;
            YellowPressed = false;
            YEEP144_DebugUART_printf("Bluepressed");
            foward(2047, 2000);
           
        }

    }
    
}

void YEEP144_PushButton_YellowCallback(void){
    YellowPressed = true;
}

void YEEP144_PushButton_BlueCallback(void){
    BluePressed = true;
}

