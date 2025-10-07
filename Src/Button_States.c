#include "main.h"

/*This function create different states machine depending of number of states and the PIN of GPIOA*/

void States(FSM_t* fsm, uint8_t PIN, uint8_t nStates)
{
	uint8_t button = (GPIOA->IDR & (1<<PIN)) ? 1 : 0;

	if (button == 1 && fsm->boton_anterior == 0)
	{
		fsm->state++;
		if(fsm->state == nStates)
		{
			fsm->state = 0;
		}
	}

	fsm->boton_anterior = button;

}

void read_button(uint8_t PIN, uint8_t* button)
{
	*button = (GPIOA->IDR & (1<<PIN)) ? 1 : 0;
}
