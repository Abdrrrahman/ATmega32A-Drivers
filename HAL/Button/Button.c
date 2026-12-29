/**
 * @file	          Button.c
 * @author			    Abdrahman Ezzat
 * @see				      https://github.com/abdrrrahman
 * @layer	          HAL
 * @module          Button
 * @version         0.1
 * @date	          2026-10-27
 * @brief	          HAL implementation for a push-button driver, covering pin initialization and
 *                  active-high/active-low reads with and without debouncing.
 */

#include "../../MCAL/DIO/DIO.h"
#include "Button.h"


/**
 * @brief			      Configures a pin as a button input, optionally with its pull-up.
 * @param			      port	          Port of the button pin.
 * @param			      pinNum	        Pin number within the port.
 * @param			      isPullUp        Non-zero connects the internal pull-up.
 */
void Button_Init(uint8_t port, uint8_t pinNum, uint8_t isPullUp) {
  DIO_SetPinDirection(port, pinNum, DIO_LOW);
  if(isPullUp) {
    DIO_ConnectPinPullUp(port, pinNum, isPullUp);
  }
}

/**
 * @brief			      Reads an active-high button once, without debouncing.
 * @param			      port	          Port of the button pin.
 * @param			      pinNum	        Pin number within the port.
 * @return		      IS_PRESSED if the pin is high, otherwise IS_RELEASED.
 */
uint8_t Button_ReadActiveHighBounce(uint8_t port, uint8_t pinNum) {
  uint8_t state = IS_RELEASED;

  if(DIO_ReadPin(port, pinNum))
  {
    state = IS_PRESSED;
  }

  return state;
}

/**
 * @brief			      Reads an active-low button once, without debouncing.
 * @param			      port	          Port of the button pin.
 * @param			      pinNum	        Pin number within the port.
 * @return		      IS_PRESSED if the pin is low, otherwise IS_RELEASED.
 */
uint8_t Button_ReadActiveLowBounce(uint8_t port, uint8_t pinNum) {
  uint8_t state = IS_RELEASED;

  if(!DIO_ReadPin(port, pinNum))
  {
    state = IS_PRESSED;
  }

  return state;
}

/**
 * @brief			  Reads an active-high button, confirming a press after 40 ms.
 * @param			  port	              Port of the button pin.
 * @param			  pinNum	            Pin number within the port.
 * @return		  IS_PRESSED if the pin is high in both samples, otherwise IS_RELEASED.
 * @note			  Blocks for 40 ms when the first sample is high.
 */
uint8_t Button_ReadActiveHighDebounce(uint8_t port, uint8_t pinNum) {
  uint8_t state = IS_RELEASED;

  if(DIO_ReadPin(port, pinNum))
  {
    _delay_ms(40); // Wait till debounce go.

    if(DIO_ReadPin(port, pinNum))
    {
      state = IS_PRESSED;
    }
  }

  return state;
}

/**
 * @brief			  Reads an active-low button, confirming a press after 40 ms.
 * @param			  port	              Port of the button pin.
 * @param			  pinNum	            Pin number within the port.
 * @return		  IS_PRESSED if the pin is low in both samples, otherwise IS_RELEASED.
 * @note			  Blocks for 40 ms when the first sample is low.
 */
uint8_t Button_ReadActiveLowDebounce(uint8_t port, uint8_t pinNum) {
  uint8_t state = IS_RELEASED;

  if(!DIO_ReadPin(port, pinNum))
  {
    _delay_ms(40); // Wait till debounce go.

    if(!DIO_ReadPin(port, pinNum))
    {
      state = IS_PRESSED;
    }
  }

  return state;
}