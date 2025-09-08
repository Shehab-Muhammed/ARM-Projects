#include <stdint.h>
#include "STM32F103xx_REG_FILE.h"
#include "ErrorStatus.h"
#include "F103_RCC_Interface.h"
#include "F103_RCC_Private.h"
/*______________________________*/

void RCC_voidAPB2EnablePeripheralClock(APB2_Peripherals_t Peripheral)
{
	(RCC->APB2ENR) |= (1<<Peripheral);
}
