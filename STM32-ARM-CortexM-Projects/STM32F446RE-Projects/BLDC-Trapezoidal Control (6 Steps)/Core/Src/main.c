/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @author 		: ShehabMohamed
  * @brief          : Main program body
  * @version 		: 0.2
  * @date			: 2025-18-03
  * @detail			: BLDC Drive Program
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
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
	/**
	 * @typedef EXTI_CallBack_t
	 * @brief Configure any variable to be pointer to function .
	 */
	typedef void(*EXTI_CallBack_t)(void);//Global Pointer to function Data Type
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
	/**
		 * @def TIM_DELAY
		 * @brief Control the wait state between steps
		 * @note change in this control the motor speed and torque
		 */
#define TIM_DELAY	5
	/**
	 * @def HighState
	 * @brief The output of 2 MOSFET To Generate High gate drivers pins
	 * @note HIN is the first bit and the LIN Bar is the other
	 */
#define HighState 	0b01
	/**
	 * @def LowState
	 * @brief The output of 2 MOSFET To Generate Low gate drivers pins
	 * @note HIN is the first bit and the LIN Bar is the other
	 */
#define LowState  	0b00
	/**
	 * @def FloatState
	 * @brief The output of 2 MOSFET To Generate Float gate drivers pins
	 * @note HIN is the first bit and the LIN Bar is the other
	 */
#define FloatState	0b10
	/**
	 * @def MAX_PWM
	 * @brief define the maximum duty cycle value that adc reach to avoid the fault in pwm
	 * @note Do not exceed this value to avoid faults
	 */
#define MAX_PWM		949
	/**
		 * @def MIN_PWM
		 * @brief define the Minimum duty cycle value that adc reach to avoid the fault in pwm
		 * @note Do not decrease this value to avoid faults
		 */
#define MIN_PWM		10

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

/* USER CODE BEGIN PV */
	/**
	 * @var     :PrevMotorStep
	 * @brief   :Global variable storing Previous step of the motor .
	 * @warning :Do not modify this value directly.
	 * @Type    :uint8_t
	 */
	uint8_t PrevMotorStep;
	/**
	 * @var     :Counter
	 * @brief   :Global variable storing the Counter Value that change the current step of the motor .
	 * @warning :Do not modify this value directly.
	 * @Type    :uint8_t
	 */
	uint8_t Counter;
		/**
		 * @var     :MotorStep
		 * @brief   :Global variable storing Motor step .
		 * @warning :Do not modify this value directly.
		 * @Type    :uint8_t
		 */
	uint8_t MotorStep;
			/**
			 * @var     :MotorStep
			 * @brief   :Global variable storing DutyCycle of motor to operate .
			 * @warning :Do not modify this value directly.
			 * @Type    :uint16_t
			 */
	uint16_t DutyCycle;
			/**
			 * @var     :HallState1
			 * @var 	:HallState2
			 * @var		:HallState3
			 * @brief   :Global variables storing reads of hall sensors .
			 * @warning :Do not modify this value directly.
			 * @Type    :uint8_t
			 */
	uint8_t HallState1=0,HallState2=0,HallState3=0;
			/**
			 * @var     :USER_CallBack
			 * @brief   :Global variable storing address of the call back funtion .
			 * @warning :Do not modify this value directly.
			 * @Type    :pointer to function
			 */
	EXTI_CallBack_t USER_CallBack=NULL;//GlobalPointerToFunction
				/**
				 * @var     :Steps[6]
				 * @brief   :Global variable storing fixed 6 steps of bldc motor to operate the gate drivers.
				 * @warning :Do not modify this value directly.
				 * @Type    :array of integers
				 *
				 */
	uint32_t Steps[6]=
	{
			//-----C------------B-------------A
			(LowState<<4)|(FloatState<<2)|(HighState),//FirstStep

			(LowState<<4)|(HighState<<2)|(FloatState),//SecondStep

			(FloatState<<4)|(HighState<<2)|(LowState),//ThirdStep

			(HighState<<4)|(FloatState<<2)|(LowState),//FourthStep

			(HighState<<4)|(LowState<<2)|(FloatState),//FifthStep

			(FloatState<<4)|(LowState<<2)|(HighState),//SixthStep
	};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM1_Init(void);
