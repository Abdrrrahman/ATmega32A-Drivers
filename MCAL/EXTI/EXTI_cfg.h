/**
 * @file			EXTI_cfg.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			MCAL
 * @module			EXTI
 * @note			Target: ATmega32A
 * @version			0.1
 * @date			2026-10-27
 * @brief			Pre-build configuration of the EXTI driver, selecting the sense mode
 *                  and nesting option for INT0 to INT2 with compile-time validation.
 */

#ifndef EXTI_CFG_H
#define EXTI_CFG_H

#include "EXTI_interface.h"

// <<<<<<<<<<<<<<<<<<   Pre-Build Configuration   >>>>>>>>>>>>>>>>>>

/*
    Pre-Build Sense Mode Options for INT0:
        - EXTI_FALLING_EDGE
        - EXTI_RISING_EDGE
        - EXTI_LOW_LEVEL
        - EXTI_ON_CHANGE
*/
#define EXTI0_SENSE_MODE        EXTI_RISING_EDGE
#if (EXTI0_SENSE_MODE > EXTI_RISING_EDGE) || (EXTI0_SENSE_MODE < EXTI_LOW_LEVEL)
    #error "Invalid INT0 Sense Mode"
#endif

/*
    Pre-Build Sense Mode Options for INT1:
        - EXTI_FALLING_EDGE
        - EXTI_RISING_EDGE
        - EXTI_LOW_LEVEL
        - EXTI_ON_CHANGE
*/
#define EXTI1_SENSE_MODE        EXTI_RISING_EDGE
#if (EXTI1_SENSE_MODE > EXTI_RISING_EDGE) || (EXTI1_SENSE_MODE < EXTI_LOW_LEVEL)
    #error "Invalid INT1 Sense Mode"
#endif

/*
    Pre-Build Sense Mode Options for INT2:
        - EXTI_FALLING_EDGE
        - EXTI_RISING_EDGE
*/
#define EXTI2_SENSE_MODE        EXTI_RISING_EDGE
#if (EXTI2_SENSE_MODE != EXTI_FALLING_EDGE) && (EXTI2_SENSE_MODE != EXTI_RISING_EDGE)
    #error "Invalid INT2 Sense Mode"
#endif

/*
    Pre-Build Nesting Options for INT0:
        - EXTI_NESTING_DISABLED
        - EXTI_NESTING_ENABLED
*/
#define EXTI0_NESTING           EXTI_NESTING_DISABLED
#if (EXTI0_NESTING != EXTI_NESTING_DISABLED) && (EXTI0_NESTING != EXTI_NESTING_ENABLED)
    #error "Invalid INT0 Nesting Mode"
#endif

/*
    Pre-Build Nesting Options for INT1:
        - EXTI_NESTING_DISABLED
        - EXTI_NESTING_ENABLED
*/
#define EXTI1_NESTING           EXTI_NESTING_DISABLED
#if (EXTI1_NESTING != EXTI_NESTING_DISABLED) && (EXTI1_NESTING != EXTI_NESTING_ENABLED)
    #error "Invalid INT1 Nesting Mode"
#endif

/*
    Pre-Build Nesting Options for INT2:
        - EXTI_NESTING_DISABLED
        - EXTI_NESTING_ENABLED
*/
#define EXTI2_NESTING           EXTI_NESTING_DISABLED
#if (EXTI2_NESTING != EXTI_NESTING_DISABLED) && (EXTI2_NESTING != EXTI_NESTING_ENABLED)
    #error "Invalid INT2 Nesting Mode"
#endif

#endif