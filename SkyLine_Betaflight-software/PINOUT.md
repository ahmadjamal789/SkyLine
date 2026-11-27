# FPV F405 – Pin map (STM32F405RGT6, LQFP-64)

This matches the SkyLine schematic (3S-6S version). If you change a wire on the PCB, change it here **and** in CubeMX.

| Pin | Function | Peripheral / mode | Connects to (SkyLine schematic) | Used in firmware |
|---|---|---|---|---|
| PH0 / PH1 | 25 MHz crystal | RCC HSE | X2 + C13/C14 18 pF | yes (168 MHz, PLLM 25) |
| PC14 / PC15 | 32.768 kHz crystal | LSE | X1 | no |
| PA5 / PA6 / PA7 | SCK / MISO / MOSI | SPI1, AF5, mode 3 | U2 ICM-42688-P | yes |
| PA4 | GYRO_CS | GPIO out, idle HIGH | U2 AP_CS | yes |
| PA8 | ICM_INT1 | GPIO in | U2 INT1 | reserved |
| PC10 / PC11 / PC12 | SCK / MISO / MOSI | SPI3, AF6, mode 0 | U4 W25Q128 | yes (ID check) |
| PC9 | FLASH_CS | GPIO out, idle HIGH | U4 /CS (R23 pull-up) | yes |
| PB13 / PB14 / PB15 | SCK / MISO / MOSI | SPI2, AF5 | U6 AT7456E OSD | reserved |
| PB12 | OSD_CS | GPIO out, idle HIGH | U6 CS | held HIGH |
| PB4 / PB5 / PB0 / PB1 | M1 / M2 / M3 / M4 | TIM3 CH1-4, DMA | J1 ESC pins 5-8 | yes (DShot600) |
| PA9 / PA10 | UART1 TX / RX | USART1, 420000 baud | J2 receiver | yes (CRSF) |
| PA3 | UART2 RX | USART2 | J1 pin 4 ESC telemetry | reserved |
| PB10 / PB11 | UART3 TX / RX | USART3 | J3 GPS | reserved |
| PB8 / PB9 | I2C1 SCL / SDA | I2C1 (R33/R34 4.7k) | U3 BMP580, J3 compass | reserved |
| PB7 | BMP_INT | GPIO in | U3 INT | reserved |
| PA0 / PA1 | UART4 TX / RX | UART4 | J4 VTX (SmartAudio) | reserved |
| PC6 / PC7 | UART6 TX / RX | USART6 | J9 spare | reserved |
| PC2 | VBAT_SENSE | ADC1_IN12 | R28 10k / R29 1k (x11) | yes |
| PC1 | CURR | ADC1_IN11 | J1 pin 3 | pin set analog |
| PB6 | LED_STRIP | TIM4_CH1 | J6 | reserved |
| PC4 | LED_ST | GPIO out, LOW = on | D2 via R30 | yes |
| PC5 | BUZZ_ST | GPIO out, HIGH = beep | Q1 AO3400A gate, J7 | yes |
| PC8 | VTX_SW | GPIO out, HIGH = on | U12 EN (R27 pull-down) | yes |
| PA11 / PA12 | USB D- / D+ | USB OTG FS | USB1 | yes (CDC serial) |
| PA13 / PA14 | SWDIO / SWCLK | SWD | J10 (1 GND, 2 RESET, 3 SWCLK, 4 SWDIO, 5 3V3) | yes (ST-Link) |
| PB2 | BOOT1 | 10k to GND (R35) | - | keeps DFU working |
| BOOT0 | - | R20 10k to GND | SW2 to 3V3 | DFU mode |

## Wiring the receiver (ELRS, CRSF)
```
Receiver   ->  FC
5V         ->  J2 pin 1
GND        ->  J2 pin 2
TX         ->  J2 pin 4 (UART1_RX, PA10)
RX         ->  J2 pin 3 (UART1_TX, PA9)
```
TX always goes to RX. Channel order AETR: CH1 roll, CH2 pitch, CH3 throttle, CH4 yaw, CH5 = arm switch.

## DMA table (do not change unless you know why)
| Signal | DMA1 stream | Channel |
|---|---|---|
| TIM3_CH1 (M1) | Stream 4 | 5 |
| TIM3_CH2 (M2) | Stream 5 | 5 |
| TIM3_CH3 (M3) | Stream 7 | 5 |
| TIM3_CH4 (M4) | Stream 2 | 5 |
