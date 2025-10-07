#include "main.h"
#include "stm32f4xx_it.h"

volatile uint32_t count = 0, count_1 =0;

void TIM4_IRQHandler(void)
{
	if(TIM4->SR & TIM_SR_UIF) // UIF is set by hardware on an update event
	{
		count++;
		count_1++;
		TIM4->SR &= ~TIM_SR_UIF; // Clean UIF to get out of interruption
	}
}
