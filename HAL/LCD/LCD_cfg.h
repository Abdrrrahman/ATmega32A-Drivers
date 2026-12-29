/**
 * @file		    LCD_cfg.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer		    HAL
 * @module		    LCD
 * @version		    0.1
 * @date		    2026-12-4
 * @brief		    Pre-build configuration header for an LCD HAL driver, defining data/control port and pin mappings along with compile-time checks for operating mode, nibble selection, entry mode, display control, and function set options.
 */

#ifndef LCD_CFG_H
#define LCD_CFG_H

#include "LCD_interface.h"


// <<<<<<<<<<<<<<<<<<   Wiring Configuration      >>>>>>>>>>>>>>>>>>

#define LCD_DATA_PORT                           'A'
#define LCD_CONTROL_PORT                        'A'
#define LCD_EN_PIN                              4
#define LCD_RW_PIN                              5
#define LCD_RS_PIN                              6


// <<<<<<<<<<<<<<<<<<   Pre-Build Configuration   >>>>>>>>>>>>>>>>>>

/*
    Pre-Build Operating Mode Options for LCD:
        - FOUR_BIT_MODE
        - EIGHT_BIT_MODE
*/
#define OPERATING_MODE                      FOUR_BIT_MODE
#if (OPERATING_MODE != FOUR_BIT_MODE) && (OPERATING_MODE != EIGHT_BIT_MODE)
    #error "Invalid LCD Operating Mode"
#endif

#if OPERATING_MODE == FOUR_BIT_MODE
/*
    Pre-Build 4-Bit Mode Data Nibble Connection Options for LCD:
        - FOUR_BIT_LOWER_NIBBLE
        - FOUR_BIT_HIGHER_NIBBLE
*/
#define NIBBLE_CONNECTION                   FOUR_BIT_LOWER_NIBBLE
#if (NIBBLE_CONNECTION != FOUR_BIT_HIGHER_NIBBLE) && (NIBBLE_CONNECTION != FOUR_BIT_LOWER_NIBBLE)
    #error "Invalid LCD Nibble Connection"
#endif  
#endif

/*
    Pre-Build Entry Mode Options for LCD:
        - COMMAND_ENTRY_CURS_SHIFT_RIGHT
        - COMMAND_ENTRY_CURS_SHIFT_LEFT
        - COMMAND_ENTRY_DISP_SHIFT_RIGHT
        - COMMAND_ENTRY_DISP_SHIFT_LEFT
*/
#define ENTRY_MODE                          COMMAND_ENTRY_CURS_SHIFT_LEFT
#if (ENTRY_MODE < COMMAND_ENTRY_CURS_SHIFT_RIGHT || ENTRY_MODE > COMMAND_ENTRY_DISP_SHIFT_LEFT)
    #error "Invalid Entry Mode"
#endif

/*
    Pre-Build Display Control Mode Options for LCD:
        - COMMAND_DISP_OFF_CURS_OFF
        - COMMAND_DISP_OFF_CURS_ON
        - COMMAND_DISP_ON_CURS_OFF
        - COMMAND_DISP_ON_CURS_ON
        - COMMAND_DISP_ON_CURS_BLINK
*/
#define DISPLAY_CONTROL_MODE                COMMAND_DISP_ON_CURS_OFF
#if (DISPLAY_CONTROL_MODE != COMMAND_DISP_OFF_CURS_OFF && \
     DISPLAY_CONTROL_MODE != COMMAND_DISP_OFF_CURS_ON  && \
     DISPLAY_CONTROL_MODE != COMMAND_DISP_ON_CURS_OFF && \
     DISPLAY_CONTROL_MODE != COMMAND_DISP_ON_CURS_ON && \
     DISPLAY_CONTROL_MODE != COMMAND_DISP_ON_CURS_BLINK)
    #error "Invalide Display Control Mode"
#endif

#if OPERATING_MODE == FOUR_BIT_MODE
/*
    Pre-Build Four Bit Mode Function Set Options for LCD:
        - COMMAND_4_BITS_1_LINE_5X7_DOTS
        - COMMAND_4_BITS_1_LINE_5X10_DOTS
        - COMMAND_4_BITS_2_LINES_5X7_DOTS
*/
#define FOUR_BIT_FUNCTION_SET               COMMAND_4_BITS_2_LINES_5X7_DOTS
#if (   FOUR_BIT_FUNCTION_SET < COMMAND_4_BITS_1_LINE_5X7_DOTS || \
        FOUR_BIT_FUNCTION_SET > COMMAND_4_BITS_2_LINES_5X7_DOTS )  
        #error "Invalide Four Bit Mode Function Set"
#endif

#elif OPERATING_MODE == EIGHT_BIT_MODE
/*
    Pre-Build Eight Bit Mode Function Set Options for LCD:
        - COMMAND_8_BITS_2_LINES_5X10_DOTS
        - COMMAND_8_BITS_1_LINE_5X10_DOTS
        - COMMAND_8_BITS_2_LINES_5X7_DOTS
*/
#define EIGHT_BIT_FUNCTION_SET              COMMAND_8_BITS_2_LINES_5X7_DOTS
#if (   EIGHT_BIT_FUNCTION_SET < COMMAND_8_BITS_2_LINES_5X10_DOTS || \
        EIGHT_BIT_FUNCTION_SET > COMMAND_8_BITS_2_LINES_5X7_DOTS)
        #error "Invalid Eight Bit Mode Function Set"
#endif

#endif

#endif