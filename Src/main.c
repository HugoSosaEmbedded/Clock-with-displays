#include "main.h"

/*This program is used to create a clock with displays. The displays are multiplexed to avoid using a lot of PORTS. We can change hour
 * , set pause, reset and increment or decrement time with helping of push buttons. A peripheral timer is used to configure a counter
 * that help us to implement a delay without blocking CPU. Also, the program uses states machines to apply different configurations */


extern volatile uint32_t count; // this variable comes from a timer interruption to create delays without blocking CPU

extern void setup(void); // Function that set up peripheral
extern void Display_7seg(uint8_t* sec_uni,uint8_t* sec_tent, uint8_t* min_uni, uint8_t* min_tent, uint8_t* hour_uni, uint8_t* hour_tent);
extern void States(FSM_t* fsm, uint8_t PIN, uint8_t nStates); // Machine states function
extern void read_button(uint8_t PIN, uint8_t* button);


/*--------------------------------------------------Structure parameters------------------------------------------------------------------- */
FSM_t fsm1 = {PAUSE,0}; //Those parameters are configured to say to our machine state that start in PAUSE mode and the value of boton anterior
FSM_t fsm2 = {SEC,0}; //Those parameters are configured to say to our machine state that start in SEC mode and the value of boton anterior

int main(void)
{
	uint8_t sec_uni = 0, sec_tent = 0, min_uni = 0, min_tent = 0, hour_uni = 0, hour_tent = 0;
	uint32_t time = 0, sec, min, hours;
	uint8_t nuevo = 1;
	setup();

	while (1)
	{

		sec = time % 60;                     /* Variables configured to obtain sec, min, hours from time. It measured in seconds*/
		min = (time / 60) % 60;
		hours = (time / 3600) % 24;

		sec_uni = sec % 10;                   /* This part is to obtain digits in unit and tents for displays*/
		sec_tent = sec / 10;
		min_uni = min % 10;
		min_tent = min / 10;
		hour_uni = hours % 10;
		hour_tent = hours / 10;

		States(&fsm1,6,3);                     /*This functions configures the state machine providing parameters of structure, button pin and how many states have it*/
		States(&fsm2,7,3);

		if(count >= DEBBUG)
		{

			Display_7seg(&sec_uni,&sec_tent, &min_uni, &min_tent, &hour_uni, &hour_tent);

			if(time >= TIME_24H)
			{
				time = 0;
			}

			if(fsm1.state == START)  time++;

			else if(fsm1.state == PAUSE)
			{
				if(fsm2.state == SEC)
				{
					Increment_Decrement(&time, 1, 1);
				}

				else if(fsm2.state == MIN)
				{
					Increment_Decrement(&time, 60, 60);
				}

				else if(fsm2.state == HOUR)
				{
					Increment_Decrement(&time, 3600, 24);
				}

				nuevo = 1;

			}

			else if(fsm1.state == RESET_0)
			{

				if(nuevo)
				{
					time = 0;
					nuevo = 0;
				}

				else
				{
					time++;
				}

			}

			count = 0;
		}

	}

	return 0;
}

void Increment_Decrement(uint32_t* time, uint16_t t, uint8_t uni)  // Function to increment or decrement digit
{
	uint8_t button;
	uint8_t button1;
	static uint8_t boton_anterior = 0, boton_anterior0 = 0;

	read_button(8, &button);
	read_button(9, &button1);

	if(button == 1 && boton_anterior == 0) *time += t;
	boton_anterior = button;

	if(button1 == 1 && boton_anterior0 == 0)
	{
		if(*time < t)
		{
			*time = t*uni;
		}

		*time -= t;
	}
	boton_anterior0 = button1;
}
