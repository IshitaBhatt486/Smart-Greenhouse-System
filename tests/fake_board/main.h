/* Just enough of ST's HAL for ProjectFiles/main.c to compile on a PC. fake_board.c gives it behaviour. */
#pragma once
#include <stdint.h>
typedef enum { HAL_OK, HAL_ERROR } HAL_StatusTypeDef;
typedef enum { GPIO_PIN_RESET, GPIO_PIN_SET } GPIO_PinState;
typedef struct { int id; } GPIO_TypeDef;
extern GPIO_TypeDef PORT_A, PORT_B, PORT_C, PORT_F;
#define GPIOA (&PORT_A)
#define GPIOB (&PORT_B)
#define GPIO_PIN_3 (1 << 3)
#define GPIO_PIN_4 (1 << 4)
#define GPIO_PIN_5 (1 << 5)
#define GPIO_PIN_6 (1 << 6)
#define GPIO_PIN_8 (1 << 8)
#define GPIO_PIN_9 (1 << 9)
#define GPIO_PIN_10 (1 << 10)
typedef struct { int Pin, Mode, Speed, Pull; } GPIO_InitTypeDef;
enum { GPIO_MODE_OUTPUT_PP = 1, GPIO_MODE_INPUT = 2, GPIO_SPEED_FREQ_HIGH, GPIO_SPEED_FREQ_LOW, GPIO_NOPULL, GPIO_PULLUP };

typedef struct { int ClockPrescaler, Resolution, ScanConvMode, ContinuousConvMode, DiscontinuousConvMode, ExternalTrigConvEdge,
	ExternalTrigConv, DataAlign, NbrOfConversion, DMAContinuousRequests, EOCSelection, LowPowerAutoWait, Overrun; } ADC_InitTypeDef;
typedef struct { int Instance; ADC_InitTypeDef Init; } ADC_HandleTypeDef;
typedef struct { int Mode; } ADC_MultiModeTypeDef;
typedef struct { int Channel, Rank, SingleDiff, SamplingTime, OffsetNumber, Offset; } ADC_ChannelConfTypeDef;
enum { ADC1 = 1, ADC2, ADC3, ADC_CLOCK_ASYNC_DIV1, ADC_RESOLUTION_12B, ADC_SCAN_DISABLE, DISABLE, ADC_EXTERNALTRIGCONVEDGE_NONE,
	ADC_SOFTWARE_START, ADC_DATAALIGN_RIGHT, ADC_EOC_SINGLE_CONV, ADC_OVR_DATA_OVERWRITTEN, ADC_MODE_INDEPENDENT, ADC_CHANNEL_1,
	ADC_CHANNEL_12, ADC_REGULAR_RANK_1, ADC_DIFFERENTIAL_ENDED, ADC_SINGLE_ENDED, ADC_SAMPLETIME_1CYCLE_5, ADC_OFFSET_NONE };

typedef struct { int Prescaler, CounterMode, Period, ClockDivision, AutoReloadPreload; } TIM_InitTypeDef;
typedef struct { int Instance; TIM_InitTypeDef Init; } TIM_HandleTypeDef;
typedef struct { int ClockSource; } TIM_ClockConfigTypeDef;
typedef struct { int MasterOutputTrigger, MasterSlaveMode; } TIM_MasterConfigTypeDef;
typedef struct { int OCMode, Pulse, OCPolarity, OCFastMode; } TIM_OC_InitTypeDef;
enum { TIM2 = 2, TIM_COUNTERMODE_UP, TIM_CLOCKDIVISION_DIV1, TIM_AUTORELOAD_PRELOAD_ENABLE, TIM_CLOCKSOURCE_INTERNAL, TIM_TRGO_RESET,
	TIM_MASTERSLAVEMODE_DISABLE, TIM_OCMODE_PWM1, TIM_OCPOLARITY_HIGH, TIM_OCFAST_DISABLE, TIM_CHANNEL_1 };

typedef struct { int BaudRate, WordLength, StopBits, Parity, Mode, HwFlowCtl, OverSampling, OneBitSampling; } UART_InitTypeDef;
typedef struct { int Instance; UART_InitTypeDef Init; struct { int AdvFeatureInit; } AdvancedInit; } UART_HandleTypeDef;
enum { USART2 = 2, UART_WORDLENGTH_8B, UART_STOPBITS_1, UART_PARITY_NONE, UART_MODE_TX_RX, UART_HWCONTROL_NONE, UART_OVERSAMPLING_16,
	UART_ONE_BIT_SAMPLE_DISABLE, UART_ADVFEATURE_NO_INIT };

