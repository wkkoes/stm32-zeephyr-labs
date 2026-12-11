# 02 - GPIO Interrupt and Debounce

A Zephyr lab project exploring GPIO interrupts and input debouncing on STM32.

## Build and flash

```sh
west build -p always -b nucleo_l467rg 
west flash
tio /dev/tty/ACM0
```

## Hardware
- Board: NUCLEO-L476RG (STM32L476RG)
- Peripherals: built-in LED (`led0`), user button (`sw0`), UART console
