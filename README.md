# ATmega32A Drivers

A layered set of bare-metal C drivers for the ATmega32A, built on avr-libc.

## Architecture

```
Application
    │
   HAL     LED, Button, Buzzer, Keypad, LCD, Seven Segment
    │
   MCAL    DIO, EXTI, EEPROM
    │
ATmega32A registers

   LIB     std_macros.h (bit manipulation, used across layers)
```

## Drivers

### MCAL

| Module | Features | Main functions |
|---|---|---|
| DIO | Pin, nibble and port direction, read, write, toggle, pull-ups | `DIO_SetPinDirection`, `DIO_WritePin`, `DIO_ReadPin`, `DIO_WritePort` |
| EXTI | INT0 to INT2, sense modes, optional nesting, flags, callbacks | `EXTI_vInit`, `EXTI_u8SetCallBack`, `EXTI_u8EnableInterrupt` |
| EEPROM | Byte read and write, full erase (1024 bytes) | `EEPROM_Read`, `EEPROM_Write`, `EEPROM_Erase_All` |

### HAL

| Module | Features | Main functions |
|---|---|---|
| LED | On, off, toggle, write, read status | `Led_Init`, `Led_On`, `Led_Toggle` |
| Active Buzzer | On, off, toggle, write, read status | `Buzzer_Init`, `Buzzer_On`, `Buzzer_Off` |
| Button | Active-high and active-low reads, with or without 40 ms debounce | `Button_Init`, `Button_ReadActiveLowDebounce` |
| Keypad | Matrix scan, blocking and non-blocking reads, two key layouts | `Keypad_vInit`, `Keypad_u8GetKey`, `Keypad_u8WaitKey` |
| LCD | HD44780-style, 4-bit or 8-bit, cursor control, custom characters | `LCD_vInit`, `LCD_vSend_String`, `LCD_vMove_Cursor` |
| Seven Segment | Full-port drive, common cathode or anode, 0 to F | `Seven_seg_Init`, `Seven_seg_Write` |
| Seven Segment BCD | BCD decoder on either port nibble | `Seven_seg_Bcd_Init`, `Seven_seg_Bcd_Write` |

Ports are passed as characters: `'A'` to `'D'`.

## Getting Started

### Requirements

- `avr-gcc`, `avr-libc` and `avrdude`, or an IDE such as Microchip Studio
- `F_CPU` defined in the build settings (needed by Button, Keypad and LCD)
- Compiler optimization enabled (`-Os`), for correct delays and EEPROM write timing

### Example

A button on PD2 (to ground) lights an LED on PC0 while pressed. Adjust the include paths to your project.

```c
#include "HAL/Led/Led.h"
#include "HAL/Button/Button.h"

int main(void)
{
    Led_Init('C', 0);
    Button_Init('D', 2, IS_PULL_UP);

    while (1)
    {
        Led_Write('C', 0, Button_ReadActiveLowDebounce('D', 2));
    }
}
```

### Build and flash

List the `.c` files of the modules you use. The clock and programmer below are examples.

```bash
avr-gcc -mmcu=atmega32a -DF_CPU=8000000UL -Os -o main.elf \
    main.c MCAL/DIO/DIO.c HAL/Led/Led.c HAL/Button/Button.c
avr-objcopy -O ihex main.elf main.hex
avrdude -c usbasp -p m32 -U flash:w:main.hex
```

## Configuration

Pre-build options live in the `*_cfg.h` files.

| File | Options | Defaults |
|---|---|---|
| `EXTI_cfg.h` | Sense mode and nesting per line | Rising edge, nesting disabled |
| `Keypad_cfg.h` | Ports, first pins, size, layout | Rows PA0 to PA3, columns PA4 to PA7, physical layout |
| `LCD_cfg.h` | Ports, pins, bus width, nibble, display and entry modes | 4-bit on PA0 to PA3, EN PA4, RW PA5, RS PA6 |

> **Note:** the default Keypad and LCD wiring both use port A. Move one of them before using both.

## License

This project is licensed under the [MIT License](LICENSE).

## Author

**Abdrahman Ezzat**, [github.com/Abdrrrahman](https://github.com/Abdrrrahman)
