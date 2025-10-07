/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"


typedef struct
{
	uint8_t state;
	uint8_t boton_anterior;
} FSM_t;

/* Exported functions prototypes ---------------------------------------------*/
void TIM4_Init(void);
void Display_7seg(uint8_t* sec_uni,uint8_t* sec_tent, uint8_t* min_uni, uint8_t* min_tent, uint8_t* hour_uni, uint8_t* hour_tent);
void SPI_Init(void);
void GPIO(void);
void States(FSM_t* fsm, uint8_t PIN, uint8_t nStates);
void read_button(uint8_t PIN, uint8_t* button);
void Increment_Decrement(uint32_t* time, uint16_t t, uint8_t uni);
void Blink_Display(uint8_t time, uint8_t PIN, uint8_t* uni);

/* Macros------------------------------------------------------------------*/

#define TIME_1S 1000
#define DEBBUG 1
#define TIME_24H 3600*24

#define PAUSE 0
#define START 1
#define RESET_0 2

#define SEC 0
#define MIN 1
#define HOUR 2

