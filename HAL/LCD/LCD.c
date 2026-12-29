/**
 * @file            LCD.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer           HAL
 * @module          LCD
 * @version         0.1
 * @date            2026-12-4
 * @brief           HAL implementation for an HD44780-style character LCD driver, covering 4-bit and 8-bit
 *                  GPIO bus transfers, initialization, cursor/display control, busy-flag/data reads,
 *                  and CGRAM custom glyph registration.
 */

#ifndef F_CPU
    #error "F_CPU is not defined, set it in the build settings"
#endif
#include <util/delay.h>
#include "LCD_cfg.h"
#include "../../MCAL/DIO/DIO.h"
#include "LCD_interface.h"

// <<<<<<<<<<<<<<<<<<   Private Functions   >>>>>>>>>>>>>>>>>>

/**
 * @brief       Drives the LCD enable pin high and waits 2 ms.
 */
static void LCD_vSend_Rising_Edge(void)
{
    DIO_WritePin(LCD_CONTROL_PORT, LCD_EN_PIN, 1);
    _delay_ms(2);
}

/**
 * @brief       Drives the LCD enable pin low and waits 2 ms.
 */
static void LCD_vSend_Falling_Edge(void)
{
    DIO_WritePin(LCD_CONTROL_PORT, LCD_EN_PIN, 0);
    _delay_ms(2);
}

/**
 * @brief       Reads one byte from the LCD (requires RW to be wired).
 * @param       rs              0 for busy flag and address, 1 for data.
 * @return      The byte read from the LCD.
 */
static uint8_t LCD_u8Read_Byte(uint8_t rs)
{
    uint8_t data = 0;

#if OPERATING_MODE == EIGHT_BIT_MODE

    DIO_SetPortDirection(LCD_DATA_PORT, 0);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RS_PIN,rs);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RW_PIN, 1);

    LCD_vSend_Rising_Edge();
    data = DIO_ReadPort(LCD_DATA_PORT);
    LCD_vSend_Falling_Edge();

    DIO_WritePin(LCD_CONTROL_PORT, LCD_RW_PIN, 0);
    DIO_SetPortDirection(LCD_DATA_PORT, 1);

#elif OPERATING_MODE == FOUR_BIT_MODE

#if NIBBLE_CONNECTION == FOUR_BIT_LOWER_NIBBLE

    DIO_SetLowerNibbleDirection(LCD_DATA_PORT, 0);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RS_PIN, rs);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RW_PIN, 1);

    LCD_vSend_Rising_Edge();
    data = (uint8_t) ((DIO_ReadLowerNibble(LCD_DATA_PORT) & 0x0F) << 4);
    LCD_vSend_Falling_Edge();
    
    LCD_vSend_Rising_Edge();
    data |= (uint8_t) (DIO_ReadLowerNibble(LCD_DATA_PORT) &0x0F);
    LCD_vSend_Falling_Edge();
    
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RW_PIN, 0);
    DIO_SetLowerNibbleDirection(LCD_DATA_PORT, 1);

#elif NIBBLE_CONNECTION == FOUR_BIT_HIGHER_NIBBLE

    DIO_SetHigherNibbleDirection(LCD_DATA_PORT, 0);    
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RS_PIN, rs);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RW_PIN, 1);

    LCD_vSend_Rising_Edge();
    data = (uint8_t) ((DIO_ReadHigherNibble(LCD_DATA_PORT) & 0x0F) << 4);
    LCD_vSend_Falling_Edge();

    LCD_vSend_Rising_Edge();
    data |= (uint8_t) (DIO_ReadHigherNibble(LCD_DATA_PORT) & 0x0F);
    LCD_vSend_Falling_Edge();

    DIO_WritePin(LCD_CONTROL_PORT, LCD_RW_PIN, 0);
    DIO_SetHigherNibbleDirection(LCD_DATA_PORT, 1);

#endif
#endif
    return data;
}

// <<<<<<<<<<<<<<<<<<   Public Functions   >>>>>>>>>>>>>>>>>>

/**
 * @brief       Writes one character to the LCD.
 * @param       data            Character code to display.
 */
void LCD_vSend_Char(uint8_t data)
{
#if OPERATING_MODE == EIGHT_BIT_MODE
    DIO_WritePort(LCD_DATA_PORT, data);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RS_PIN, 1);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge(); 
#elif OPERATING_MODE == FOUR_BIT_MODE

#if NIBBLE_CONNECTION == FOUR_BIT_LOWER_NIBBLE
   //  Writing Higher Nibble of data
    DIO_WriteLowerNibble(LCD_DATA_PORT, data >> 4);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RS_PIN, 1);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge();

    //  Writing Lower Nibble of data
    DIO_WriteLowerNibble(LCD_DATA_PORT, data);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge();
