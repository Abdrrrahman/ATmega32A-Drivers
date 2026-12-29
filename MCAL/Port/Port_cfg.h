/**
 * @file			Port_cfg.h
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

#ifndef PORT_CFG_H
#define PORT_CFG_H

#include "Port_interface.h"

// <<<<<<<<<<<<<<<<<<   Private Validation Helper   >>>>>>>>>>>>>>>>>>
#define PORT_IS_VALID_BIT(x) ((x) == 0 || (x) == 1)

// <<<<<<<<<<<<<<<<<<   Pre-Build Configuration   >>>>>>>>>>>>>>>>>>

/*
    Pre-Build Direction Options for Port A Pins:
        - PORT_INPUT_DIR
        - PORT_OUTPUT_DIR
*/
#define PORT_PA0_DIR                PORT_INPUT_DIR
#define PORT_PA1_DIR                PORT_INPUT_DIR
#define PORT_PA2_DIR                PORT_INPUT_DIR
#define PORT_PA3_DIR                PORT_INPUT_DIR
#define PORT_PA4_DIR                PORT_INPUT_DIR
#define PORT_PA5_DIR                PORT_INPUT_DIR
#define PORT_PA6_DIR                PORT_INPUT_DIR
#define PORT_PA7_DIR                PORT_INPUT_DIR

#if !PORT_IS_VALID_BIT(PORT_PA0_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PA1_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PA2_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PA3_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PA4_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PA5_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PA6_DIR) || !PORT_IS_VALID_BIT(PORT_PA7_DIR)
    #error "Invalid PORT A Pins Direction"
#endif

/*
    Pre-Build Direction Options for Port B Pins:
        - PORT_INPUT_DIR
        - PORT_OUTPUT_DIR
*/
#define PORT_PB0_DIR                PORT_INPUT_DIR
#define PORT_PB1_DIR                PORT_INPUT_DIR
#define PORT_PB2_DIR                PORT_INPUT_DIR
#define PORT_PB3_DIR                PORT_INPUT_DIR
#define PORT_PB4_DIR                PORT_INPUT_DIR
#define PORT_PB5_DIR                PORT_INPUT_DIR
#define PORT_PB6_DIR                PORT_INPUT_DIR
#define PORT_PB7_DIR                PORT_INPUT_DIR

#if !PORT_IS_VALID_BIT(PORT_PB0_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PB1_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PB2_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PB3_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PB4_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PB5_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PB6_DIR) || !PORT_IS_VALID_BIT(PORT_PB7_DIR)
    #error "Invalid PORT B Pins Direction"
#endif

/*
    Pre-Build Direction Options for Port C Pins:
        - PORT_INPUT_DIR
        - PORT_OUTPUT_DIR

    Note: 
        PC2..PC5 are shared with JTAG. 
        If the JTAGEN fuse is programmed, the JTAG function overrides the settings of these pins.
*/
#define PORT_PC0_DIR                PORT_INPUT_DIR
#define PORT_PC1_DIR                PORT_INPUT_DIR
#define PORT_PC2_DIR                PORT_INPUT_DIR
#define PORT_PC3_DIR                PORT_INPUT_DIR
#define PORT_PC4_DIR                PORT_INPUT_DIR
#define PORT_PC5_DIR                PORT_INPUT_DIR
#define PORT_PC6_DIR                PORT_INPUT_DIR
#define PORT_PC7_DIR                PORT_INPUT_DIR

#if !PORT_IS_VALID_BIT(PORT_PC0_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PC1_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PC2_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PC3_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PC4_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PC5_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PC6_DIR) || !PORT_IS_VALID_BIT(PORT_PC7_DIR)
    #error "Invalid PORT C Pins Direction"
#endif

/*
    Pre-Build Direction Options for Port D Pins:
        - PORT_INPUT_DIR
        - PORT_OUTPUT_DIR
*/
#define PORT_PD0_DIR                PORT_INPUT_DIR
#define PORT_PD1_DIR                PORT_INPUT_DIR
#define PORT_PD2_DIR                PORT_INPUT_DIR
#define PORT_PD3_DIR                PORT_INPUT_DIR
#define PORT_PD4_DIR                PORT_INPUT_DIR
#define PORT_PD5_DIR                PORT_INPUT_DIR
#define PORT_PD6_DIR                PORT_INPUT_DIR
#define PORT_PD7_DIR                PORT_INPUT_DIR

#if !PORT_IS_VALID_BIT(PORT_PD0_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PD1_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PD2_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PD3_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PD4_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PD5_DIR) || \
    !PORT_IS_VALID_BIT(PORT_PD6_DIR) || !PORT_IS_VALID_BIT(PORT_PD7_DIR)
    #error "Invalid PORT D Pins Direction"
