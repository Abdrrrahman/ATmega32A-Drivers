/**
 * @file			Button.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			HAL
 * @module			Button
 * @version			0.1
 * @date			2026-10-27
 * @brief			HAL implementation for a push-button driver, covering pin initialization and
 *                  active-high/active-low reads with and without debouncing.
 */

#ifndef BUTTON_H
#define BUTTON_H

#ifndef F_CPU
    #error "F_CPU is not defined!"
#endif
#include <util/delay.h>
#include <stdint.h>

#define IS_PULL_UP                      1
#define NOT_PULL_UP                     0

#define IS_PRESSED                      1
#define IS_RELEASED                     0

void Button_Init(uint8_t port, uint8_t pinNum, uint8_t isPullUp);
uint8_t Button_ReadActiveHighBounce(uint8_t port, uint8_t pinNum);
uint8_t Button_ReadActiveHighBounce(uint8_t port, uint8_t pinNum);
uint8_t Button_ReadActiveHighDebounce(uint8_t port, uint8_t pinNum);
uint8_t Button_ReadActiveLowDebounce(uint8_t port, uint8_t pinNum);

#endif