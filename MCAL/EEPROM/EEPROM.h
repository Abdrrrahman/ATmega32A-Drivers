/**
 * @file			EEPROM.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			MCAL
 * @module			EEPROM
 * @note			Target: ATmega32A
 * @version			0.1
 * @date			2026-12-29
 * @brief			MCAL implementation of the AVR internal EEPROM driver, covering
 *                  byte write, byte read and full memory erase.
 */

#ifndef EEPROM_H
#define EEPROM_H

#define EEPROM_SIZE 1024

void EEPROM_Write(uint16_t address, uint8_t data);
uint8_t EEPROM_Read(uint16_t address);
void EEPROM_Erase_All(void);

#endif