#ifndef STM32F103C8T6xx_REG_FILE
#define STM32F103C8T6xx_REG_FILE
/*________________________________*/

/**************************	MEMORY_BASE_ADDRESSES	*****************************/

#define FLASH_BASE_ADDRESS 					0X08000000UL
#define SRAM_BASE_ADDRESS 					0x20000000UL

/**************	AHB Peripheral Base Addresses	********************************/

#define RCC_BASE_ADDRESS					0x40021000U

/**************	APB1 Peripheral Base Addresses	********************************/



/**************	APB2 Peripheral Base Addresses	********************************/

#define GPIOA_BASE_ADDRESS					0x40010800U
#define GPIOB_BASE_ADDRESS					0x40010C00U
#define GPIOC_BASE_ADDRESS					0x40011000U
#define GPIOD_BASE_ADDRESS					0x40011400U
#define GPIOE_BASE_ADDRESS					0x40011800U
#define GPIOF_BASE_ADDRESS					0x40011C00U
#define GPIOG_BASE_ADDRESS					0x40012000U

/*************************	RCC_REGISTER_DEFINTION_STRUCT	********************/
typedef struct
{
	volatile uint32_t CR			; /*RCC CLOCK AND CONTROL REGISTER*/
	volatile uint32_t CFGR			; /*RCC CLOCK CONFIGURATION REGISTER*/
	volatile uint32_t CIR			; /*RCC CLOCK INTERRUPT REGISTER */
	volatile uint32_t APB2RSTR		; /*RCC APB2 Peripheral RESET REGISTER*/
	volatile uint32_t APB1RSTR		; /*RCC	APB1 Peripheral RESET REGISTER */
	volatile uint32_t AHBENR		; /*RCC AHB Peripheral CLOCK ENABLE REGISTER*/
	volatile uint32_t APB2ENR		; /*RCC APB2 Peripheral CLOCK ENABLE REGISTER*/
	volatile uint32_t APB1ENR		; /*RCC APB1 Peripheral CLOCK ENABLE REGISTER*/
	volatile uint32_t RCC_BDCR		; /*RCC BACKUP DOMAIN CONTROL REGISTER*/
	volatile uint32_t CSR			; /*RCC CONTROL STATUS REGISTER*/
}RCC_RegDef_t;

/*************************	RCC_REGISTER_DEFINTION 	********************/

#define RCC									((RCC_RegDef_t*)RCC_BASE_ADDRESS)/*POINTER TO STRUCTURE OF RCC_RegDef_t START WITH RCC_BASE_ADDRESS */

/*************************	GPIO_REGISTER_DEFINTION_STRUCT	********************/
typedef struct
{
	volatile uint32_t CRL			; /*GPIO PORT CONFIGURATION LOW REGISTER*/
	volatile uint32_t CRH			; /*GPIO PORT CONFIGURATION HIGH REGISTER*/
	volatile uint32_t IDR			; /*GPIO INPUT DATA REGISTER*/
	volatile uint32_t ODR			; /*GPIO OUTPUT DATA REGISTER*/
	volatile uint32_t BSRR			; /*GPIO BIT SET/RESET REGISTER */
	volatile uint32_t BRR			; /*GPIO BIT RESET REGISTER*/
	volatile uint32_t LCKR			; /*GPIO PORT CONFIGURATION LOCK REGISTER*/
}GPIO_RegDef_t;

/*************************	GPIO_REGISTERS_DEFINTION 	********************/
#define GPIOA 								((GPIO_RegDef_t*)GPIOA_BASE_ADDRESS)
#define GPIOB								((GPIO_RegDef_t*)GPIOB_BASE_ADDRESS)
#define GPIOC								((GPIO_RegDef_t*)GPIOC_BASE_ADDRESS)
#define GPIOD								((GPIO_RegDef_t*)GPIOD_BASE_ADDRESS)
#define GPIOE								((GPIO_RegDef_t*)GPIOE_BASE_ADDRESS)
#define GPIOF								((GPIO_RegDef_t*)GPIOF_BASE_ADDRESS)
#define GPIOG								((GPIO_RegDef_t*)GPIOG_BASE_ADDRESS)
/*_________*/
#endif
