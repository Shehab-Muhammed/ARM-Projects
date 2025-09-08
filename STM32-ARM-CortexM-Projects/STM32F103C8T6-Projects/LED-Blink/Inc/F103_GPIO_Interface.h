#ifndef F103_GPIO_Interface
#define F103_GPIO_Interface
/*__________________________*/
/******
 * @Port_t enum
 */
typedef enum
{
	PORTA=0,
	PORTB,
	PORTC,
	PORTD,
	PORTE,
	PORTF,
	PORTG
}Port_t;
/******
 * @PinNum_t enum
 */
typedef enum
{
	PIN0=0,
	PIN1,
	PIN2,
	PIN3,
	PIN4,
	PIN5,
	PIN6,
	PIN7,
	PIN8,
	PIN9,
	PIN10,
	PIN11,
	PIN12,
	PIN13,
	PIN14,
	PIN15
}PinNum_t;

typedef enum
{
	Input=0,
	Output_10Mhz,
	Output_2Mhz,
	Output_50Mhz

}Mode_t;

typedef enum
{
	Analog=0,
	Floating,
	PUPD,
	Reserved
}Input_Type_t;

typedef enum
{
	GPO_PPL,	/*General purpose output push/pull*/
	GPO_OD,		/*General purpose output open drain*/
	AFO_PPL,	/*Alternative function output push pull*/
	AFO_OD		/*Alternative function output open drain*/
}Output_Type_t;

typedef enum
{
	PullDown=0,
	PullUp=1
}PUPD_Type_t;

/******
 * @PinVal_t enum
 */
typedef enum
{
	Low=0,
	High=1
}PinVal_t;

typedef struct
{
	Port_t PORT;
	PinNum_t PinNum;
	Mode_t MODE;
	Input_Type_t INPUT;
	Output_Type_t OUTPUT;
	PUPD_Type_t		PUPD;
}GPIOPinConfig_t;

uint8_t GPIO_u8PinInit			(const GPIOPinConfig_t* PinConfig);

uint8_t GPIO_u8SetPinValue		(Port_t Port,PinNum_t PinNum,PinVal_t PinVal);

uint8_t GPIO_u8TogglePinValue	(Port_t Port,PinNum_t PinNum);

uint8_t GPIO_u8ReadPinValue		(Port_t Port,PinNum_t PinNum,PinVal_t* PinVal);
/*______*/
#endif
