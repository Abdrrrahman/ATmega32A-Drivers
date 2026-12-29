/**
 * @file		    LCD_interface.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer		    HAL
 * @module		    LCD
 * @version		    0.1
 * @date		    2026-12-4
 * @brief		    HAL interface for an HD44780-style character LCD driver, defining controller command macros, 4-bit/8-bit mode constants, and prototypes for initialization, I/O, cursor/display control, and custom character registration.
 */

#ifndef LCD_INTERFACE_H
#define LCD_INTERFACE_H
#include <stdint.h>

// <<<<<<<<<<<<<<<<<<   Interface   >>>>>>>>>>>>>>>>>>

#define NULL                                    ((void *)0)

//  Normal Commands
#define COMMAND_CLEAR                           0x01
#define COMMAND_RET_HOME                        0x02
#define COMMAND_INC_CURS                        0x06
#define COMMAND_CURS_SHIFT_LEFT                 0x10
#define COMMAND_CURS_SHIFT_RIGHT                0x14
#define COMMAND_DISP_SHIFT_LEFT                 0x18
#define COMMAND_DISP_SHIFT_RIGHT                0x1C
#define COMMAND_FORCE_CURS_FIRST_LINE           0x80
#define COMMAND_FORCE_CURS_SECOND_LINE          0xC0

//  DISPLAY_CONTROL_MODE
#define COMMAND_DISP_OFF_CURS_OFF               0x08
#define COMMAND_DISP_OFF_CURS_ON                0x0A
#define COMMAND_DISP_ON_CURS_OFF                0x0C
#define COMMAND_DISP_ON_CURS_ON                 0x0E
#define COMMAND_DISP_ON_CURS_BLINK              0x0F

//  ENTRY_MODE
#define COMMAND_ENTRY_CURS_SHIFT_RIGHT          0x04
#define COMMAND_ENTRY_CURS_SHIFT_LEFT           0x06
#define COMMAND_ENTRY_DISP_SHIFT_RIGHT          0x05
#define COMMAND_ENTRY_DISP_SHIFT_LEFT           0x07

//  FOUR_BIT_FUNCTION_SET
#define COMMAND_4_BITS_1_LINE_5X7_DOTS          0x20
#define COMMAND_4_BITS_1_LINE_5X10_DOTS         0x24
#define COMMAND_4_BITS_2_LINES_5X7_DOTS         0x28

//  EIGHT_BIT_FUNCTION_SET
#define COMMAND_8_BITS_2_LINES_5X10_DOTS        0x28
#define COMMAND_8_BITS_1_LINE_5X10_DOTS         0x34
#define COMMAND_8_BITS_2_LINES_5X7_DOTS         0x38
    
//  OPERATING_MODE
#define FOUR_BIT_MODE                           0
#define EIGHT_BIT_MODE                          1

//  NIBBLE_CONNECTION
#define FOUR_BIT_LOWER_NIBBLE                   0
#define FOUR_BIT_HIGHER_NIBBLE                  1


// <<<<<<<<<<<<<<<<<<   Functions Prototypes    >>>>>>>>>>>>>>>>>>

void LCD_vInit(void);
void LCD_vSend_Char(uint8_t data);
void LCD_vSend_Command(uint8_t command);
void LCD_vSend_String(char *string);
void LCD_vMove_Cursor(uint8_t row, uint8_t col);
void LCD_vSet_DDRAM_Address(uint8_t address);
void LCD_vSet_CGRAM_Address(uint8_t address);
void LCD_vShift_Cursor(uint8_t is_Left);
void LCD_vShift_Display(uint8_t is_Left);
void LCD_vReturn_Home();
void LCD_vClear();
uint8_t LCD_u8Read_Data(void);
uint8_t LCD_u8Read_Busy_Flag(void);
void LCD_vRegister_Custom_Chars(
    const uint8_t *customChar1, 
    const uint8_t *customChar2,
    const uint8_t *customChar3,
    const uint8_t *customChar4,
    const uint8_t *customChar5,
    const uint8_t *customChar6,
    const uint8_t *customChar7,
    const uint8_t *customChar8
);

#endif