#elif NIBBLE_CONNECTION == FOUR_BIT_HIGHER_NIBBLE
    //  Writing Higher Nibble of data
    DIO_WriteHigherNibble(LCD_DATA_PORT, data >> 4);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RS_PIN, 1);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge();

    //  Writing Lower Nibble of data
    DIO_WriteHigherNibble(LCD_DATA_PORT, data);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge();
#endif

#endif
}

/**
 * @brief       Sends a command byte to the LCD controller.
 * @param       command         HD44780 instruction code.
 */
void LCD_vSend_Command(uint8_t command)
{
#if OPERATING_MODE == EIGHT_BIT_MODE
    DIO_WritePort(LCD_DATA_PORT, command);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RS_PIN, 0);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge(); 
#elif OPERATING_MODE == FOUR_BIT_MODE

#if NIBBLE_CONNECTION == FOUR_BIT_LOWER_NIBBLE
    //  Writing Higher Nibble of command
    DIO_WriteLowerNibble(LCD_DATA_PORT, command >> 4);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RS_PIN, 0);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge();

    //  Writing Lower Nibble of command
    DIO_WriteLowerNibble(LCD_DATA_PORT, command);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge();
#elif NIBBLE_CONNECTION == FOUR_BIT_HIGHER_NIBBLE
    //  Writing Higher Nibble of command
    DIO_WriteHigherNibble(LCD_DATA_PORT, command >> 4);
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RS_PIN, 0);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge();

    //  Writing Lower Nibble of command
    DIO_WriteHigherNibble(LCD_DATA_PORT, command);
    LCD_vSend_Rising_Edge();
    LCD_vSend_Falling_Edge();
#endif

#endif
}

/**
 * @brief       Initializes the GPIO pins and the LCD.
 *              Must be called before any other LCD function.
 */
void LCD_vInit(void)
{
    //1.    Waiting for >30ms
    _delay_ms(200);

    //2.    Setting Pins Direction for Output
#if OPERATING_MODE == EIGHT_BIT_MODE
    DIO_SetPortDirection(LCD_DATA_PORT, 1);
#elif OPERATING_MODE == FOUR_BIT_MODE
#if NIBBLE_CONNECTION == FOUR_BIT_LOWER_NIBBLE
    DIO_SetLowerNibbleDirection(LCD_DATA_PORT, 1);
#elif NIBBLE_CONNECTION == FOUR_BIT_HIGHER_NIBBLE
    DIO_SetHigherNibbleDirection(LCD_DATA_PORT, 1);
#endif
#endif

    DIO_SetPinDirection(LCD_CONTROL_PORT, LCD_EN_PIN, 1);
    DIO_SetPinDirection(LCD_CONTROL_PORT, LCD_RS_PIN, 1);
    // This is made for R/~W pin to set it to write mode as may I need to make it read later
    // But if not connected and connected to ground directly then you must comment this line.
    DIO_SetPinDirection(LCD_CONTROL_PORT, LCD_RW_PIN, 1);   
    DIO_WritePin(LCD_CONTROL_PORT, LCD_RW_PIN, 0);
    
    //3.    Which Operating Mode
#if OPERATING_MODE == EIGHT_BIT_MODE
    LCD_vSend_Command(EIGHT_BIT_FUNCTION_SET);
#elif OPERATING_MODE == FOUR_BIT_MODE
    LCD_vReturn_Home();
    LCD_vSend_Command(FOUR_BIT_FUNCTION_SET);
#endif

    //4.    Display ON/OFF Control
    LCD_vSend_Command(DISPLAY_CONTROL_MODE);

    //5.    Clear the Screen
    LCD_vClear();

    //6.    Entry Mode Set
    LCD_vSend_Command(ENTRY_MODE);  
}

/**
 * @brief       Writes a string to the LCD.
 * @param       string          Pointer to a null-terminated string.
 */
void LCD_vSend_String(char *string)
{
    while(*string != '\0')
    {
        LCD_vSend_Char(*string);
        string++;
    }
}

/**
 * @brief       Positions the LCD cursor at the given row and column.
 *              Invalid input moves it to the start of the first line.
 * @param       row             Row number (1 to 2).
 * @param       col             Column number (1 to 16).
 */
void LCD_vMove_Cursor(uint8_t row, uint8_t col)
{   
    uint8_t command = COMMAND_FORCE_CURS_FIRST_LINE;

    if(col >= 1 && col <= 16)
    {
        if (row == 1)
        {
            command += col - 1;
        } else if (row == 2)
        {
            command = COMMAND_FORCE_CURS_SECOND_LINE + col - 1;
        }
    }

    LCD_vSend_Command(command);
}

/**
 * @brief       Sets the DDRAM (display memory) address.
 * @param       address         7-bit address (0x00 to 0x7F).
 */