/* USER CODE BEGIN PFP */
void RegisterCallBack(EXTI_CallBack_t Function);
void State1(void);
void State2(void);
void State3(void);
void WaitState(void);
void NextStep(void);
void HallState(void);
void Delay_us(uint16_t DELAY);
void Delay_ms(uint16_t DELAY);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */


  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM2_Init();
  MX_ADC1_Init();
  MX_TIM3_Init();
  MX_TIM1_Init();
  HAL_TIM_Base_Start(&htim1);
  /* USER CODE BEGIN 2 */
  // Enable EXTI0 interrupt in NVIC
    HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
    HAL_NVIC_SetPriority(EXTI1_IRQn, 0, 0);
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
    HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);


    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
    HAL_NVIC_EnableIRQ(EXTI1_IRQn);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);

 /************************/


    //Read The Current Position of the motor to generate the right sequence
 /***********************/
    // Start Timer 2,3and1
    HAL_TIM_Base_Start(&htim2);
    HAL_TIM_Base_Start(&htim3);

    HAL_TIM_PWM_Init(&htim2);
    HAL_TIM_PWM_Init(&htim3);
    /*******************************************************************///A-Driving
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);//TIMER2 1->2//PA15
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);//TIMER2 1->2//PB9
    /*******************************************************************///B-Driving
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);//TIMER2 1->4//PC6
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);//TIMER2 1->4//PC7
    /*******************************************************************///C-Driving
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);//TIMER2 1->4//PC8
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);//TIMER2 1->4//PC9
    /*******************************************************************///Write code to figure which channel to drive
    /*
     * i need to put each channel on single one of the 6 MOSFETS and write drive sequence code
     *
     */
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  HAL_ADC_Start(&hadc1);
	  HAL_ADC_PollForConversion(&hadc1, 30);
	  DutyCycle=((HAL_ADC_GetValue(&hadc1)*1000)+2047)/4095;
	  if(DutyCycle>=MAX_PWM)
	  {
		  DutyCycle=MAX_PWM;
	  }
	  if(DutyCycle<=MIN_PWM)
	  {
		  DutyCycle=0;

	  }

	  HallState();

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV8;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_8;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_15CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 80-1;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 1-1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 1000;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 1-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 1000;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : PA0 PA1 PA7 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/*	@Fun   			:RegisterCallBack
 * 	@brief 			:the function take address of call back function to assign it in global pointer to function
 * 	@parameter[in] 	:Function carry the address of the called back function
 * 	@return			:void
 *
 */
void 		RegisterCallBack(EXTI_CallBack_t Function)
{
	USER_CallBack=Function;
}
/*	@Fun   			:State1
 * 	@brief 			:the function reads the hall sensor 1 output
 * 	@parameter[in] 	:void
 * 	@return			:void
 *
 */
void State1(void)//A
{
	HallState1=HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
}
/*	@Fun   			:State2
 * 	@brief 			:the function reads the hall sensor 2 output
 * 	@parameter[in] 	:void
 * 	@return			:void
 *
 */
void State2(void)//B
{
	HallState2=HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1);
}
/*	@Fun   			:State3
 * 	@brief 			:the function reads the hall sensor 3 output
 * 	@parameter[in] 	:void
 * 	@return			:void
 *
 */
void State3(void)//C
{
	HallState3=HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7);

}

/*	@Fun   			:HallState
 * 	@brief 			:the function select the motor step according to the hall sensor reads
 * 	@parameter[in] 	:void
 * 	@return			:void
 *
 */
void HallState(void)//Need To be run after few us
{
	PrevMotorStep=MotorStep;
	if((HallState1==1)&&(HallState2==1)&&(HallState3==0))
	{
		MotorStep=0;
	}
	if((HallState1==0)&&(HallState2==1)&&(HallState3==0))
	{
		MotorStep=1;
	}
	if((HallState1==0)&&(HallState2==1)&&(HallState3==1))
	{
		MotorStep=2;
	}
	if((HallState1==0)&&(HallState2==0)&&(HallState3==1))
	{
		MotorStep=3;
	}
	if((HallState1==1)&&(HallState2==0)&&(HallState3==1))
	{
		MotorStep=4;
	}
	if((HallState1==1)&&(HallState2==0)&&(HallState3==0))
	{
		MotorStep=5;
	}
	NextStep();


}
/*	@Fun   			:NextStep
 * 	@brief 			:the function give the signals to drive the gate drivers according to the motor step that comes from hall sensors
 * 	@parameter[in] 	:void
 * 	@return			:void
 *
 */
