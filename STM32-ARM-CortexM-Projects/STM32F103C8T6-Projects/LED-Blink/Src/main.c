/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Shehab
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

#include <stdint.h>
#include "F103_RCC_Interface.h"
#include "F103_GPIO_Interface.h"
int main(void)
{
	uint8_t val;
	RCC_voidAPB2EnablePeripheralClock(IOPA_EN);

	GPIOPinConfig_t LedOutputPin=
	{
			.PORT=PORTA,
			.PinNum=PIN2,
			.MODE=Output_2Mhz,
			.INPUT=Reserved,
			.OUTPUT=GPO_PPL,
			.PUPD=PullDown

	};

	GPIO_u8PinInit(&LedOutputPin);

	GPIOPinConfig_t LedInputPin=
		{
				.PORT=PORTA,
				.PinNum=PIN1,
				.MODE=Input,
				.INPUT=PUPD,
				.OUTPUT=GPO_PPL,
				.PUPD=PullUp

		};

		GPIO_u8PinInit(&LedInputPin);
    /* Loop forever */
	while(1)
	{

		GPIO_u8ReadPinValue(PORTA, PIN1, &val);
		if (val==0)
		{
			GPIO_u8SetPinValue(PORTA, PIN2, High);
		}
		else
		{
			GPIO_u8SetPinValue(PORTA, PIN2, Low);
		}
	}
}
