/*
 * This file is part of Betaflight.
 *
 * Betaflight is free software. You can redistribute this software
 * and/or modify this software under the terms of the GNU General
 * Public License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later
 * version.
 *
 * Betaflight is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software.
 *
 * If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * SkyLine F405 - 30.5x30.5, 3S-6S
 * STM32F405RGT6, ICM-42688-P (SPI1), W25Q128 (SPI3), AT7456E (SPI2), BMP580 (I2C1)
 * 25 MHz crystal, 2x LMR33630 (5V main, 10V switchable VTX supply)
 */

#pragma once

#define FC_TARGET_MCU       STM32F405

#define BOARD_NAME          SKYLINEF405
#define MANUFACTURER_ID     CUST

#define USE_ACC
#define USE_ACC_SPI_ICM42688P
#define USE_GYRO
#define USE_GYRO_SPI_ICM42688P
#define USE_FLASH
#define USE_FLASH_W25Q128FV
#define USE_MAX7456
#define USE_BARO
#define USE_BARO_BMP580

// ---- pins ----
#define BEEPER_PIN          PC5     // Q1 AO3400A gate, high = beep
#define LED0_PIN            PC4     // blue LED D2, low = on
#define LED_STRIP_PIN       PB6     // J6

#define MOTOR1_PIN          PB4     // J1 pin 5
#define MOTOR2_PIN          PB5     // J1 pin 6
#define MOTOR3_PIN          PB0     // J1 pin 7
#define MOTOR4_PIN          PB1     // J1 pin 8

#define UART1_TX_PIN        PA9     // J2 receiver
#define UART1_RX_PIN        PA10
#define UART2_RX_PIN        PA3     // J1 pin 4, ESC telemetry
#define UART3_TX_PIN        PB10    // J3 GPS
#define UART3_RX_PIN        PB11
#define UART4_TX_PIN        PA0     // J4 VTX (SmartAudio / Tramp / MSP)
#define UART4_RX_PIN        PA1
#define UART6_TX_PIN        PC6     // J9 spare
#define UART6_RX_PIN        PC7

#define I2C1_SCL_PIN        PB8     // BMP580 + J3 compass
#define I2C1_SDA_PIN        PB9

#define SPI1_SCK_PIN        PA5     // gyro
#define SPI1_SDI_PIN        PA6
#define SPI1_SDO_PIN        PA7
#define SPI2_SCK_PIN        PB13    // OSD
#define SPI2_SDI_PIN        PB14
#define SPI2_SDO_PIN        PB15
#define SPI3_SCK_PIN        PC10    // flash
#define SPI3_SDI_PIN        PC11
#define SPI3_SDO_PIN        PC12

#define GYRO_1_CS_PIN       PA4
#define GYRO_1_EXTI_PIN     PA8
#define FLASH_CS_PIN        PC9
#define MAX7456_SPI_CS_PIN  PB12

#define ADC_VBAT_PIN        PC2     // R28 10k / R29 1k
#define ADC_CURR_PIN        PC1     // J1 pin 3, from the 4in1 ESC

#define PINIO1_PIN          PC8     // U12 EN: 10V VTX supply

// ---- timers (all motors on TIM3 for DShot) ----
#define TIMER_PIN_MAPPING \
    TIMER_PIN_MAP( 0, PB4 , 1,  0) \
    TIMER_PIN_MAP( 1, PB5 , 1,  0) \
    TIMER_PIN_MAP( 2, PB0 , 2,  0) \
    TIMER_PIN_MAP( 3, PB1 , 2,  0) \
    TIMER_PIN_MAP( 4, PB6 , 1,  0)

#define ADC1_DMA_OPT        1

// ---- devices ----
#define SYSTEM_HSE_MHZ      25

#define GYRO_1_SPI_INSTANCE SPI1
#define GYRO_1_ALIGN        CW270_DEG   // U2 sits rotated 180 deg; front of board = top edge (USB at the back)

#define FLASH_SPI_INSTANCE  SPI3
#define DEFAULT_BLACKBOX_DEVICE BLACKBOX_DEVICE_FLASH

#define MAX7456_SPI_INSTANCE SPI2

#define BARO_I2C_INSTANCE   I2CDEV_1
#define MAG_I2C_INSTANCE    I2CDEV_1

#define BEEPER_INVERTED

#define DEFAULT_VOLTAGE_METER_SOURCE VOLTAGE_METER_ADC
#define DEFAULT_VOLTAGE_METER_SCALE  110    // 10k / 1k divider
#define DEFAULT_CURRENT_METER_SOURCE CURRENT_METER_ADC
#define DEFAULT_CURRENT_METER_SCALE  400    // set this to your ESC's value

#define DEFAULT_DSHOT_BURST DSHOT_DMAR_ON

// VTX power on by default; switch it off with an AUX switch on USER1
#define PINIO1_CONFIG       129
#define PINIO1_BOX          40

#define DEFAULT_RX_FEATURE  FEATURE_RX_SERIAL
#define SERIALRX_PROVIDER   SERIALRX_CRSF
#define SERIALRX_UART       SERIAL_PORT_USART1
#define ESC_SENSOR_UART     SERIAL_PORT_USART2
