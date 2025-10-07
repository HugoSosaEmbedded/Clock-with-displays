#include "main.h"

/*Function that multiplex display to simulate that all are on. Also this function when we are in PAUSE mode, the displays blink
 * depending of what digit we want to modify*/

uint8_t display_number = 0;
extern volatile uint32_t count_1;
extern FSM_t fsm2, fsm1;

void Display_7seg(uint8_t* sec_uni,uint8_t* sec_tent, uint8_t* min_uni, uint8_t* min_tent, uint8_t* hour_uni, uint8_t* hour_tent)
{

	GPIOA->ODR &= ~((1<<0) | (1<<1) | (1<<2) | (1<<3) | (1<<4) | (1<<5));
	GPIOB->ODR = 0x00;

	if(display_number == 0)
	{
		Blink_Display(SEC, 5, sec_uni);
	}

	else if(display_number == 1)
	{
		Blink_Display(SEC, 4, sec_tent);
	}

	else if(display_number == 2)
	{
		Blink_Display(MIN, 3, min_uni);
	}

	else if(display_number == 3)
	{
		Blink_Display(MIN, 2, min_tent);
	}

	else if(display_number == 4)
	{
		Blink_Display(HOUR, 1, hour_uni);

	}
	else
	{
		Blink_Display(HOUR, 0, hour_tent);

	}

	display_number += 1;

	if(display_number == 6)
	{
		display_number = 0;
	}

}

void Blink_Display(uint8_t time, uint8_t PIN, uint8_t* uni)
{
	uint8_t display[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x67};

	if(fsm2.state == time && fsm1.state == PAUSE)
		{

			if(count_1 >= 500)
			{
				GPIOB->ODR = display[*uni];
			}

			if(count_1 >= 1000)
			{
				GPIOB->ODR = 0x00;
				count_1 = 0;
			}
		}

	else GPIOB->ODR = display[*uni];

	GPIOA->ODR |= (1<<PIN);
}