typedef struct { int OscillatorType, HSEState, HSIState; struct { int PLLState, PLLSource, PLLMUL, PREDIV; } PLL; } RCC_OscInitTypeDef;
typedef struct { int ClockType, SYSCLKSource, AHBCLKDivider, APB1CLKDivider, APB2CLKDivider; } RCC_ClkInitTypeDef;
typedef struct { int PeriphClockSelection, Usart2ClockSelection, Adc12ClockSelection, Adc34ClockSelection, Tim2ClockSelection; } RCC_PeriphCLKInitTypeDef;
enum { RCC_OSCILLATORTYPE_HSE, RCC_HSE_ON, RCC_HSI_ON, RCC_PLL_ON, RCC_PLLSOURCE_HSE, RCC_PLL_MUL9, RCC_PREDIV_DIV1, RCC_CLOCKTYPE_HCLK,
	RCC_CLOCKTYPE_SYSCLK, RCC_CLOCKTYPE_PCLK1, RCC_CLOCKTYPE_PCLK2, RCC_SYSCLKSOURCE_PLLCLK, RCC_SYSCLK_DIV1, RCC_HCLK_DIV2, RCC_HCLK_DIV1,
	FLASH_LATENCY_2, RCC_PERIPHCLK_USART2, RCC_PERIPHCLK_ADC12, RCC_PERIPHCLK_ADC34, RCC_PERIPHCLK_TIM2, RCC_USART2CLKSOURCE_PCLK1,
	RCC_ADC12PLLCLK_DIV1, RCC_ADC34PLLCLK_DIV1, RCC_TIM2CLK_HCLK };
#define HAL_RCC_OscConfig(x) ((void)(x), HAL_OK)
#define HAL_RCC_ClockConfig(x, y) ((void)(x), HAL_OK)
#define HAL_RCCEx_PeriphCLKConfig(x) ((void)(x), HAL_OK)
#define HAL_ADC_Init(x) ((void)(x), HAL_OK)
#define HAL_ADCEx_MultiModeConfigChannel(x, y) ((void)(y), HAL_OK)
#define HAL_ADC_ConfigChannel(x, y) ((void)(y), HAL_OK)
#define HAL_TIM_Base_Init(x) HAL_OK
#define HAL_TIM_ConfigClockSource(x, y) ((void)(y), HAL_OK)
#define HAL_TIM_PWM_Init(x) HAL_OK
#define HAL_TIMEx_MasterConfigSynchronization(x, y) ((void)(y), HAL_OK)
#define HAL_TIM_PWM_ConfigChannel(x, y, z) ((void)(y), HAL_OK)
#define HAL_TIM_MspPostInit(x) ((void)0)
#define HAL_UART_Init(x) HAL_OK
#define HAL_TIM_Base_Start(x) ((void)0)
#define __HAL_RCC_GPIOA_CLK_ENABLE() ((void)0)
#define __HAL_RCC_GPIOB_CLK_ENABLE() ((void)0)
#define __HAL_RCC_GPIOC_CLK_ENABLE() ((void)0)
#define __HAL_RCC_GPIOF_CLK_ENABLE() ((void)0)
#define __disable_irq() ((void)0)

void HAL_Init(void);
void HAL_Delay(uint32_t ms);
void HAL_GPIO_Init(GPIO_TypeDef *, GPIO_InitTypeDef *);
void HAL_GPIO_WritePin(GPIO_TypeDef *, uint16_t, GPIO_PinState);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *, uint16_t);
void HAL_ADC_Start(ADC_HandleTypeDef *);
uint32_t HAL_ADC_GetValue(ADC_HandleTypeDef *);
void HAL_UART_Transmit(UART_HandleTypeDef *, uint8_t *, uint16_t, uint32_t);
void timer_reset(void);
uint32_t timer_us(void);
#define __HAL_TIM_SET_COUNTER(h, v) timer_reset()
#define __HAL_TIM_GET_COUNTER(h) timer_us()
void Error_Handler(void);
