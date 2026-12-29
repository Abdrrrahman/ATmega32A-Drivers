/**
 * @file			Dio.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			MCAL
 * @module			DIO
 * @note			Target: ATmega32A
 * @version			0.1
 * @date			2026-9-1
 * @brief			MCAL implementation of the AVR digital I/O driver for ports A to D,
 *                  covering pin, nibble and port direction, read, write and pull-up control.
 */

#include "Dio.h"
#include "../../LIB/std_macros.h"
#include <avr/io.h>

// <<<<<<<<<<<<<<<<<<   Pin Specific Functions   >>>>>>>>>>>>>>>>>>

/**
 * @brief			Sets the direction of a single pin.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			pinNum			Pin number (0 to 7).
 * @param			isOutput		Non-zero for output, 0 for input.
 */
void Dio_SetPinDirection(uint8_t port, uint8_t pinNum, uint8_t isOutput) {
    
    switch(port) {

        case 'A':
        case 'a':
            if(isOutput) {
                SET_BIT(DDRA, pinNum);
            } else {
                CLR_BIT(DDRA, pinNum);
            }
            break;

        case 'B':
        case 'b':
            if(isOutput) {
                SET_BIT(DDRB, pinNum);
            } else {
                CLR_BIT(DDRB, pinNum);
            }
            break;

        case 'C':
        case 'c':
            if(isOutput) {
                SET_BIT(DDRC, pinNum);
            } else {
                CLR_BIT(DDRC, pinNum);
            }
            break;

        case 'D':
        case 'd':
            if(isOutput) {
                SET_BIT(DDRD, pinNum);
            } else {
                CLR_BIT(DDRD, pinNum);
            }
            break;

        default:
            break;
    }
}

/**
 * @brief			Enables or disables the internal pull-up of an input pin.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			pinNum			Pin number (0 to 7).
 * @param			isPullUp		Non-zero enables the pull-up, 0 disables it.
 */
void Dio_ConnectPinPullUp(uint8_t port, uint8_t pinNum, uint8_t isPullUp) {
    switch(port) {
        case 'A':
        case 'a':
            if(isPullUp) {
                SET_BIT(PORTA, pinNum);
            } else {
                CLR_BIT(PORTA, pinNum);
            }
            break;

        case 'B':
        case 'b':
            if(isPullUp) {
                SET_BIT(PORTB, pinNum);
            } else {
                CLR_BIT(PORTB, pinNum);
            }
            break;

        case 'C':
        case 'c':
            if(isPullUp) {
                SET_BIT(PORTC, pinNum);
            } else {
                CLR_BIT(PORTC, pinNum);
            }
            break;

        case 'D':
        case 'd':
            if(isPullUp) {
                SET_BIT(PORTD, pinNum);
            } else {
                CLR_BIT(PORTD, pinNum);
            }
            break;

        default:
            break;
    }
}

/**
 * @brief			Writes a logic level to a single pin.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			pinNum			Pin number (0 to 7).
 * @param			state			Non-zero drives high, 0 drives low.
 */
void Dio_WritePin(uint8_t port, uint8_t pinNum, uint8_t state) {
    
    switch(port) {

        case 'A':
        case 'a':
            if(state) {
                SET_BIT(PORTA, pinNum);
            } else {
                CLR_BIT(PORTA, pinNum);
            }
            break;

        case 'B':
        case 'b':
            if(state) {
                SET_BIT(PORTB, pinNum);
            } else {
                CLR_BIT(PORTB, pinNum);
            }
            break;

        case 'C':
        case 'c':
            if(state) {
                SET_BIT(PORTC, pinNum);
            } else {
                CLR_BIT(PORTC, pinNum);
            }
            break;

        case 'D':
        case 'd':
            if(state) {
                SET_BIT(PORTD, pinNum);
            } else {
                CLR_BIT(PORTD, pinNum);
            }
            break;

        default:
            break;
    }
}

/**
 * @brief			Toggles the output level of a single pin.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			pinNum			Pin number (0 to 7).
 */
void Dio_TogglePin(uint8_t port, uint8_t pinNum) {

    switch(port) {

        case 'A':
        case 'a':
            TOG_BIT(PORTA, pinNum);
            break;

        case 'B':
        case 'b':
            TOG_BIT(PORTB, pinNum);
            break;

        case 'C':
        case 'c':
            TOG_BIT(PORTC, pinNum);
            break;

        case 'D':
        case 'd':
            TOG_BIT(PORTD, pinNum);
            break;

        default:
            break;
    }
}

