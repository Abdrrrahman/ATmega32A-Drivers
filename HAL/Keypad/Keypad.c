/**
 * @file            Keypad.c
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer           HAL
 * @module          Keypad
 * @version         0.1
 * @date            2026-12-28
 * @brief           HAL implementation for a matrix keypad driver, providing active-low row scanning,
 *                  GPIO/pull-up initialization, blocking debounced key capture,
 *                  and non-blocking edge-triggered reads.
 */

#ifndef F_CPU
    #error "F_CPU is not defined, set it in the build settings"
#endif
#include <util/delay.h>
#include "../../MCAL/DIO/DIO.h"

#include "Keypad_cfg.h"

static const uint8_t Keypad_Keys[KEYPAD_ROWS_NUM][KEYPAD_COLS_NUM] = KEYPAD_KEYS;

/**
 * @brief       Scans the keypad matrix once by driving one row low at a time.
 * @return      The first pressed key, or KEYPAD_NO_KEY if none is pressed.
 */
static uint8_t Keypad_u8Scan(void)
{
    uint8_t key = KEYPAD_NO_KEY;

    for(uint8_t row = KEYPAD_ROWS_FIRST_PIN; row < KEYPAD_ROWS_FIRST_PIN + KEYPAD_ROWS_NUM && key == KEYPAD_NO_KEY; row++)
    {
        DIO_WritePin(KEYPAD_ROWS_PORT, row, DIO_LOW);
        _delay_us(5);

        for(uint8_t col = KEYPAD_COLS_FIRST_PIN; col < KEYPAD_COLS_FIRST_PIN + KEYPAD_COLS_NUM; col++)
        {
            if(DIO_ReadPin(KEYPAD_COLS_PORT, col) == DIO_LOW)
            {
                key = Keypad_Keys[row - KEYPAD_ROWS_FIRST_PIN][col - KEYPAD_COLS_FIRST_PIN];
                break;
            }
        }
        DIO_WritePin(KEYPAD_ROWS_PORT, row, DIO_HIGH);
    }

    return key;
}

/**
 * @brief       Configures the row pins as outputs driven high and the column pins
 *              as inputs with pull-ups.
 *              Must be called before reading keys.
 */
void Keypad_vInit(void)
{
    for(uint8_t row = KEYPAD_ROWS_FIRST_PIN; row < KEYPAD_ROWS_FIRST_PIN + KEYPAD_ROWS_NUM; row++)
    {
        DIO_SetPinDirection(KEYPAD_ROWS_PORT, row, DIO_OUTPUT);
        DIO_WritePin(KEYPAD_ROWS_PORT, row, DIO_HIGH);
    }

    for(uint8_t col = KEYPAD_COLS_FIRST_PIN; col < KEYPAD_COLS_FIRST_PIN + KEYPAD_COLS_NUM; col++)
    {
        DIO_SetPinDirection(KEYPAD_COLS_PORT, col, DIO_INPUT);
        DIO_ConnectPinPullUp(KEYPAD_COLS_PORT, col, 1);
    }
}

/**
 * @brief   Waits for a debounced key press and its release.
 * @return  The pressed key.
 * @note    Blocking: does not return until a key is pressed and released.
 */
uint8_t Keypad_u8WaitKey(void)
{
    uint8_t key = KEYPAD_NO_KEY;
 
    /* Wait for a stable press */
    while(key == KEYPAD_NO_KEY || key != Keypad_u8Scan())
    {
        key = Keypad_u8Scan();
        _delay_ms(20);
    }
 
    /* Wait for the release */
    while(Keypad_u8Scan() != KEYPAD_NO_KEY)
    {
        _delay_ms(20);
    }
    _delay_ms(20);  /* let the release bounce settle */
 
    return key;
}

/**
 * @brief       Scans once and reports each new key press a single time, without waiting.
 * @return      The newly pressed key, or KEYPAD_NO_KEY if there is no new press.
 * @note        Debouncing compares two consecutive calls, so call it periodically
 *              (for example every 10 to 20 ms).
 */
uint8_t Keypad_u8GetKey(void)
{
    static uint8_t last_key = KEYPAD_NO_KEY;
    static uint8_t last_stable_key = KEYPAD_NO_KEY;

    uint8_t ret_key = KEYPAD_NO_KEY;
    uint8_t now_key = Keypad_u8Scan();

    if (now_key == KEYPAD_NO_KEY)
    {
        last_stable_key = KEYPAD_NO_KEY;
    }
    else if (now_key == last_key && now_key != last_stable_key)
    {
        ret_key = last_stable_key = now_key;
    }

    last_key = now_key;
    return ret_key;
}