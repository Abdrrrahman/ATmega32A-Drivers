/**
 * @file			EXTI.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			MCAL
 * @module			EXTI
 * @note			Target: ATmega32A
 * @version			0.1
 * @date			2026-12-29
 * @brief			MCAL implementation of the AVR external interrupt driver for INT0 to INT2,
 *                  covering sense and nesting modes, enable/disable, flags and callbacks.
 */
#include "EXTI_cfg.h"
#include "../../LIB/std_macros.h"
#include <avr/interrupt.h>
#include <avr/io.h>

// Arrays to hold the configurations of the Pre-Build and may be overriden in Post Build
/**
 * @brief			Callbacks and nesting modes for INT0 to INT2, indexed 0 to 2.
 */
static void (* volatile EXTI_CallBack[3])(void) = { NULL, NULL, NULL};
static volatile uint8_t EXTI_NestingStates[3] = { EXTI0_NESTING, EXTI1_NESTING, EXTI2_NESTING};

//  Private Line Validation Helper
/**
 * @brief			Checks whether a value is a valid external interrupt line.
 * @param			Copy_u8Line		Line to check.
 * @return			OK if the line is valid, otherwise NOK.
 */
static uint8_t EXTI_u8IsValidLine(uint8_t Copy_u8Line)
{
    if (Copy_u8Line == EXTI0_LINE || Copy_u8Line == EXTI1_LINE || Copy_u8Line == EXTI2_LINE) {
            return OK;
    }
    return NOK;
}

//  Pre-Build Initializaiton
/**
 * @brief			Applies the pre-build sense modes to all three lines.
 * @note			Does not enable any interrupt.
 */
void EXTI_Init(void)
{
    //  Initiallizing INT0 with Pre-Build Configurations 
    EXTI_u8SetSenseMode(EXTI0_LINE, EXTI0_SENSE_MODE);
    
    //  Initiallizing INT1 with Pre-Build Configurations
    EXTI_u8SetSenseMode(EXTI1_LINE, EXTI1_SENSE_MODE);
    
    //  Initiallizing INT2 with Pre-Build Congigurations
    EXTI_u8SetSenseMode(EXTI2_LINE, EXTI2_SENSE_MODE);
}

//  Post-Build Configuration
/**
 * @brief			Sets the trigger condition of a line.
 * @param			Copy_u8Line			EXTI0_LINE, EXTI1_LINE or EXTI2_LINE.
 * @param			Copy_u8SenseMode	Trigger mode; INT2 supports only falling or rising edge.
 * @return			OK on success, NOK for an invalid line or mode.
 */
uint8_t EXTI_u8SetSenseMode(uint8_t Copy_u8Line, uint8_t Copy_u8SenseMode)
{
    uint8_t returnState = OK;

    switch(Copy_u8Line) {

        case EXTI0_LINE:

            switch (Copy_u8SenseMode)
            {
                case EXTI_LOW_LEVEL:
                    CLR_BIT(MCUCR, ISC00);
                    CLR_BIT(MCUCR, ISC01);
                    break;
                case EXTI_ON_CHANGE:
                    SET_BIT(MCUCR, ISC00);
                    CLR_BIT(MCUCR, ISC01);
                    break;
                case EXTI_FALLING_EDGE:
                    CLR_BIT(MCUCR, ISC00);
                    SET_BIT(MCUCR, ISC01);
                    break;
                case EXTI_RISING_EDGE:
                    SET_BIT(MCUCR, ISC00);
                    SET_BIT(MCUCR, ISC01);
                    break;
                default:
                    returnState = NOK;
                    break;
            }
            break;

        case EXTI1_LINE:
            switch (Copy_u8SenseMode)
            {
                case EXTI_LOW_LEVEL:
                    CLR_BIT(MCUCR, ISC10);
                    CLR_BIT(MCUCR, ISC11);
                    break;
                case EXTI_ON_CHANGE:
                    SET_BIT(MCUCR, ISC10);
                    CLR_BIT(MCUCR, ISC11);
                    break;
                case EXTI_FALLING_EDGE:
                    CLR_BIT(MCUCR, ISC10);
                    SET_BIT(MCUCR, ISC11);
                    break;
                case EXTI_RISING_EDGE:
                    SET_BIT(MCUCR, ISC10);
                    SET_BIT(MCUCR, ISC11);
                    break;
                default:
                    returnState = NOK;
                    break;
            }
            break;

        case EXTI2_LINE:
            switch (Copy_u8SenseMode)
            {
                case EXTI_FALLING_EDGE:
                    CLR_BIT(MCUCSR, ISC2);
                    break;
                case EXTI_RISING_EDGE:
                    SET_BIT(MCUCSR, ISC2);
                    break;
                default:
                    returnState = NOK;
                    break;
            }
            break;   
        default:
            returnState = NOK;
            break;
    }

    return returnState;
}

