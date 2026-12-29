/**
 * @file			Port_private.h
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

#ifndef PORT_PRIVATE_H
#define PORT_PRIVATE_H

#include "Port_cfg.h"

// <<<<<<<<<<<<<<<<<<   Private Macros (Used in PORT.c Only)    >>>>>>>>>>>>>>>>>>

// <<<<<<<<<<<<<<<<<<   Private Helper  >>>>>>>>>>>>>>>>>>
#define PORT_BUILD_MASK(bit7, bit6, bit5, bit4, bit3, bit2, bit1, bit0)                 ( (uint8_t) ( (bit7) << 7 ) | \
                                                                                        ( (bit6) << 6 ) | \
                                                                                        ( (bit5) << 5 ) | \
                                                                                        ( (bit4) << 4 ) | \
                                                                                        ( (bit3) << 3 ) | \
                                                                                        ( (bit2) << 2 ) | \
                                                                                        ( (bit1) << 1 ) | \
                                                                                        ( (bit0) << 0 ) )

// <<<<<<<<<<<<<<<<<<   Direction Registers Masks   >>>>>>>>>>>>>>>>>>
#define PORT_A_DIR_MASK                 PORT_BUILD_MASK(PORT_PA7_DIR, PORT_PA6_DIR, PORT_PA5_DIR, PORT_PA4_DIR, PORT_PA3_DIR, \
                                                        PORT_PA2_DIR, PORT_PA1_DIR, PORT_PA0_DIR)

#define PORT_B_DIR_MASK                 PORT_BUILD_MASK(PORT_PB7_DIR, PORT_PB6_DIR, PORT_PB5_DIR, PORT_PB4_DIR, PORT_PB3_DIR, \
                                                        PORT_PB2_DIR, PORT_PB1_DIR, PORT_PB0_DIR)

#define PORT_C_DIR_MASK                 PORT_BUILD_MASK(PORT_PC7_DIR, PORT_PC6_DIR, PORT_PC5_DIR, PORT_PC4_DIR, PORT_PC3_DIR, \
                                                        PORT_PC2_DIR, PORT_PC1_DIR, PORT_PC0_DIR)

#define PORT_D_DIR_MASK                 PORT_BUILD_MASK(PORT_PD7_DIR, PORT_PD6_DIR, PORT_PD5_DIR, PORT_PD4_DIR, PORT_PD3_DIR, \
                                                        PORT_PD2_DIR, PORT_PD1_DIR, PORT_PD0_DIR)


// <<<<<<<<<<<<<<<<<<   Initial Value Registers Mask    >>>>>>>>>>>>>>>>>>
#define PORT_A_INITIAL_VAL_MASK         PORT_BUILD_MASK(PORT_PA7_INITIAL_VAL, PORT_PA6_INITIAL_VAL, PORT_PA5_INITIAL_VAL, \
                                                        PORT_PA4_INITIAL_VAL, PORT_PA3_INITIAL_VAL, PORT_PA2_INITIAL_VAL, \
                                                        PORT_PA1_INITIAL_VAL, PORT_PA0_INITIAL_VAL)

#define PORT_B_INITIAL_VAL_MASK         PORT_BUILD_MASK(PORT_PB7_INITIAL_VAL, PORT_PB6_INITIAL_VAL, PORT_PB5_INITIAL_VAL, \
                                                        PORT_PB4_INITIAL_VAL, PORT_PB3_INITIAL_VAL, PORT_PB2_INITIAL_VAL, \
                                                        PORT_PB1_INITIAL_VAL, PORT_PB0_INITIAL_VAL)

#define PORT_C_INITIAL_VAL_MASK         PORT_BUILD_MASK(PORT_PC7_INITIAL_VAL, PORT_PC6_INITIAL_VAL, PORT_PC5_INITIAL_VAL, \
                                                        PORT_PC4_INITIAL_VAL, PORT_PC3_INITIAL_VAL, PORT_PC2_INITIAL_VAL, \
                                                        PORT_PC1_INITIAL_VAL, PORT_PC0_INITIAL_VAL)
                                                    
#define PORT_D_INITIAL_VAL_MASK         PORT_BUILD_MASK(PORT_PD7_INITIAL_VAL, PORT_PD6_INITIAL_VAL, PORT_PD5_INITIAL_VAL, \
                                                        PORT_PD4_INITIAL_VAL, PORT_PD3_INITIAL_VAL, PORT_PD2_INITIAL_VAL, \
                                                        PORT_PD1_INITIAL_VAL, PORT_PD0_INITIAL_VAL)

#endif