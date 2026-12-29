/**
  ******************************************************************************
  * @file    stm32f072b_disco.c
  * @brief   STM32F072B-DISCO clock, pinmux and peripheral handles for GEN.
  *
  * Clock tree: HSI48 -> PLL, SYSCLK 48 MHz, matching the CubeF0 Discovery template.
  * Trace UART: USART3 PC10 TX / PC11 RX, AF1. These pins are free on connector P2.
  * USART1 PA9 TX / PA10 RX, AF1 remains available for DIO UART port 1.
  * SPI1 Discovery: PB3 SCK, PB4 MISO, PB5 MOSI, AF0.
  * I2C1 headers: PB8 SCL, PB9 SDA, AF1.
  * I2C3 is not present on STM32F072.
  ******************************************************************************
  */

#include "stm32f072b_disco.h"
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
  __HAL_RCC_GPIOF_CLK_ENABLE();
}

static void GEN_STM32_UART1_Init(void)
{
  memset(&huart1, 0, sizeof(huart1));

  huart1.Instance                    = USART3;
  huart1.Init.BaudRate               = 115200;
  huart1.Init.WordLength             = UART_WORDLENGTH_8B;
  huart1.Init.StopBits               = UART_STOPBITS_1;
  huart1.Init.Parity                 = UART_PARITY_NONE;
  huart1.Init.Mode                   = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl              = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling           = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling         = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;

  if(HAL_UART_Init(&huart1) != HAL_OK)
    {
      Error_Handler();
    }

  uart1_irq_handle = &huart1;

  {
    static const char banner[] = "GEN STM32F072 USART3 PC10/PC11 115200\r\n";
    HAL_UART_Transmit(&huart1, (uint8_t*)banner, (uint16_t)(sizeof(banner) - 1U), 1000);
  }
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

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI48;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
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
      hspi1.Init.CRCLength         = SPI_CRC_LENGTH_DATASIZE;
      hspi1.Init.NSSPMode          = SPI_NSS_PULSE_DISABLE;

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

      hi2c1.Instance              = I2C1;
      hi2c1.Init.Timing           = 0x2000090E;
      hi2c1.Init.OwnAddress1      = 0;
      hi2c1.Init.AddressingMode   = I2C_ADDRESSINGMODE_7BIT;
      hi2c1.Init.DualAddressMode  = I2C_DUALADDRESS_DISABLE;
      hi2c1.Init.OwnAddress2      = 0;
      hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
      hi2c1.Init.GeneralCallMode  = I2C_GENERALCALL_DISABLE;
      hi2c1.Init.NoStretchMode    = I2C_NOSTRETCH_DISABLE;

      if(HAL_I2C_Init(&hi2c1) != HAL_OK)
        {
          return NULL;
        }

      if(HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
        {
          return NULL;
        }

      if(HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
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

  if(huart->Instance == USART1)
    {
      __HAL_RCC_USART1_CLK_ENABLE();
      __HAL_RCC_GPIOA_CLK_ENABLE();

      GPIO_InitStruct.Pin       = GPIO_PIN_9 | GPIO_PIN_10;
      GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
      GPIO_InitStruct.Pull      = GPIO_PULLUP;
      GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
      GPIO_InitStruct.Alternate = GPIO_AF1_USART1;
      HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

      HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
      HAL_NVIC_EnableIRQ(USART1_IRQn);
    }

  if(huart->Instance == USART3)
    {
      __HAL_RCC_USART3_CLK_ENABLE();
      __HAL_RCC_GPIOC_CLK_ENABLE();

      GPIO_InitStruct.Pin       = GPIO_PIN_10 | GPIO_PIN_11;
      GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
      GPIO_InitStruct.Pull      = GPIO_PULLUP;
      GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
      GPIO_InitStruct.Alternate = GPIO_AF1_USART3;
      HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

      HAL_NVIC_SetPriority(USART3_4_IRQn, 0, 0);
      HAL_NVIC_EnableIRQ(USART3_4_IRQn);
    }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* huart)
{
  if(huart->Instance == USART1)
    {
      __HAL_RCC_USART1_CLK_DISABLE();
      HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9 | GPIO_PIN_10);
      HAL_NVIC_DisableIRQ(USART1_IRQn);
    }

  if(huart->Instance == USART3)
    {
      __HAL_RCC_USART3_CLK_DISABLE();
      HAL_GPIO_DeInit(GPIOC, GPIO_PIN_10 | GPIO_PIN_11);
      HAL_NVIC_DisableIRQ(USART3_4_IRQn);
    }
}

void HAL_SPI_MspInit(SPI_HandleTypeDef* hspi)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  if(hspi->Instance == SPI1)
    {
      __HAL_RCC_SPI1_CLK_ENABLE();
      __HAL_RCC_GPIOB_CLK_ENABLE();

      GPIO_InitStruct.Pin       = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
      GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
      GPIO_InitStruct.Pull      = GPIO_NOPULL;
      GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
      GPIO_InitStruct.Alternate = GPIO_AF0_SPI1;
      HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

      HAL_NVIC_SetPriority(SPI1_IRQn, 1, 0);
      HAL_NVIC_EnableIRQ(SPI1_IRQn);
    }
}

void HAL_SPI_MspDeInit(SPI_HandleTypeDef* hspi)
{
  if(hspi->Instance == SPI1)
    {
      __HAL_RCC_SPI1_CLK_DISABLE();
      HAL_GPIO_DeInit(GPIOB, GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5);
      HAL_NVIC_DisableIRQ(SPI1_IRQn);
    }
}

void HAL_I2C_MspInit(I2C_HandleTypeDef* hi2c)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  if(hi2c->Instance == I2C1)
    {
      __HAL_RCC_GPIOB_CLK_ENABLE();

      GPIO_InitStruct.Pin       = GPIO_PIN_8 | GPIO_PIN_9;
      GPIO_InitStruct.Mode      = GPIO_MODE_AF_OD;
      GPIO_InitStruct.Pull      = GPIO_PULLUP;
      GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
      GPIO_InitStruct.Alternate = GPIO_AF1_I2C1;
      HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

      __HAL_RCC_I2C1_CLK_ENABLE();

      HAL_NVIC_SetPriority(I2C1_IRQn, 1, 0);
      HAL_NVIC_EnableIRQ(I2C1_IRQn);
    }
}

void HAL_I2C_MspDeInit(I2C_HandleTypeDef* hi2c)
{
  if(hi2c->Instance == I2C1)
    {
      __HAL_RCC_I2C1_CLK_DISABLE();
      HAL_GPIO_DeInit(GPIOB, GPIO_PIN_8 | GPIO_PIN_9);
      HAL_NVIC_DisableIRQ(I2C1_IRQn);
    }
}