/**
 * @brief			Reads the logic level of a single pin.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			pinNum			Pin number (0 to 7).
 * @return			The result of READ_BIT, or 0 for an invalid port.
 */
uint8_t Dio_ReadPin(uint8_t port, uint8_t pinNum) {

    uint8_t state = 0;

    switch(port) {

        case 'A':
        case 'a':
            state = READ_BIT(PINA, pinNum);
            break;

        case 'B':
        case 'b':
            state = READ_BIT(PINB, pinNum);
            break;

        case 'C':
        case 'c':
            state = READ_BIT(PINC, pinNum);
            break;

        case 'D':
        case 'd':
            state = READ_BIT(PIND, pinNum);
            break;

        default:
            break;
    }

    return state;
}

// <<<<<<<<<<<<<<<<<<   Nibble Functions   >>>>>>>>>>>>>>>>>>

/**
 * @brief			Writes a 4-bit value to pins 0 to 3, leaving pins 4 to 7 unchanged.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			value			Value to write; only the low 4 bits are used.
 */
void Dio_WriteLowerNibble(uint8_t port, uint8_t value) {
    value &= 0x0f;

    switch(port) {
        case 'A':
        case 'a':
            PORTA &= 0xf0;
            PORTA |= value;
            break;

        case 'B':
        case 'b':
            PORTB &= 0xf0;
            PORTB |= value;
            break;

        case 'C':
        case 'c':
            PORTC &= 0xf0;
            PORTC |= value;
            break;

        case 'D':
        case 'd':
            PORTD &= 0xf0;
            PORTD |= value;
            break;

        default:
            break;
    }
}

/**
 * @brief			Writes a 4-bit value to pins 4 to 7, leaving pins 0 to 3 unchanged.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			value			Value to write; only the low 4 bits are used.
 */
void Dio_WriteHigherNibble(uint8_t port, uint8_t value) {
    value <<= 4;

    switch (port)
    {
        case 'A':
        case 'a':
            PORTA &= 0x0f;
            PORTA |= value;
            break;
        
        case 'B':
        case 'b':
            PORTB &= 0x0f;
            PORTB |= value;
            break;

        case 'C':
        case 'c':
            PORTC &= 0x0f;
            PORTC |= value;
            break;

        case 'D':
        case 'd':
            PORTD &= 0x0f;
            PORTD |= value;
            break;

        default:
            break;
    }
}

/**
 * @brief			Sets the direction of pins 0 to 3.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			isOutput		Non-zero for output, 0 for input.
 */
void Dio_SetLowerNibbleDirection(uint8_t port, uint8_t isOutput) {
    uint8_t mask = isOutput? 0xf : 0x0;

    switch(port) {
        case 'A':
        case 'a':
            DDRA &= 0xf0;
            DDRA |= mask;
            break;

        case 'B':
        case 'b':
            DDRB &= 0xf0;
            DDRB |= mask;
            break;

        case 'C':
        case 'c':
            DDRC &= 0xf0;
            DDRC |= mask;
            break;

        case 'D':
        case 'd':
            DDRD &= 0xf0;
            DDRD |= mask;
            break;

        default:
            break;
    }
}

/**
 * @brief			Sets the direction of pins 4 to 7.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			isOutput		Non-zero for output, 0 for input.
 */
void Dio_SetHigherNibbleDirection(uint8_t port, uint8_t isOutput) {
    uint8_t mask = isOutput? 0xf0 : 0x00;

    switch(port) {
        case 'A':
        case 'a':
            DDRA &= 0x0f;
            DDRA |= mask;
            break;

        case 'B':
        case 'b':
            DDRB &= 0x0f;
            DDRB |= mask;
            break;

        case 'C':
        case 'c':
            DDRC &= 0x0f;
            DDRC |= mask;
            break;

        case 'D':
        case 'd':
            DDRD &= 0x0f;
            DDRD |= mask;
            break;

        default:
            break;
    }
}

/**
 * @brief			Reads pins 0 to 3.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @return			The nibble value (0 to 15), or 0 for an invalid port.
 */
uint8_t Dio_ReadLowerNibble(uint8_t port) {
    uint8_t state = 0;
    
    switch(port) {
        
        case 'A':
        case 'a':
        state = (PINA & 0x0f);
        break;
        
        case 'B':
        case 'b':
        state = (PINB & 0x0f);
        break;
        
        case 'C':
        case 'c':
        state = (PINC & 0x0f);
        break;
        
        case 'D':
        case 'd':
        state = (PIND & 0x0f);
        break;
        
        default:
        break;
    }
    
    return state;
}