/**
 * @brief			Enables or disables interrupt nesting for a line.
 * @param			Copy_u8Line			EXTI0_LINE, EXTI1_LINE or EXTI2_LINE.
 * @param			Copy_u8NestingMode	EXTI_NESTING_ENABLED or EXTI_NESTING_DISABLED.
 * @return			OK on success, NOK for an invalid line or mode.
 */
uint8_t EXTI_u8SetNestingMode(uint8_t Copy_u8Line, uint8_t Copy_u8NestingMode)
{
    uint8_t returnState = OK;

    if(Copy_u8NestingMode != EXTI_NESTING_DISABLED && Copy_u8NestingMode != EXTI_NESTING_ENABLED) {
        returnState = NOK;
    }

    if(returnState == OK) {
        switch (Copy_u8Line)
        {
            case EXTI0_LINE:
                EXTI_NestingStates[0] = Copy_u8NestingMode;
                break;
            
            case EXTI1_LINE:
                EXTI_NestingStates[1] = Copy_u8NestingMode;
                break;
    
            case EXTI2_LINE:
                EXTI_NestingStates[2] = Copy_u8NestingMode;
                break;
    
            default:
                returnState = NOK;
                break;
        }
    }

    return returnState;
}

//  Enabling and Disabling a specific Interrupt Source
/**
 * @brief			Enables the external interrupt of a line.
 * @param			Copy_u8Line		EXTI0_LINE, EXTI1_LINE or EXTI2_LINE.
 * @return			OK on success, NOK for an invalid line.
 * @note			Global interrupts must also be enabled.
 */
uint8_t EXTI_u8EnableInterrupt(uint8_t Copy_u8Line)
{    
    if(EXTI_u8IsValidLine(Copy_u8Line) == NOK) {
        return NOK;
    }

    SET_BIT(GICR, Copy_u8Line);

    return OK;
}

/**
 * @brief			Disables the external interrupt of a line.
 * @param			Copy_u8Line		EXTI0_LINE, EXTI1_LINE or EXTI2_LINE.
 * @return			OK on success, NOK for an invalid line.
 */
uint8_t EXTI_u8DisableInterrupt(uint8_t Copy_u8Line)
{
    if(EXTI_u8IsValidLine(Copy_u8Line) == NOK) {
        return NOK;
    }

    CLR_BIT(GICR, Copy_u8Line);

    return OK;
}

//  Accessing the flag of a specific Interrupt Source
/**
 * @brief			Clears the pending flag of a line.
 * @param			Copy_u8Line		EXTI0_LINE, EXTI1_LINE or EXTI2_LINE.
 * @return			OK on success, NOK for an invalid line.
 */
uint8_t EXTI_u8ClearFlag(uint8_t Copy_u8Line)
{
    if (EXTI_u8IsValidLine(Copy_u8Line) == NOK) {
        return NOK;
    }

    // W1C (Writing zeros save, Writing ones erase)
    GIFR = (1 << Copy_u8Line);

    return OK;
}

/**
 * @brief			Reads the pending flag of a line.
 * @param			Copy_u8Line			EXTI0_LINE, EXTI1_LINE or EXTI2_LINE.
 * @param			Copy_pu8FlagState	Output for the result of READ_BIT on the flag.
 * @return			OK on success, NOK for an invalid line or NULL pointer.
 */
uint8_t EXTI_u8GetFlag(uint8_t Copy_u8Line, uint8_t *Copy_pu8FlagState)
{
    if ((EXTI_u8IsValidLine(Copy_u8Line) == NOK) || Copy_pu8FlagState == NULL) {
        return NOK;
    }

    *Copy_pu8FlagState = READ_BIT(GIFR, Copy_u8Line);

    return OK;
}

