/**
 * @file			Led.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			HAL
 * @module			Led
 * @version			0.1
 * @date			2026-10-27
 * @brief			Public interface of the LED driver, declaring initialization,
 *                  on/off/toggle/write control and status reading functions.
 */

#ifndef LED_H
#define LED_H

#include "../../MCAL/Dio/Dio.h"

void Led_Init(uint8_t port, uint8_t pinNum);
void Led_On(uint8_t port, uint8_t pinNum);
void Led_Off(uint8_t port, uint8_t pinNum);
void Led_Toggle(uint8_t port, uint8_t pinNum);
void Led_Write(uint8_t port, uint8_t pinNum, uint8_t state);
uint8_t Led_ReadStatus(uint8_t port, uint8_t pinNum);

#endif