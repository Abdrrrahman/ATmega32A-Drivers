/**
 * @file			Led.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			HAL
 * @module			Led
 * @version			0.1
 * @date			2026-10-27
 * @brief			HAL implementation for an LED driver, covering pin initialization,
 *                  on/off/toggle/write control and status reading.
 */

#include "Led.h"
#include "../../MCAL/DIO/DIO.h"

/**
 * @brief			Configures the LED pin as an output.
 * @param			port	    Port of the LED pin.
 * @param			pinNum	    Pin number within the port.
 */
void Led_Init(uint8_t port, uint8_t pinNum) {
    Dio_SetPinDirection(port, pinNum, 1);
}

/**
 * @brief			Turns the LED on by driving the pin high.
 * @param			port	    Port of the LED pin.
 * @param			pinNum	    Pin number within the port.
 */
void Led_On(uint8_t port, uint8_t pinNum) {
    Dio_WritePin(port, pinNum, 1);
}

/**
 * @brief			Turns the LED off by driving the pin low.
 * @param			port	    Port of the LED pin.
 * @param			pinNum	    Pin number within the port.
 */
void Led_Off(uint8_t port, uint8_t pinNum) {
    Dio_WritePin(port, pinNum, 0);
}

/**
 * @brief			Toggles the current state of the LED.
 * @param			port	    Port of the LED pin.
 * @param			pinNum	    Pin number within the port.
 */
void Led_Toggle(uint8_t port, uint8_t pinNum) {
    Dio_TogglePin(port, pinNum);
}

/**
 * @brief			Writes the given state to the LED pin.
 * @param			port	    Port of the LED pin.
 * @param			pinNum	    Pin number within the port.
 * @param			state	    1 drives the pin high, 0 drives it low.
 */
void Led_Write(uint8_t port, uint8_t pinNum, uint8_t state) {
    Dio_WritePin(port, pinNum, state);
}

/**
 * @brief			Reads the logic level of the LED pin.
 * @param			port	    Port of the LED pin.
 * @param			pinNum	    Pin number within the port.
 * @return			The value returned by Dio_ReadPin for this pin.
 */
uint8_t Led_ReadStatus(uint8_t port, uint8_t pinNum) {
    return Dio_ReadPin(port, pinNum);
}