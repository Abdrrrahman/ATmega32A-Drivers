/**
 * @file			EEPROM.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			MCAL
 * @module			EEPROM
 * @note			Target: ATmega32A
 * @version			0.1
 * @date			2026-10-27
 * @brief			MCAL implementation of the AVR internal EEPROM driver, covering
 *                  byte write, byte read and full memory erase.
 */

#include "EEPROM.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include "../../LIB/std_macros.h"

/**
 * @brief			Writes one byte to EEPROM.
 *                  Waits for any previous write, then starts the new one with
 *                  interrupts disabled during the timed sequence.
 * @param			address			EEPROM address to write.
 * @param			data			Byte to store.
 * @note			Returns before the write has finished.
 */
void EEPROM_Write(const uint16_t address, const uint8_t data)
{
    while(READ_BIT(EECR, EEWE));

    EEARL = (uint8_t) address;
    EEARH = (uint8_t) (address>>8);
    EEDR = data;

    uint8_t sreg = SREG;            // Saving Interrupts state
    cli();                          // clearing interrupts

    SET_BIT(EECR, EEMWE);
    SET_BIT(EECR, EEWE);

    SREG = sreg;                    // Regaining saved interrupts state
}

/**
 * @brief			Reads one byte from EEPROM, waiting for any write in progress.
 * @param			address			EEPROM address to read.
 * @return			The byte stored at the address.
 */
uint8_t EEPROM_Read(const uint16_t address)
{
    while(READ_BIT(EECR, EEWE));

    EEARL = (uint8_t) address;
    EEARH = (uint8_t) (address>>8);
    SET_BIT(EECR, EERE);
    
    return EEDR;
}

/**
 * @brief			Erases the whole EEPROM by setting every byte to 0xFF.
 *                  Bytes that already hold 0xFF are skipped to reduce wear.
 */
void EEPROM_Erase_All(void)
{
    for(uint16_t address = 0; address < EEPROM_SIZE; address++)
    {
        if(EEPROM_Read(address) != 0xFF)
        {
            EEPROM_Write(address, 0xFF);
        }
    }
}