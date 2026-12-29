/**
 * @file			Port.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			MCAL
 * @module			Port
 * @note			Target: ATmega32A
 * @note			Not Finished Yet
 * @version			0.1
 * @date			2026-10-27
 * @brief			
 */

#include "Port_cfg.h"
#include "Port_private.h"
#include <avr/io.h>

void PORT_vInit(void) 
{
    /*
        The data registers are written BEFORE the direction registers, so that an OUTPUT pin that is
        configured HIGH never glitches LOW while it is switched to output (PORTx resets to 0),
        and an INPUT pin gets its pull-up at the same moment it becomes an input.
    */

    //  Initializing PORT A with Pre-Build Configurations
    PORTA = PORT_A_INITIAL_VAL_MASK;
    DDRA = PORT_A_DIR_MASK;

    //  Initializing PORT B with Pre-Build Configurations
    PORTB = PORT_B_INITIAL_VAL_MASK;
    DDRB = PORT_B_DIR_MASK;

    //  Initializing PORT C with Pre-Build Configurations
    PORTC = PORT_C_INITIAL_VAL_MASK;
    DDRC = PORT_C_DIR_MASK;

    //  Initializing PORT D with Pre-Build Configurations
    PORTD = PORT_D_INITIAL_VAL_MASK;
    DDRD = PORT_D_DIR_MASK;
}