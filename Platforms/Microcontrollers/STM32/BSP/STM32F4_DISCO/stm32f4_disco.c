/**
  ******************************************************************************
  * @file    stm32f4_disco.c
  * @brief   STM32F4-Discovery clock, pinmux and peripheral handles for GEN.
  *
  * Clock tree: HSE 8 MHz -> PLL, SYSCLK 168 MHz, matching the CubeF4 Discovery RCC example.
  * Trace UART: USART2 PA2 TX / PA3 RX, AF7. These are the CubeF4 Discovery UART example pins.
  * SPI1 Discovery MEMS: PA5 SCK, PA6 MISO, PA7 MOSI, AF5.
  * I2C1 Discovery example: PB6 SCL, PB9 SDA, AF4.
  * I2C3 is not wired on this board port.
  ******************************************************************************
  */

#include "stm32f4_disco.h"
#include <string.h>

UART_HandleTypeDef huart1;
SPI_HandleTypeDef  hspi1;
I2C_HandleTypeDef  hi2c1;

static UART_HandleTypeDef* uart1_irq_handle = NULL;
static uint8_t spi1_ready = 0;
static uint8_t i2c1_ready = 0;

static void GEN_STM32_GPIOClocks_Enable(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
}

static void GEN_STM32_UART1_Init(void)
{
  memset(&huart1, 0, sizeof(huart1));

  huart1.Instance          = USART2;
  huart1.Init.BaudRate     = 115200;
  huart1.Init.WordLength   = UART_WORDLENGTH_8B;
  huart1.Init.StopBits     = UART_STOPBITS_1;
  huart1.Init.Parity       = UART_PARITY_NONE;
  huart1.Init.Mode         = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;

  if(HAL_UART_Init(&huart1) != HAL_OK)
    {
      Error_Handler();
    }

  uart1_irq_handle = &huart1;
}

void GEN_STM32_BoardInit(void)
{
  HAL_Init();
  SystemClock_Config();
  GEN_STM32_GPIOClocks_Enable();
  GEN_STM32_UART1_Init();
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                              | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

UART_HandleTypeDef* GEN_STM32_GetUART1Handle(void)
{
  return &huart1;
}

UART_HandleTypeDef* GEN_STM32_GetUART1IRQHandle(void)
{
  if(uart1_irq_handle != NULL)
    {
      return uart1_irq_handle;
    }

  return &huart1;
}

void GEN_STM32_SetUART1IRQHandle(UART_HandleTypeDef* huart)
{
  uart1_irq_handle = (huart != NULL) ? huart : &huart1;
}

SPI_HandleTypeDef* GEN_STM32_GetSPI1Handle(void)
{
  if(!spi1_ready)
    {
      memset(&hspi1, 0, sizeof(hspi1));

      hspi1.Instance               = SPI1;
      hspi1.Init.Mode              = SPI_MODE_MASTER;
      hspi1.Init.Direction         = SPI_DIRECTION_2LINES;
      hspi1.Init.DataSize          = SPI_DATASIZE_8BIT;
      hspi1.Init.CLKPolarity       = SPI_POLARITY_LOW;
      hspi1.Init.CLKPhase          = SPI_PHASE_1EDGE;
      hspi1.Init.NSS               = SPI_NSS_SOFT;
      hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
      hspi1.Init.FirstBit          = SPI_FIRSTBIT_MSB;
      hspi1.Init.TIMode            = SPI_TIMODE_DISABLE;
      hspi1.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE;
      hspi1.Init.CRCPolynomial     = 7;

      if(HAL_SPI_Init(&hspi1) != HAL_OK)
        {
          return NULL;
        }

      spi1_ready = 1;
    }

  return &hspi1;
}

I2C_HandleTypeDef* GEN_STM32_GetI2C1Handle(void)
{
  if(!i2c1_ready)
    {
      memset(&hi2c1, 0, sizeof(hi2c1));

      hi2c1.Instance             = I2C1;
      hi2c1.Init.ClockSpeed      = 100000;
      hi2c1.Init.DutyCycle       = I2C_DUTYCYCLE_2;
      hi2c1.Init.OwnAddress1     = 0;
      hi2c1.Init.AddressingMode  = I2C_ADDRESSINGMODE_7BIT;
      hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
      hi2c1.Init.OwnAddress2     = 0;
      hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
      hi2c1.Init.NoStretchMode   = I2C_NOSTRETCH_DISABLE;

      if(HAL_I2C_Init(&hi2c1) != HAL_OK)
        {
          return NULL;
        }

      i2c1_ready = 1;
    }

  return &hi2c1;
}

I2C_HandleTypeDef* GEN_STM32_GetI2C3Handle(void)
{
  return NULL;
}

void HAL_UART_MspInit(UART_HandleTypeDef* huart)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  if(huart->Instance == USART2)
    {
      __HAL_RCC_USART2_CLK_ENABLE();
      __HAL_RCC_GPIOA_CLK_ENABLE();

      GPIO_InitStruct.Pin       = GPIO_PIN_2 | GPIO_PIN_3;
      GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
      GPIO_InitStruct.Pull      = GPIO_PULLUP;
      GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
      GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
      HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

      HAL_NVIC_SetPriority(USART2_IRQn, 0, 0);
      HAL_NVIC_EnableIRQ(USART2_IRQn);
    }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* huart)
{
  if(huart->Instance == USART2)
    {
      __HAL_RCC_USART2_CLK_DISABLE();
      HAL_GPIO_DeInit(GPIOA, GPIO_PIN_2 | GPIO_PIN_3);
      HAL_NVIC_DisableIRQ(USART2_IRQn);
    }
}

