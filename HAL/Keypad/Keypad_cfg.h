/**
 * @file		    Keypad_cfg.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer		    HAL
 * @module		    Keypad
 * @version		    0.1
 * @date		    2026-12-28
 * @brief		    Pre-build configuration for keypad port/pin wiring, 
 *                  bounds/overlap checks, and key layout selection.
 */

#ifndef KEYPAD_CFG_H
#define KEYPAD_CFG_H

#include "Keypad_interface.h"

/* Pins Per Port in the Controller, used to avoid physical wiring mis connections */
#define KEYPAD_PINS_PER_PORT            8

// <<<<<<<<<<<<<<<<<<   Wiring Configuration      >>>>>>>>>>>>>>>>>>

#define KEYPAD_ROWS_PORT                'A'
#define KEYPAD_ROWS_FIRST_PIN           0

#define KEYPAD_COLS_PORT                'A'
#define KEYPAD_COLS_FIRST_PIN           4

#define KEYPAD_ROWS_NUM                 4
#define KEYPAD_COLS_NUM                 4

#if (KEYPAD_ROWS_FIRST_PIN + KEYPAD_ROWS_NUM > KEYPAD_PINS_PER_PORT) || \
    (KEYPAD_COLS_FIRST_PIN + KEYPAD_COLS_NUM > KEYPAD_PINS_PER_PORT)
    #error "Invalid Keypad Wiring"
#endif

#if (KEYPAD_ROWS_PORT == KEYPAD_COLS_PORT) && \
    (KEYPAD_ROWS_FIRST_PIN < KEYPAD_COLS_FIRST_PIN + KEYPAD_COLS_NUM) && \
    (KEYPAD_COLS_FIRST_PIN < KEYPAD_ROWS_FIRST_PIN + KEYPAD_ROWS_NUM)
    #error "Keypad rows and columns overlap"
#endif

// <<<<<<<<<<<<<<<<<<   Pre-Build Configuration   >>>>>>>>>>>>>>>>>>

/*
    Pre-Build Layout Options for Keypad:
        - KEYPAD_PROTEUS_LAYOUT
        - KEYPAD_PHYSICAL_LAYOUT
*/
#define KEYPAD_LAYOUT                   KEYPAD_PHYSICAL_LAYOUT
#if (KEYPAD_LAYOUT == KEYPAD_PROTEUS_LAYOUT)
    #define KEYPAD_KEYS                 KEYPAD_PROTEUS_KEYS
#elif (KEYPAD_LAYOUT == KEYPAD_PHYSICAL_LAYOUT)
    #define KEYPAD_KEYS                 KEYPAD_PHYSICAL_KEYS
#else
    #error "Wrong Keypad Layout"
#endif

#endif