#include "DIO.h"
#include "stm32f4xx.h"

#define PIN_0 0
#define PIN_1 1
#define PIN_2 2
#define PIN_4 4
#define PIN_13 13
#define PIN_3 3
#define PIN_5 5


void delay(volatile uint32 time) {
    while(time--);
}

int main(void) {


    RCC->AHB1ENR |= (1 << 0);
    RCC->AHB1ENR |= (1 << 2);
    RCC->AHB1ENR |= (1 << 1);
    // Outputs
    ApplyDir(PORT_A, PIN_0, DIR_OUTPUT);
    ApplyDir(PORT_A, PIN_1, DIR_OUTPUT);
    ApplyDir(PORT_A, PIN_2, DIR_OUTPUT);

    SetOutputType(PORT_A, PIN_0, OUT_PP);
    SetOutputType(PORT_A, PIN_1, OUT_PP);
    SetOutputType(PORT_A, PIN_2, OUT_PP);

    SetOutputSpeed(PORT_A, PIN_0, HIGH_SPEED);
    SetOutputSpeed(PORT_A, PIN_1, HIGH_SPEED);
    SetOutputSpeed(PORT_A, PIN_2, HIGH_SPEED);

    Dio_ConfigType DioConfig[] = {
        {PORT_A, 0, DIR_OUTPUT, OUT_PP, HIGH_SPEED, NO_PULL},
        {PORT_A, 1, DIR_OUTPUT, OUT_PP, HIGH_SPEED, NO_PULL},
        {PORT_A, 4, DIR_INPUT,  OUT_PP, LOW_SPEED,  PULL_UP},
        {PORT_C,13, DIR_OUTPUT, OUT_PP, LOW_SPEED,  NO_PULL},
		 {PORT_A, PIN_5,  DIR_INPUT,  OUT_PP, LOW_SPEED, NO_PULL},
		 {PORT_B, PIN_3,  DIR_INPUT,  OUT_PP, LOW_SPEED, NO_PULL},
		 {PORT_C, PIN_13, DIR_OUTPUT, OUT_PP, LOW_SPEED, NO_PULL},

        // END MARKER
        {0, 16, 0, 0, 0, 0}
    };


    while(1) {
    	 uint8 PA5 = Dio_ReadChannel(PORT_A, PIN_5);
    	 uint8 PB3 = Dio_ReadChannel(PORT_B, PIN_3);

    	        if (PA5 == STD_HIGH && PB3 == STD_LOW) {

    	            Dio_WriteChannel(PORT_C, PIN_13, STD_HIGH);
    	        }
    	        else if (PA5 == STD_LOW && PB3 == STD_HIGH) {

    	            Dio_WriteChannel(PORT_C, PIN_13, STD_LOW);
    	        }
    	        else {

    	            Dio_ToggleChannel(PORT_C, PIN_13);

    	        }

        // RED
        Dio_WriteChannel(PORT_A, PIN_0, STD_HIGH);
        Dio_WriteChannel(PORT_A, PIN_1, STD_LOW);
        Dio_WriteChannel(PORT_A, PIN_2, STD_LOW);
        delay(10000000);

        // YELLOW
        Dio_WriteChannel(PORT_A, PIN_0, STD_LOW);
        Dio_WriteChannel(PORT_A, PIN_1, STD_HIGH);
        Dio_WriteChannel(PORT_A, PIN_2, STD_LOW);
        delay(5000000);

        // GREEN
        Dio_WriteChannel(PORT_A, PIN_0, STD_LOW);
        Dio_WriteChannel(PORT_A, PIN_1, STD_LOW);
        Dio_WriteChannel(PORT_A, PIN_2, STD_HIGH);
        delay(10000000);
    }
}