void HAL_SPI_MspInit(SPI_HandleTypeDef* hspi)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  if(hspi->Instance == SPI1)
    {
      __HAL_RCC_SPI1_CLK_ENABLE();
      __HAL_RCC_GPIOA_CLK_ENABLE();

      GPIO_InitStruct.Pin       = GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
      GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
      GPIO_InitStruct.Pull      = GPIO_NOPULL;
      GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
      GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
      HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

      HAL_NVIC_SetPriority(SPI1_IRQn, 1, 0);
      HAL_NVIC_EnableIRQ(SPI1_IRQn);
    }
}

void HAL_SPI_MspDeInit(SPI_HandleTypeDef* hspi)
{
  if(hspi->Instance == SPI1)
    {
      __HAL_RCC_SPI1_CLK_DISABLE();
      HAL_GPIO_DeInit(GPIOA, GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7);
      HAL_NVIC_DisableIRQ(SPI1_IRQn);
    }
}

void HAL_I2C_MspInit(I2C_HandleTypeDef* hi2c)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  if(hi2c->Instance == I2C1)
    {
      __HAL_RCC_GPIOB_CLK_ENABLE();

      GPIO_InitStruct.Pin       = GPIO_PIN_6 | GPIO_PIN_9;
      GPIO_InitStruct.Mode      = GPIO_MODE_AF_OD;
      GPIO_InitStruct.Pull      = GPIO_PULLUP;
      GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
      GPIO_InitStruct.Alternate = GPIO_AF4_I2C1;
      HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

      __HAL_RCC_I2C1_CLK_ENABLE();

      HAL_NVIC_SetPriority(I2C1_EV_IRQn, 1, 0);
      HAL_NVIC_EnableIRQ(I2C1_EV_IRQn);
      HAL_NVIC_SetPriority(I2C1_ER_IRQn, 1, 0);
      HAL_NVIC_EnableIRQ(I2C1_ER_IRQn);
    }
}

void HAL_I2C_MspDeInit(I2C_HandleTypeDef* hi2c)
{
  if(hi2c->Instance == I2C1)
    {
      __HAL_RCC_I2C1_CLK_DISABLE();
      HAL_GPIO_DeInit(GPIOB, GPIO_PIN_6 | GPIO_PIN_9);
      HAL_NVIC_DisableIRQ(I2C1_EV_IRQn);
      HAL_NVIC_DisableIRQ(I2C1_ER_IRQn);
    }
}
