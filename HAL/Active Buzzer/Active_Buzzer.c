/**
 * @file			Active_Buzzer.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			HAL
 * @module			Active Buzzer
 * @version			0.1
 * @date			2026-10-27
 * @brief			HAL implementation for an active buzzer driver, covering pin initialization,
 *                  on/off/toggle/write control and status reading.
 */

#include "Active_Buzzer.h"
#include "../../MCAL/DIO/DIO.h"

/**
 * @brief			Configures the buzzer pin as an output.
 * @param			port	Port of the buzzer pin.
 * @param			pinNum	Pin number within the port.
 */
void Buzzer_Init(uint8_t port, uint8_t pinNum) {
    DIO_SetPinDirection(port, pinNum, 1);
}

/**
 * @brief			Turns the buzzer on by driving the pin high.
 * @param			port	Port of the buzzer pin.
 * @param			pinNum	Pin number within the port.
 */
void Buzzer_On(uint8_t port, uint8_t pinNum) {
    DIO_WritePin(port, pinNum, 1);
}

/**
 * @brief			Turns the buzzer off by driving the pin low.
 * @param			port	Port of the buzzer pin.
 * @param			pinNum	Pin number within the port.
 */
void Buzzer_Off(uint8_t port, uint8_t pinNum) {
    DIO_WritePin(port, pinNum, 0);
}

/**
 * @brief			Toggles the current state of the buzzer.
 * @param			port	Port of the buzzer pin.
 * @param			pinNum	Pin number within the port.
 */
void Buzzer_Toggle(uint8_t port, uint8_t pinNum) {
    DIO_TogglePin(port, pinNum);
}

/**
 * @brief			Writes the given state to the buzzer pin.
 * @param			port	Port of the buzzer pin.
 * @param			pinNum	Pin number within the port.
 * @param			state	1 turns the buzzer on, 0 turns it off.
 */
void Buzzer_Write(uint8_t port, uint8_t pinNum, uint8_t state) {
    DIO_WritePin(port, pinNum, state);
}

/**
 * @brief			Reads the logic level of the buzzer pin.
 * @param			port	Port of the buzzer pin.
 * @param			pinNum	Pin number within the port.
 * @return			The value returned by DIO_ReadPin for this pin.
 */
uint8_t Buzzer_ReadStatus(uint8_t port, uint8_t pinNum) {
    return DIO_ReadPin(port, pinNum);
}