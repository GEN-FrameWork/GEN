/**
  ******************************************************************************
  * @file    GEN_STM32_Board.h
  * @brief   Common STM32 board API for GEN TARGET=STM32.
  ******************************************************************************
  */

#ifndef GEN_STM32_BOARD_H
#define GEN_STM32_BOARD_H

#ifdef __cplusplus
extern "C" {
#endif

#include "XSTM32_HAL.h"

void GEN_STM32_BoardInit(void);
void SystemClock_Config(void);
void Error_Handler(void);

UART_HandleTypeDef* GEN_STM32_GetUART1Handle(void);
UART_HandleTypeDef* GEN_STM32_GetUART1IRQHandle(void);
void                GEN_STM32_SetUART1IRQHandle(UART_HandleTypeDef* huart);

SPI_HandleTypeDef*  GEN_STM32_GetSPI1Handle(void);
I2C_HandleTypeDef*  GEN_STM32_GetI2C1Handle(void);
I2C_HandleTypeDef*  GEN_STM32_GetI2C3Handle(void);

#ifdef __cplusplus
}
#endif

#endif /* GEN_STM32_BOARD_H */