void LCD_vSet_DDRAM_Address(uint8_t address)
{
    LCD_vSend_Command((uint8_t) (0x80U | (address & 0x7FU)));
}

/**
 * @brief       Sets the CGRAM (custom character memory) address.
 * @param       address         6-bit address (0x00 to 0x3F).
 */
void LCD_vSet_CGRAM_Address(uint8_t address)
{
    LCD_vSend_Command((uint8_t) (0x40U | (address & 0x3FU)));
}

/**
 * @brief       Shifts the cursor by one position.
 * @param       is_Left         Non-zero shifts left, 0 shifts right.
 */
void LCD_vShift_Cursor(uint8_t is_Left)
{
    is_Left ? 
            LCD_vSend_Command(COMMAND_CURS_SHIFT_LEFT) 
            : 
            LCD_vSend_Command(COMMAND_CURS_SHIFT_RIGHT);
}

/**
 * @brief       Shifts the whole display by one position.
 * @param       is_Left         Non-zero shifts left, 0 shifts right.
 */
void LCD_vShift_Display(uint8_t is_Left)
{
    is_Left ? 
            LCD_vSend_Command(COMMAND_DISP_SHIFT_LEFT) 
            : 
            LCD_vSend_Command(COMMAND_DISP_SHIFT_RIGHT);
}

/**
 * @brief       Returns the cursor and display to the home position.
 */
void LCD_vReturn_Home()
{
    LCD_vSend_Command(COMMAND_RET_HOME);
    _delay_ms(10);
}

/**
 * @brief       Clears the display and returns the cursor home.
 */
void LCD_vClear()
{
    LCD_vSend_Command(COMMAND_CLEAR);
    _delay_ms(10);
}

/**
 * @brief       Reads a data byte from the current DDRAM or CGRAM address.
 * @return      The data byte.
 */
uint8_t LCD_u8Read_Data(void)
{
    return LCD_u8Read_Byte(1U);
}

/**
 * @brief       Reads the LCD busy flag.
 * @return      1 if the controller is busy, 0 if it is ready.
 */
uint8_t LCD_u8Read_Busy_Flag(void)
{
    return (uint8_t)((LCD_u8Read_Byte(0) & (1U<<7)) >> 7);
}

/**
 * @brief       Stores 8 custom characters in CGRAM (codes 0 to 7).
 *              Leaves the DDRAM address at 0.
 * @param       customChar1     8-byte pattern for character code 0.
 * @param       customChar2     8-byte pattern for character code 1.
 * @param       customChar3     8-byte pattern for character code 2.
 * @param       customChar4     8-byte pattern for character code 3.
 * @param       customChar5     8-byte pattern for character code 4.
 * @param       customChar6     8-byte pattern for character code 5.
 * @param       customChar7     8-byte pattern for character code 6.
 * @param       customChar8     8-byte pattern for character code 7.
 */
void LCD_vRegister_Custom_Chars(
    const uint8_t *customChar1, 
    const uint8_t *customChar2,
    const uint8_t *customChar3,
    const uint8_t *customChar4,
    const uint8_t *customChar5,
    const uint8_t *customChar6,
    const uint8_t *customChar7,
    const uint8_t *customChar8
) 
{
    //  Set the Address Counter to the CGRAM.
    LCD_vSet_CGRAM_Address(0);

    //  Store custom char 1 in CGRAM first 8 locations
    for(uint8_t i=0; i<8; i++)
    {
        LCD_vSend_Char(customChar1[i]);
    }

    //  Store custom char 2 in CGRAM second 8 locations
    for(uint8_t i=0; i<8; i++)
    {
        LCD_vSend_Char(customChar2[i]);
    }

    //  Store custom char 3 in CGRAM third 8 locations
    for(uint8_t i=0; i<8; i++)
    {
        LCD_vSend_Char(customChar3[i]);
    }

    //  Store custom char 4 in CGRAM fourth 8 locations
    for(uint8_t i=0; i<8; i++)
    {
        LCD_vSend_Char(customChar4[i]);
    }

    //  Store custom char 5 in CGRAM fifth 8 locations
    for(uint8_t i=0; i<8; i++)
    {
        LCD_vSend_Char(customChar5[i]);
    }

    //  Store custom char 6 in CGRAM sixth 8 locations
    for(uint8_t i=0; i<8; i++)
    {
        LCD_vSend_Char(customChar6[i]);
    }

    //  Store custom char 7 in CGRAM seventh 8 locations
    for(uint8_t i=0; i<8; i++)
    {
        LCD_vSend_Char(customChar7[i]);
    }

    //  Store custom char 8 in CGRAM last 8 locations
    for(uint8_t i=0; i<8; i++)
    {
        LCD_vSend_Char(customChar8[i]);
    }

    //  Reset the Address Counter to the DDRAM.
    LCD_vSet_DDRAM_Address(0);
}