#endif


// ---------------------------------------

/*
    Pre-Build Initial Value Options for Port A Pins:
        - PORT_FLOATING
        - PORT_INPUT_PULLUP
*/
#define PORT_PA0_INITIAL_VAL        PORT_FLOATING
#define PORT_PA1_INITIAL_VAL        PORT_FLOATING
#define PORT_PA2_INITIAL_VAL        PORT_FLOATING
#define PORT_PA3_INITIAL_VAL        PORT_FLOATING
#define PORT_PA4_INITIAL_VAL        PORT_FLOATING
#define PORT_PA5_INITIAL_VAL        PORT_FLOATING
#define PORT_PA6_INITIAL_VAL        PORT_FLOATING
#define PORT_PA7_INITIAL_VAL        PORT_FLOATING

#if !PORT_IS_VALID_BIT(PORT_PA0_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PA1_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PA2_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PA3_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PA4_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PA5_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PA6_INITIAL_VAL) || !PORT_IS_VALID_BIT(PORT_PA7_INITIAL_VAL)
    #error "Invalid PORT A Initial Value"
#endif

/*
    Pre-Build Initial Value Options for Port B Pins:
        - PORT_FLOATING
        - PORT_INPUT_PULLUP
*/
#define PORT_PB0_INITIAL_VAL        PORT_FLOATING
#define PORT_PB1_INITIAL_VAL        PORT_FLOATING
#define PORT_PB2_INITIAL_VAL        PORT_FLOATING
#define PORT_PB3_INITIAL_VAL        PORT_FLOATING
#define PORT_PB4_INITIAL_VAL        PORT_FLOATING
#define PORT_PB5_INITIAL_VAL        PORT_FLOATING
#define PORT_PB6_INITIAL_VAL        PORT_FLOATING
#define PORT_PB7_INITIAL_VAL        PORT_FLOATING

#if !PORT_IS_VALID_BIT(PORT_PB0_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PB1_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PB2_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PB3_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PB4_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PB5_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PB6_INITIAL_VAL) || !PORT_IS_VALID_BIT(PORT_PB7_INITIAL_VAL)
    #error "Invalid PORT B Initial Value"
#endif

/*
    Pre-Build Initial Value Options for Port C Pins:
        - PORT_FLOATING
        - PORT_INPUT_PULLUP

    Note: 
        PC2..PC5 are shared with JTAG. 
        If the JTAGEN fuse is programmed, the JTAG function overrides the settings of these pins.
*/
#define PORT_PC0_INITIAL_VAL        PORT_FLOATING
#define PORT_PC1_INITIAL_VAL        PORT_FLOATING
#define PORT_PC2_INITIAL_VAL        PORT_FLOATING
#define PORT_PC3_INITIAL_VAL        PORT_FLOATING
#define PORT_PC4_INITIAL_VAL        PORT_FLOATING
#define PORT_PC5_INITIAL_VAL        PORT_FLOATING
#define PORT_PC6_INITIAL_VAL        PORT_FLOATING
#define PORT_PC7_INITIAL_VAL        PORT_FLOATING

#if !PORT_IS_VALID_BIT(PORT_PC0_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PC1_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PC2_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PC3_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PC4_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PC5_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PC6_INITIAL_VAL) || !PORT_IS_VALID_BIT(PORT_PC7_INITIAL_VAL)
    #error "Invalid PORT C Initial Value"
#endif

#define PORT_PD0_INITIAL_VAL        PORT_FLOATING
#define PORT_PD1_INITIAL_VAL        PORT_FLOATING
#define PORT_PD2_INITIAL_VAL        PORT_FLOATING
#define PORT_PD3_INITIAL_VAL        PORT_FLOATING
#define PORT_PD4_INITIAL_VAL        PORT_FLOATING
#define PORT_PD5_INITIAL_VAL        PORT_FLOATING
#define PORT_PD6_INITIAL_VAL        PORT_FLOATING
#define PORT_PD7_INITIAL_VAL        PORT_FLOATING

/*
    Pre-Build Initial Value Options for Port D Pins:
        - PORT_FLOATING
        - PORT_INPUT_PULLUP
*/
#if !PORT_IS_VALID_BIT(PORT_PD0_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PD1_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PD2_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PD3_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PD4_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PD5_INITIAL_VAL) || \
    !PORT_IS_VALID_BIT(PORT_PD6_INITIAL_VAL) || !PORT_IS_VALID_BIT(PORT_PD7_INITIAL_VAL)
    #error "Invalid PORT D Initial Value"
#endif

#endif