/**
 * @brief			Reads pins 4 to 7, shifted down to bits 0 to 3.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @return			The nibble value (0 to 15), or 0 for an invalid port.
 */
uint8_t Dio_ReadHigherNibble(uint8_t port) {
    uint8_t state = 0;

    switch(port) {

        case 'A':
        case 'a':
            state = (PINA & 0xf0) >> 4;
            break;

        case 'B':
        case 'b':
            state = (PINB & 0xf0) >> 4;
            break;

        case 'C':
        case 'c':
            state = (PINC & 0xf0) >> 4;
            break;

        case 'D':
        case 'd':
            state = (PIND & 0xf0) >> 4;
            break;

        default:
            break;
    }

    return state;
}


// <<<<<<<<<<<<<<<<<<   Port Specific Functions   >>>>>>>>>>>>>>>>>>

/**
 * @brief			Sets the direction of all eight pins of a port.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			isOutput		Non-zero for output, 0 for input.
 */
void Dio_SetPortDirection(uint8_t port, uint8_t isOutput) {

    switch(port) {

        case 'A':
        case 'a':
            if(isOutput) {
                DDRA = 0xff;
            } else {
                DDRA = 0x00;
            }
            break;

        case 'B':
        case 'b':
            if(isOutput) {
                DDRB = 0xff;
            } else {
                DDRB = 0x00;
            }
            break;

        case 'C':
        case 'c':
            if(isOutput) {
                DDRC = 0xff;
            } else {
                DDRC = 0x00;
            }
            break;

        case 'D':
        case 'd':
            if(isOutput) {
                DDRD = 0xff;
            } else {
                DDRD = 0x00;
            }
            break;

        default:
            break;
    }

}

/**
 * @brief			Enables or disables the internal pull-ups of a whole input port.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			isPullUp		Non-zero enables the pull-ups, 0 disables them.
 */
void Dio_ConnectPortPullUp(uint8_t port, uint8_t isPullUp){
    switch(port) {
        case 'A':
        case 'a':
            if(isPullUp) {
                PORTA = 0xff;
            } else {
                PORTA = 0x00;
            }
            break;

        case 'B':
        case 'b':
            if(isPullUp) {
                PORTB = 0xff;
            } else {
                PORTB = 0x00;
            }
            break;

        case 'C':
        case 'c':
            if(isPullUp) {
                PORTC = 0xff;
            } else {
                PORTC = 0x00;
            }
            break;

        case 'D':
        case 'd':
            if(isPullUp) {
                PORTD = 0xff;
            } else {
                PORTD = 0x00;
            }
            break;

        default:
            break;
    }
}

/**
 * @brief			Writes an 8-bit value to a port.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @param			state			Value to write to the port.
 */
void Dio_WritePort(uint8_t port, uint8_t state) {

    switch(port) {

        case 'A':
        case 'a':
            PORTA = state;
            break;

        case 'B':
        case 'b':
            PORTB = state;
            break;

        case 'C':
        case 'c':
            PORTC = state;
            break;

        case 'D':
        case 'd':
            PORTD = state;
            break;

        default:
            break;
    }
}

/**
 * @brief			Inverts all eight output bits of a port.
 * @param			port			Port letter, 'A' to 'D' (either case).
 */
void Dio_TogglePort(uint8_t port) {

    switch(port) {

        case 'A':
        case 'a':
            PORTA = ~PORTA;
            break;

        case 'B':
        case 'b':
            PORTB = ~PORTB;
            break;

        case 'C':
        case 'c':
           PORTC = ~PORTC;
            break;

        case 'D':
        case 'd':
            PORTD = ~PORTD;
            break;

        default:
            break;
    }
    
}

/**
 * @brief			Reads the logic levels of all eight pins of a port.
 * @param			port			Port letter, 'A' to 'D' (either case).
 * @return			The 8-bit pin value, or 0 for an invalid port.
 */
uint8_t Dio_ReadPort(uint8_t port) {

    uint8_t state = 0;

    switch(port) {

        case 'A':
        case 'a':
            state = PINA;
            break;

        case 'B':
        case 'b':
            state = PINB;
            break;

        case 'C':
        case 'c':
            state = PINC;
            break;

        case 'D':
        case 'd':
            state = PIND;
            break;

        default:
            break;
    }

    return state;

}