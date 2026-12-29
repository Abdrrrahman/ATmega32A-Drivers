/**
 * @file			Seven_Segment.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			HAL
 * @module			SSD
 * @version			0.1
 * @date			2026-10-27
 * @brief			HAL implementation for a seven-segment display wired to a full port,
 *                  supporting common-cathode and common-anode types.
 */

#ifndef SEVEN_SEGMENT_H
#define SEVEN_SEGMENT_H

#include "../../MCAL/Dio/Dio.h"

void Seven_seg_Init(uint8_t port);
void Seven_seg_Write(uint8_t port, uint8_t isCommonCathode, uint8_t displayValue);

#endif