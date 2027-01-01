/**
 * @file			Active_Buzzer.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			HAL
 * @module			Active Buzzer
 * @version			0.1
 * @date			2026-10-27
 * @brief			HAL implementation for an active buzzer driver, covering pin initialization,
 *                  on/off/toggle/write control and status reading.
 */

#ifndef ACTIVE_BUZZER_H
#define ACTIVE_BUZZER_H

#include <stdint.h>

void Buzzer_Init(uint8_t port, uint8_t pinNum);
void Buzzer_On(uint8_t port, uint8_t pinNum);
void Buzzer_Off(uint8_t port, uint8_t pinNum);
void Buzzer_Toggle(uint8_t port, uint8_t pinNum);
void Buzzer_Write(uint8_t port, uint8_t pinNum, uint8_t state);
uint8_t Buzzer_ReadStatus(uint8_t port, uint8_t pinNum);

#endif