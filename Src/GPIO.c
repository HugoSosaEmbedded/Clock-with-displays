#include "main.h"

void GPIO(void)
{
	/*---------------PORTS FROM PB0 to PB6 as output ----------------*/
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN; //Clock GPIO B enabled
	GPIOB->MODER &= ~(0x3FFF<<0);
	GPIOB->MODER |= (0x1555<<0); // Ports are configures as output from PB0 to PB6;
	GPIOB->OTYPER &= ~(0x3F<<0); // Output push-pull
	GPIOB->OSPEEDR &= ~(0x3FFF<<0);
	GPIOB->OSPEEDR |= (0x1555<<0); // Medium speed
	GPIOB->PUPDR &= ~(0x3FFF<<0); // No pull-up, pull-down

	/*-----------PORTS from A0 to A5 are configured as output-----------------*/
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	GPIOA->MODER &= ~(0xFFF<<0); // Clean ports PA0 and PA1
	GPIOA->MODER |= (0x555<<0); // Port A0 and PA1 are configured as output
	GPIOA->OTYPER &= ~(0x1F<<0); // Output push-pull
	GPIOA->OSPEEDR &= ~(0xFFF<<0);
	GPIOA->OSPEEDR |= (0x555<<0); //Medium speed
	GPIOA->PUPDR &= ~(0xFFF<<0); //No pull-up, pull-down

	/*-------------------------------BUTTONS------------------------------*/

	GPIOA->MODER &= ~(0xFF<<12); // PA6 to PA9 as input
	GPIOA->OSPEEDR &= ~(0xFF<<12);
	GPIOA->OSPEEDR |= (0x55<<12); //Medium speed
	GPIOA->PUPDR &= ~(0xFF<<12);
	GPIOA->PUPDR |= (0xAA<<12); //pull-down



}




