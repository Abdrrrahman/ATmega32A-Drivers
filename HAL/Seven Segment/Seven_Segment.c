/**
 * @file			Seven_Segment.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			HAL
 * @module			SSD
 * @version			0.1
 * @date			2026-10-27
 * @brief			HAL implementation for a seven-segment display wired to a full port,
 *                  supporting common-cathode and common-anode types.
 */

#include "Seven_Segment.h"
#include "../../MCAL/DIO/DIO.h"

static const uint8_t sev_seg_map[] = { 
    0b00111111, // 0
    0b00000110, // 1
    0b01011011, // 2
    0b01001111, // 3
    0b01100110, // 4
    0b01101101, // 5
    0b01111101, // 6
    0b00000111, // 7
    0b01111111, // 8
    0b01101111, // 9
    0b01110111, // 10 -> A
    0b01111100, // 11 -> b
    0b00111001, // 12 -> C
    0b01011110, // 13 -> d
    0b01111001, // 14 -> E
    0b01110001, // 15 -> F
    0b10000000, // .
    0b00000000, // Nothing
    0b11111111  // All
};

/**
 * @brief			Configures the display port as an output.
 * @param			port			        Port connected to the display segments.
 */
void Seven_seg_Init(uint8_t port) {
    Dio_SetPortDirection(port, 0xff);
}

/**
 * @brief			Displays a symbol from the segment map.
 *                  Values of 19 or more are ignored.
 * @param			port			        Port connected to the display segments.
 * @param			isCommonCathode	        Non-zero for common cathode, 0 for common anode.
 * @param			displayValue	        0 to 15 for digits 0 to F, 16 for the decimal point,
 *                  17 for blank, 18 for all segments on.
 */
void Seven_seg_Write(uint8_t port, uint8_t isCommonCathode, uint8_t displayValue) {
    if(displayValue < 19) {
        if(isCommonCathode) {
            Dio_WritePort(port, sev_seg_map[displayValue]);
        } else {
            Dio_WritePort(port, ~sev_seg_map[displayValue]);
        }
    }
}