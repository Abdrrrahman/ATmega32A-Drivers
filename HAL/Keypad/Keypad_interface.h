/**
 * @file		    Keypad_interface.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer		    HAL
 * @module		    Keypad
 * @version		    0.1
 * @date		    2026-12-28
 * @brief		    HAL interface for matrix keypad layout macros and initialization/key-read prototypes.
 */

#ifndef KEYPAD_INTERFACE_H
#define KEYPAD_INTERFACE_H

#include <stdint.h>

// <<<<<<<<<<<<<<<<<<   Interface   >>>>>>>>>>>>>>>>>>

#define KEYPAD_NO_KEY                   '\0'

/* Layout IDs, used for selection */
#define KEYPAD_PROTEUS_LAYOUT           1
#define KEYPAD_PHYSICAL_LAYOUT          2

/* Layout contents */
#define KEYPAD_PROTEUS_KEYS                     \
{                                               \
    {'7', '8', '9', '/'},                       \
    {'4', '5', '6', '*'},                       \
    {'1', '2', '3', '-'},                       \
    {'C', '0', '=', '+'}                        \
}

#define KEYPAD_PHYSICAL_KEYS                    \
{                                               \
    {'1', '2', '3', 'A'},                       \
    {'4', '5', '6', 'B'},                       \
    {'7', '8', '9', 'C'},                       \
    {'*', '0', '#', 'D'}                        \
}

// <<<<<<<<<<<<<<<<<<   Functions Prototypes    >>>>>>>>>>>>>>>>>>

void Keypad_vInit(void);
uint8_t Keypad_u8GetKey(void);
uint8_t Keypad_u8WaitKey(void);

#endif