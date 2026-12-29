/**
 * @file			EXTI_interface.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			MCAL
 * @module			EXTI
 * @note			Target: ATmega32A
 * @version			0.1
 * @date			2026-10-27
 * @brief			Public interface of the EXTI driver, declaring line, sense mode, nesting
 *                  and status macros, and the driver function prototypes.
 */

#ifndef EXTI_INTERFACE_H
#define EXTI_INTERFACE_H

#include <stdint.h>

#define NULL                        ((void *)0)

// <<<<<<<<<<<<<<<<<<   Interface   >>>>>>>>>>>>>>>>>>

#define EXTI0_LINE                  INT0
#define EXTI1_LINE                  INT1
#define EXTI2_LINE                  INT2

#define EXTI_LOW_LEVEL              0
#define EXTI_ON_CHANGE              1
#define EXTI_FALLING_EDGE           2
#define EXTI_RISING_EDGE            3

#define EXTI_NESTING_DISABLED       0
#define EXTI_NESTING_ENABLED        1

#define OK                          0
#define NOK                         1

// <<<<<<<<<<<<<<<<<<   Functions Prototypes    >>>>>>>>>>>>>>>>>>

// Pre-Build Initializaiton
void EXTI_vInit(void);

// Post-Build Configuration
uint8_t EXTI_u8SetSenseMode(uint8_t Copy_u8Line, uint8_t Copy_u8SenseMode);
uint8_t EXTI_u8SetNestingMode(uint8_t Copy_u8Line, uint8_t Copy_u8NestingMode);

// Enabling and Disabling a specific Interrupt Source
uint8_t EXTI_u8EnableInterrupt(uint8_t Copy_u8Line);
uint8_t EXTI_u8DisableInterrupt(uint8_t Copy_u8Line);

// Accessing the flag of a specific Interrupt Source
uint8_t EXTI_u8ClearFlag(uint8_t Copy_u8Line);
uint8_t EXTI_u8GetFlag(uint8_t Copy_u8Line, uint8_t *Copy_pu8FlagState);

// Registering a specific callback function to a specific Interrupt Source
uint8_t EXTI_u8SetCallBack(uint8_t Copy_u8Line, void (*Copy_pvCallback)(void));

#endif