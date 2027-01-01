/**
 * @file			Seven_Segment_BCD.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			HAL
 * @module			SSD BCD
 * @version			0.1
 * @date			2026-10-27
 * @brief			HAL implementation for a BCD-driven seven-segment display, covering
 *                  pin initialization and digit writes on either port nibble.
 */

#include "Seven_Segment_BCD.h"
#include "../../MCAL/DIO/DIO.h"

/**
 * @brief			Configures the four BCD data pins of the chosen nibble as outputs.
 * @param			port			    Port connected to the BCD decoder.
 * @param			is_lowerNibble	    Non-zero selects pins 0 to 3, 0 selects pins 4 to 7.
 */
void Seven_seg_Bcd_Init(uint8_t port, uint8_t is_lowerNibble) {
    is_lowerNibble ? 
        Dio_SetLowerNibbleDirection(port, DIO_OUTPUT) 
        :
        Dio_SetHigherNibbleDirection(port, DIO_OUTPUT);
}

/**
 * @brief			Writes a BCD digit to the chosen nibble of the port.
 * @param			port			    Port connected to the BCD decoder.
 * @param			is_lowerNibble	    Non-zero selects pins 0 to 3, 0 selects pins 4 to 7.
 * @param			displayValue	    Digit to display (0 to 9).
 */
void Seven_seg_Bcd_Write(uint8_t port, uint8_t is_lowerNibble, uint8_t displayValue) {
    is_lowerNibble ? 
        Dio_WriteLowerNibble(port, displayValue) 
        : 
        Dio_WriteHigherNibble(port, displayValue);
}