void NextStep(void)
{
	WaitState();
	switch (MotorStep)
	{
	case 0:

		/*******************************************************************///A-Driving
		TIM2->CCR1=0;//TIMER2 1->2//PA15
		TIM2->CCR2=0;//TIMER2 1->2//PB9
		/*******************************************************************///B-Driving
		TIM3->CCR1=DutyCycle;//TIMER2 1->4//PC6
		TIM3->CCR2=0;//TIMER2 1->4//PC7
		/*******************************************************************///C-Driving
		TIM3->CCR3=0;//TIMER2 1->4//PC8
		TIM3->CCR4=DutyCycle;//TIMER2 1->4//PC9
		/*******************************************************************/
	break;

	case 1:

		/*******************************************************************///A-Driving
		TIM2->CCR1=0;//TIMER2 1->2//PA15
		TIM2->CCR2=DutyCycle;//TIMER2 1->2//PB9
		/*******************************************************************///B-Driving
		TIM3->CCR1=DutyCycle;//TIMER2 1->4//PC6
		TIM3->CCR2=0;//TIMER2 1->4//PC7
		/*******************************************************************///C-Driving
		TIM3->CCR3=0;//TIMER2 1->4//PC8
		TIM3->CCR4=0;//TIMER2 1->4//PC9
		/*******************************************************************/

	break;

	case 2:

		/*******************************************************************///A-Driving
		TIM2->CCR1=0;//TIMER2 1->2//PA15
		TIM2->CCR2=DutyCycle;//TIMER2 1->2//PB9
		/*******************************************************************///B-Driving
		TIM3->CCR1=0;//TIMER2 1->4//PC6
		TIM3->CCR2=0;//TIMER2 1->4//PC7
		/*******************************************************************///C-Driving
		TIM3->CCR3=DutyCycle;//TIMER2 1->4//PC8
		TIM3->CCR4=0;//TIMER2 1->4//PC9
		/*******************************************************************/
	break;

	case 3:
		/*******************************************************************///A-Driving
		TIM2->CCR1=0;//TIMER2 1->2//PA15
		TIM2->CCR2=0;//TIMER2 1->2//PB9
		/*******************************************************************///B-Driving
		TIM3->CCR1=0;//TIMER2 1->4//PC6
		TIM3->CCR2=DutyCycle;//TIMER2 1->4//PC7
		/*******************************************************************///C-Driving
		TIM3->CCR3=DutyCycle;//TIMER2 1->4//PC8
		TIM3->CCR4=0;//TIMER2 1->4//PC9
		/*******************************************************************/

	break;

	case 4:
		/*******************************************************************///A-Driving
		TIM2->CCR1=DutyCycle;//TIMER2 1->2//PA15
		TIM2->CCR2=0;//TIMER2 1->2//PB9
		/*******************************************************************///B-Driving
		TIM3->CCR1=0;//TIMER2 1->4//PC6
		TIM3->CCR2=DutyCycle;//TIMER2 1->4//PC7
		/*******************************************************************///C-Driving
		TIM3->CCR3=0;//TIMER2 1->4//PC8
		TIM3->CCR4=0;//TIMER2 1->4//PC9
		/*******************************************************************/
	break;

	case 5:
		/*******************************************************************///A-Driving
		TIM2->CCR1=DutyCycle;//TIMER2 1->2//PA15
		TIM2->CCR2=0;//TIMER2 1->2//PB9
		/*******************************************************************///B-Driving
		TIM3->CCR1=0;//TIMER2 1->4//PC6
		TIM3->CCR2=0;//TIMER2 1->4//PC7
		/*******************************************************************///C-Driving
		TIM3->CCR3=0;//TIMER2 1->4//PC8
		TIM3->CCR4=DutyCycle;//TIMER2 1->4//PC9
		/*******************************************************************/
	break;
	}


}
/*	@Fun   			:WaitState
 * 	@brief 			:the function force the pwm to halt for a specific off time this control the power of motor and speed
 * 	@parameter[in] 	:void
 * 	@return			:void
 *
 */
