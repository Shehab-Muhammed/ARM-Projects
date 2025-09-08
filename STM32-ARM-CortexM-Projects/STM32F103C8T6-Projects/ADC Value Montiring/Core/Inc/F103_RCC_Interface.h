#ifndef RCC_Interface
#define RCC_Interface
/************************/
typedef enum
{
	AFIO_EN=0,
	RESERVED,
	IOPA_EN,
	IOPB_EN,
	IOPC_EN,
	IOPD_EN,
	IOPE_EN,
	IOPF_EN,
	IOPG_EN,
	ADC1_EN,
	ADC2_EN,
	TIM1_EN,
	SPI1_EN,
	TIM8_EN,
	USART1_EN,
	ADC3_EN=15,
	TIM9_EN=19,
	TIM10_EN,
	TIM11_EN,
}APB2_Peripherals_t;


void RCC_voidAPB2EnablePeripheralClock(APB2_Peripherals_t Peripheral);


/******/
#endif
