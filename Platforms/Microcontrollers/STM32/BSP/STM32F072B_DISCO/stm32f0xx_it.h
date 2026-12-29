/**
  ******************************************************************************
  * @file    stm32f0xx_it.h
  * @brief   Interrupt handlers for the GEN STM32F072B-DISCO BSP.
  ******************************************************************************
  */

#ifndef GEN_STM32_F0XX_IT_H
#define GEN_STM32_F0XX_IT_H

#ifdef __cplusplus
extern "C" {
#endif

void NMI_Handler(void);
void HardFault_Handler(void);
void SVC_Handler(void);
void PendSV_Handler(void);
void SysTick_Handler(void);
void USART1_IRQHandler(void);
void USART3_4_IRQHandler(void);
void SPI1_IRQHandler(void);
void I2C1_IRQHandler(void);
void EXTI0_1_IRQHandler(void);
void EXTI2_3_IRQHandler(void);
void EXTI4_15_IRQHandler(void);

#ifdef __cplusplus
}
#endif

#endif /* GEN_STM32_F0XX_IT_H */