void WaitState(void)
{

	if(PrevMotorStep!=MotorStep)
		{

					/*******************************************************************///A-Driving
					TIM2->CCR1=0;//TIMER2 1->2//PA15
					TIM2->CCR2=0;//TIMER2 1->2//PB9
					/*******************************************************************///B-Driving
					TIM3->CCR1=0;//TIMER2 1->4//PC6
					TIM3->CCR2=0;//TIMER2 1->4//PC7
					/*******************************************************************///C-Driving
					TIM3->CCR3=0;//TIMER2 1->4//PC8
					TIM3->CCR4=0;//TIMER2 1->4//PC9
					/*******************************************************************/
					Delay_us(TIM_DELAY);
		}
		else
		{

		}
}

/*	@Fun   			:EXTI0_IRQHandler
 * 	@brief 			:when external interrupt 0 this mean the hall sensor 1 generate an rising/falling edge triggered the interrupt force the processor to read the pin state
 * 	@parameter[in] 	:void
 * 	@return			:void
 *	@handle			:EXTI0
 */

void EXTI0_IRQHandler(void)
{
	RegisterCallBack(State1);
  /* USER CODE BEGIN EXTI0_IRQn 0 */
	//RegisterCallBack(State1);
	  if (__HAL_GPIO_EXTI_GET_FLAG(GPIO_PIN_0))
	  { // Check EXTI flag
			__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_0);   // Clear flag

			if (USER_CallBack != NULL)
			{
				USER_CallBack(); // Execute the user-defined callback
			}

	  }
  /* USER CODE END EXTI0_IRQn 0 */
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
  /* USER CODE BEGIN EXTI0_IRQn 1 */

  /* USER CODE END EXTI0_IRQn 1 */
}
/*	@Fun   			:EXTI1_IRQHandler
 * 	@brief 			:when external interrupt 1 this mean the hall sensor 1 generate an rising/falling edge triggered the interrupt force the processor to read the pin state
 * 	@parameter[in] 	:void
 * 	@return			:void
 *	@handle			:EXTI1
 */
void EXTI1_IRQHandler(void)
{
	RegisterCallBack(State2);
  /* USER CODE BEGIN EXTI1_IRQn 0 */
	if (__HAL_GPIO_EXTI_GET_FLAG(GPIO_PIN_1))
		  { // Check EXTI flag
				__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_0);   // Clear flag

				if (USER_CallBack != NULL)
				{
					USER_CallBack(); // Execute the user-defined callback
				}

		  }
  /* USER CODE END EXTI1_IRQn 0 */
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_1);
  /* USER CODE BEGIN EXTI1_IRQn 1 */

  /* USER CODE END EXTI1_IRQn 1 */
}

/*	@Fun   			:EXTI9_5_IRQHandler
 * 	@brief 			:when external interrupt 7 this mean the hall sensor 3 generate an rising/falling edge triggered the interrupt force the processor to read the pin state
 * 	@parameter[in] 	:void
 * 	@return			:void
 *	@handle			:EXTI7
 */
void EXTI9_5_IRQHandler(void)
{
	RegisterCallBack(State3);
  /* USER CODE BEGIN EXTI9_5_IRQn 0 */
	if (__HAL_GPIO_EXTI_GET_FLAG(GPIO_PIN_7))
		  { // Check EXTI flag
				__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_7);   // Clear flag

				if (USER_CallBack != NULL)
				{
					USER_CallBack(); // Execute the user-defined callback
				}

		  }
  /* USER CODE END EXTI9_5_IRQn 0 */
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_7);
  /* USER CODE BEGIN EXTI9_5_IRQn 1 */

  /* USER CODE END EXTI9_5_IRQn 1 */

}
/*	@Fun   			:Delay_us
 * 	@brief 			:the function do a delay with micro seconds
 * 	@parameter[in] 	:DELAY
 * 	@type 			:uint16_t
 * 	@return			:void
 *
 */
void 		Delay_us		(uint16_t DELAY)
{
	__HAL_TIM_SET_COUNTER(&htim1, 0);
	 while (__HAL_TIM_GET_COUNTER(&htim1) < DELAY);
}
/*	@Fun   			:Delay_ms
 * 	@brief 			:the function do a delay with milli seconds
 * 	@parameter[in] 	:DELAY
 * 	@type 			:uint16_t
 * 	@return			:void
 *
 */
void 		Delay_ms		(uint16_t DELAY)
{

	for (uint16_t Counter=1;Counter<=DELAY;Counter++)
	{
		Delay_us(1000);
	}

}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
