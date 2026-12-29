/**
 * @file			Seven_Segment_BCD.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			HAL
 * @module			SSD BCD
 * @version			0.1
 * @date			2026-10-27
 * @brief			HAL implementation for a BCD-driven seven-segment display, covering
 *                  pin initialization and digit writes on either port nibble.
 */

#ifndef SEVEN_SEGMENT_BCD_H
#define SEVEN_SEGMENT_BCD_H

#include "../../MCAL/Dio/Dio.h"

void Seven_seg_Bcd_Init(uint8_t port, uint8_t is_lowerNibble);
void Seven_seg_Bcd_Write(uint8_t port, uint8_t is_lowerNibble, uint8_t displayValue);

#endif