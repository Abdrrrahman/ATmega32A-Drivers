/**
 * @file			Port_interface.h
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

#ifndef PORT_INTERFACE_H
#define PORT_INTERFACE_H

// <<<<<<<<<<<<<<<<<<   Interface   >>>>>>>>>>>>>>>>>>
#define PORT_INPUT_DIR                      0
#define PORT_OUTPUT_DIR                     1

#define PORT_FLOATING                       0
#define PORT_INPUT_PULLUP                   1

#define PORT_OUTPUT_LOW                     0
#define PORT_OUTPUT_HIGH                    1

// <<<<<<<<<<<<<<<<<<   Funcitons Prototypes    >>>>>>>>>>>>>>>>>>

void PORT_vInit(void);

#endif