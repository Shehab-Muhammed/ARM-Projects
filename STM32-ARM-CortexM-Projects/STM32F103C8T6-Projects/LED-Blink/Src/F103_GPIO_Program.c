/************************************************************/
/*	@file GPIO_Program.c
 * 	@author Shehab Mohamed
 * 	@brief GPIO main source file including functions and its definitions
 */
#include <stdint.h>
#include "STM32F103xx_REG_FILE.h"
#include "ErrorStatus.h"

#include "F103_GPIO_Interface.h"
#include "F103_GPIO_Private.h"


static GPIO_RegDef_t* GPIOPort[GPIO_Peripheral_MaxNum]={GPIOA,GPIOB,GPIOC,GPIOD,GPIOE,GPIOF,GPIOG};


/************************************************************/
/*	@fn GPIO_u8PinInit
 * 	@brief the function initialize GPIO pins according to its input parameters
 * 	@parameter[in] PinConfig : The initialization value of pin
 * 	@retval ErrorStatus
 *
 */
uint8_t GPIO_u8PinInit			(const GPIOPinConfig_t* PinConfig)
{
	uint8_t Local_u8ErrorState =OK;
	if(PinConfig!= NULL)//Check if the pointer does not carry null address
	{
		if((PinConfig->PORT	<=PORTG) && (PinConfig->PinNum	<=PIN15))
		{

				/*Select GPIO Mode :input ,Output , Analog , Alternate function*/
				if(PinConfig->PinNum	<=PIN7 )
				{
					(GPIOPort[PinConfig->PORT]->CRL) &= ~(MODE_BMASK<<((PinConfig->PinNum)*MODE_PIN_BITS));//Clear the mode bits of pin 0 -> 7
					(GPIOPort[PinConfig->PORT]->CRL) &= ~(CNF_BMASK<<(((PinConfig->PinNum)*CNF_PIN_BITS)+2));//Clear the CNF bits of pin 0 -> 7

					(GPIOPort[PinConfig->PORT]->CRL) |=((PinConfig->MODE)<<((PinConfig->PinNum)*MODE_PIN_BITS));//Set Pin Mode from pin 0->7

					if (PinConfig->MODE==Input)
					{
						(GPIOPort[PinConfig->PORT]->CRL) |=((PinConfig->INPUT)<<(((PinConfig->PinNum)*CNF_PIN_BITS)+2));//Input mode-Set Pin CNF from pin 0->7
						(GPIOPort[PinConfig->PORT]->ODR) &=~((ODR_BITMask)<<(PinConfig->PinNum));//CLEAR the odr pin bit to set input mode
						(GPIOPort[PinConfig->PORT]->ODR) |=((PinConfig->PUPD)<<(PinConfig->PinNum));//set the input mode (pu-pd)

					}

					else
					{
						(GPIOPort[PinConfig->PORT]->CRL) |=((PinConfig->OUTPUT)<<(((PinConfig->PinNum)*CNF_PIN_BITS)+2));//Output-mode Set Pin CNF from pin 0->7
					}
				}
				else
				{
					(GPIOPort[PinConfig->PORT]->CRH)&= ~(MODE_BMASK<<(((PinConfig->PinNum)-8)*MODE_PIN_BITS));//Clear the mode bits of pin 8 -> 15
					(GPIOPort[PinConfig->PORT]->CRH)&= ~(CNF_BMASK<<((((PinConfig->PinNum)-8)*CNF_PIN_BITS)+2));//Clear the CNF bits of pin 8 -> 15

					(GPIOPort[PinConfig->PORT]->CRH)|= ((PinConfig->MODE)<<(((PinConfig->PinNum)-8)*MODE_PIN_BITS));//Set Pin Mode from pin 8->15

					if(PinConfig->MODE==Input)
					{
					(GPIOPort[PinConfig->PORT]->CRH)|= ((PinConfig->INPUT)<<((((PinConfig->PinNum)-8)*CNF_PIN_BITS)+2));//Input-mode Set Pin CNF from pin 8->15
					(GPIOPort[PinConfig->PORT]->ODR) &=~((ODR_BITMask)<<(PinConfig->PinNum));//CLEAR the odr pin bit to set input mode
					(GPIOPort[PinConfig->PORT]->ODR) |=((PinConfig->PUPD)<<(PinConfig->PinNum));//set the input mode (pu-pd)
					}

					else
					{

						(GPIOPort[PinConfig->PORT]->CRH)|= ((PinConfig->OUTPUT)<<((((PinConfig->PinNum)-8)*CNF_PIN_BITS)+2));//Output-mode Set Pin CNF from pin 0->7
					}
				}
		}
		else
		{
			Local_u8ErrorState=NOK;
		}
	}
	else
	{
		Local_u8ErrorState=NULL_PtrErr;
	}
	return Local_u8ErrorState;
}

/************************************************************/
/*	@fn GPIO_u8SetPinValue
 * 	@brief the function outputs a certain value on a output pin
 * 	@parameter[in] Port : The port number , get options @Port_t enum
 * 	@parameter[in] PinNum: the pin number , get options from @ PinNum_t
 * 	@parameter[in] PinVal:the pin value , get options from @PinVal_t
 * 	@retval ErrorStatus
 *
 */

uint8_t GPIO_u8SetPinValue		(Port_t Port,PinNum_t PinNum,PinVal_t PinVal)
{
	uint8_t Local_u8ErrorState=OK;
		if((Port<=PORTG) && (PinNum	<=PIN15))
		{
			switch(PinVal)
			{
				case Low:
					(GPIOPort[Port]->BRR)|=(1<<PinNum);
				break;

				case High:
					(GPIOPort[Port]->BSRR)|=(1<<PinNum);
				break;

				default :
					Local_u8ErrorState=NOK;
				break;
			}
		}
		else
		{
			Local_u8ErrorState=NOK;
		}
	return Local_u8ErrorState;
}
/********************************************************************/

uint8_t GPIO_u8ReadPinValue		(Port_t Port,PinNum_t PinNum,uint8_t* PinVal)
{
	uint8_t Local_u8ErrorState=OK;
		uint32_t State=0;
		State=((GPIOPort[Port])->IDR);
		State=((State>>PinNum)&1);
		*PinVal=(uint8_t)State;
	return Local_u8ErrorState;
}