//  Registering a specific callback function to a specific Interrupt Source
/**
 * @brief			Registers the function called by a line's ISR.
 * @param			Copy_u8Line			EXTI0_LINE, EXTI1_LINE or EXTI2_LINE.
 * @param			Copy_pvCallback		Function to call; must not be NULL.
 * @return			OK on success, NOK for an invalid line or NULL callback.
 * @note			The pointer update is not atomic; disable the interrupt while calling.
 */
uint8_t EXTI_u8SetCallBack(uint8_t Copy_u8Line, void (*Copy_pvCallback)(void))
{
    if(EXTI_u8IsValidLine(Copy_u8Line) == NOK || Copy_pvCallback == NULL) {
        return NOK;
    }

    if(Copy_u8Line == EXTI0_LINE) {
        EXTI_CallBack[0] = Copy_pvCallback;
    }
    else if(Copy_u8Line == EXTI1_LINE) {
        EXTI_CallBack[1] = Copy_pvCallback;
    } 
    else if(Copy_u8Line == EXTI2_LINE) {
        EXTI_CallBack[2] = Copy_pvCallback;
    }

    return OK;

    /*
        When using this function on an 8-Bit MCU state that you need to disable interrupts before calling it
        as in 8-bit MCUs like AVR, a 16-bit pointer is read and written in two instructions, so it is not atomic.
        If an interrupt fires halfway through updating a callback, the ISR could see half the old address 
        and half the new one. 

        The safe approach is to briefly disable global interrupts, or at least that EXTI line, while setting the callback.
    */ 
}

// <<<<<<<<<<<<<<<<<<   Interrupt Service Routines   >>>>>>>>>>>>>>>>>>

/**
 * @brief			INT0 handler; runs the registered callback.
 *                  With nesting enabled, all three lines are masked while other
 *                  interrupts are allowed.
 */
ISR(INT0_vect) {
    uint8_t saved = 0;

    if(EXTI_NestingStates[0] == EXTI_NESTING_ENABLED) {
        // Saving the state of self and lower priority interrupts
        saved = GICR & ((1 << EXTI0_LINE) | (1 << EXTI1_LINE) | (1 << EXTI2_LINE));

        // Disabling self interrupts
        CLR_BIT(GICR, EXTI0_LINE);

        // Disabling the interrupts that has lower priority (Both of them)
        CLR_BIT(GICR, EXTI1_LINE);
        CLR_BIT(GICR, EXTI2_LINE);

        // Enabling the I-Bit to enable interrupts again
        sei();
    }

    if(EXTI_CallBack[0] != NULL) {
        EXTI_CallBack[0]();
    }

    // Disabling the I-Bit while restoring
    cli();

    // Re-enabling only what was enabled before
    GICR |= saved;
}

/**
 * @brief			INT1 handler; runs the registered callback.
 *                  With nesting enabled, INT1 and INT2 are masked, so INT0 can preempt.
 */
ISR(INT1_vect) {
    uint8_t saved = 0;

    if(EXTI_NestingStates[1] == EXTI_NESTING_ENABLED) {
        // Saving the state of self and lower priority interrupts
        saved = GICR & ((1 << EXTI1_LINE) | (1 << EXTI2_LINE));

        // Disabling self interrupts
        CLR_BIT(GICR, EXTI1_LINE);

        // Disabling the interrupts that has lower priority (INT2)
        CLR_BIT(GICR, EXTI2_LINE);

        // Enabling the I-Bit to enable interrupts again
        sei();
    }

    if(EXTI_CallBack[1] != NULL) {
        EXTI_CallBack[1]();
    }

    // Disabling the I-Bit while restoring
    cli();

    // Re-enabling only what was enabled before
    GICR |= saved;
}

/**
 * @brief			INT2 handler; runs the registered callback.
 *                  With nesting enabled, INT2 is masked, so INT0 and INT1 can preempt.
 */
ISR(INT2_vect) {
    uint8_t saved = 0;

    if(EXTI_NestingStates[2] == EXTI_NESTING_ENABLED) {
        // Saving the state of self interrupt
        saved = GICR & (1 << EXTI2_LINE);

        // Disabling self interrupts
        CLR_BIT(GICR, EXTI2_LINE);

        // Disabling the interrupts that has lower priority (none)

        // Enabling the I-Bit to enable interrupts again
        sei();
    }

    if(EXTI_CallBack[2] != NULL) {
        EXTI_CallBack[2]();
    }

    // Disabling the I-Bit while restoring
    cli();

    // Re-enabling only what was enabled before
    GICR |= saved;
}