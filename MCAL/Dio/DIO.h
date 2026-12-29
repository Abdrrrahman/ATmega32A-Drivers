/**
 * @file			DIO.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			MCAL
 * @module			DIO
 * @note			Target: ATmega32A
 * @version			0.1
 * @date			2026-9-1
 * @brief			MCAL implementation of the AVR digital I/O driver for ports A to D,
 *                  covering pin, nibble and port direction, read, write and pull-up control.
 */

#ifndef DIO_H
#define DIO_H

#include <stdint.h>

// <<<<<<<<<<<<<<<<<<   Interface   >>>>>>>>>>>>>>>>>>
#define DIO_LOW                 0
#define DIO_HIGH                1

#define DIO_INPUT               0
#define DIO_OUTPUT              1

// <<<<<<<<<<<<<<<<<<   Functions Prototypes    >>>>>>>>>>>>>>>>>>

// <<<<<<<<<<<<<<<<<<   Pin Specific Functions   >>>>>>>>>>>>>>>>>>
void DIO_SetPinDirection(uint8_t port, uint8_t pinNum, uint8_t isOutput);
void DIO_ConnectPinPullUp(uint8_t port, uint8_t pinNum, uint8_t isPullUp);
void DIO_WritePin(uint8_t port, uint8_t pinNum, uint8_t state);
void DIO_TogglePin(uint8_t port, uint8_t pinNum);
uint8_t DIO_ReadPin(uint8_t port, uint8_t pinNum);

// <<<<<<<<<<<<<<<<<<   Nibble Functions   >>>>>>>>>>>>>>>>>>
void DIO_WriteLowerNibble(uint8_t port, uint8_t value);
void DIO_WriteHigherNibble(uint8_t port, uint8_t value);
uint8_t DIO_ReadLowerNibble(uint8_t port);
uint8_t DIO_ReadHigherNibble(uint8_t port);
void DIO_SetLowerNibbleDirection(uint8_t port, uint8_t isOutput);
void DIO_SetHigherNibbleDirection(uint8_t port, uint8_t isOutput);

// <<<<<<<<<<<<<<<<<<   Port Specific Functions   >>>>>>>>>>>>>>>>>>
void DIO_SetPortDirection(uint8_t port, uint8_t isOutput);
void DIO_ConnectPortPullUp(uint8_t port, uint8_t isPullUp);
void DIO_WritePort(uint8_t port, uint8_t state);
void DIO_TogglePort(uint8_t port);
uint8_t DIO_ReadPort(uint8_t port);

#endif