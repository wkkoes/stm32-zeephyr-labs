# 01 - LED & Button (Polling)

LED turns on when button is pressed

## Hardware
- Board: NUCLEO-L476RG (STM32L476RG)
- Peripherals: built-in LED (`led0`), user button (`sw0`), UART console

## Build & Flash
```bash
west build -p always -b nucleo_l476rg
west flash
tio /dev/ttyACM0