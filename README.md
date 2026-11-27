# SkyLine F405: 40×36mm FPV Flight Controller

<img width="1568" height="1568" alt="3D_top" src="https://github.com/user-attachments/assets/569587b8-8cfd-4fc4-9e7f-397525c8e12a" />


SkyLine is a 4-layer, 30.5 × 30.5 mm flight controller for 5-inch (and similar) FPV quads.
It runs **Betaflight 2026.6** on an STM32F405, takes **3S–6S** directly, and has its own
5 V regulator and a switchable 10 V VTX supply on board. I designed it in KiCad from the
schematic up, as my first complex PCB.

> **Status:** design finished and DRC-clean. Boards not yet manufactured or flown.
> Everything marked *untested* will be confirmed when the first boards arrive.

---

## Contents
1. [Features](#1-features)
2. [Specifications](#2-specifications)
3. [Block diagram](#3-block-diagram)
4. [Board layout](#4-board-layout)
5. [Connectors and pinout](#5-connectors-and-pinout)
6. [MCU pin map](#6-mcu-pin-map)
7. [Power system](#7-power-system)
8. [PCB design notes](#8-pcb-design-notes)
9. [Repository layout](#9-repository-layout)
10. [Ordering the PCB (JLCPCB)](#10-ordering-the-pcb-jlcpcb)
11. [Firmware](#11-firmware)
12. [First power-up and testing](#12-first-power-up-and-testing)
13. [Wiring a quad](#13-wiring-a-quad)
14. [Known limitations and to-do](#14-known-limitations-and-to-do)
15. [Revision history](#15-revision-history)
16. [Credits and licence](#16-credits-and-licence)

---

## 1. Features
- **STM32F405RGT6** at 168 MHz (25 MHz crystal), 1 MB flash
- **ICM-42688-P** gyro/accelerometer on SPI1, with its own low-noise 3.3 V LDO (LP5907)
- **BMP580** barometer (I2C1)
- **16 MB W25Q128** blackbox flash (SPI3)
- **AT7456E** analog OSD (SPI2), with camera and VTX video in/out
- **3S–6S input** (up to 26 V) with a SMAJ26A TVS on the battery line
- **5 V / 3 A** buck regulator (LMR33630) for the receiver, GPS, LEDs, camera and buzzer
- **10 V** buck regulator (LMR33630) for the VTX, **switchable from Betaflight** (PINIO)
- **USB-C** for configuration and flashing; the board powers from USB on the bench
- **5 UARTs**: receiver, ESC telemetry, GPS, VTX control, plus one spare
- 4 DShot motor outputs on one 8-pin ESC connector (4-in-1 ESC)
- LED strip, buzzer, status LED, BOOT and RESET buttons, SWD debug header
- JST-SH 1.0 mm connectors on every port, all on the bottom side and facing the edges

---

## 2. Specifications

| Item | Value |
|---|---|
| Board size | 36 × 38 mm |
| Mounting | 30.5 × 30.5 mm, M3 (3.2 mm holes) |
| Layers | 4 (signal / GND / signal+GND / signal) |
| Thickness | 1.6 mm |
| Input voltage | 3S–6S LiPo (9–26 V) |
| 5 V output | 3 A max (LMR33630) |
| 10 V output | 3 A max (LMR33630), switched by PC8 |
| 3.3 V (MCU, flash, baro) | AP2112K, 600 mA |
| 3.3 V (gyro only) | LP5907, 250 mA, low noise |
| MCU | STM32F405RGT6, LQFP-64 |
| Gyro | ICM-42688-P (SPI, up to 8 kHz) |
| Barometer | BMP580 |
| OSD | AT7456E (MAX7456 compatible) |
| Blackbox | W25Q128JV, 16 MB |
| Firmware | Betaflight 2026.6.2, target `SKYLINEF405` |
| Weight | *TBD (weigh the assembled board)* |

---

## 3. Block diagram


<img width="1366" height="768" alt="image" src="https://github.com/user-attachments/assets/9fe54517-7c48-4013-8696-3c4c093dfe5c" />

![Block diagram](images/block_diagram.png)

The block diagram as text, until the picture is made:
```
 Battery 3S–6S ──┬── TVS (D3)
     (J1)        ├── LMR33630 (U7) ──── 5V ──┬── AP2112K (U8) ── 3.3V ── MCU, flash, baro, OSD logic
                 │                           ├── LP5907 (U1) ─── 3.3VA ─ gyro
                 │                           ├── OSD (AT7456E) 5V
                 │                           └── J2 RX, J3 GPS, J5 CAM, J6 LED, J7 buzzer, J9
                 └── LMR33630 (U12) ─── 10V ── J4 VTX     (EN = PC8 / PINIO1)
 USB-C ── B5819W (D4) ── 5V  (bench power without battery)

 STM32F405 ── SPI1 ── ICM-42688-P        ── UART1 ── J2 receiver (CRSF/ELRS)
           ── SPI2 ── AT7456E OSD        ── UART2 ── J1 ESC telemetry
           ── SPI3 ── W25Q128 flash      ── UART3 ── J3 GPS (+ I2C compass)
           ── I2C1 ── BMP580, J3          ── UART4 ── J4 VTX control
           ── TIM3 ── M1–M4 (J1)          ── UART6 ── J9 spare
           ── USB  ── USB-C               ── TIM4  ── J6 LED strip
```

---

## 4. Board layout

### Top side
![Top side 3D](images/3D_top.png)

<img width="1366" height="768" alt="image" src="https://github.com/user-attachments/assets/8d521026-60aa-41ca-9406-6632d09c0dc7" />


The top carries the MCU, gyro, barometer, flash, OSD, both buck regulators, the USB-C port,
the TVS diode and the crystals. The gyro (U2) has a keep-out area under it on the bottom side,
so no switching parts sit underneath.

### Bottom side

<img width="1366" height="728" alt="image" src="https://github.com/user-attachments/assets/2d5e9943-466d-44c7-b3b7-2aa9017044ff" />


All the JST-SH connectors are on the bottom, facing outwards:

| Edge | Connectors |
|---|---|
| Top | LED (J6), buzzer (J7), UART6 (J9) |
| Left | GPS (J3), ESC (J1) |
| Right | VTX (J4), receiver (J2), camera (J5) |

The BOOT and RESET buttons and the SWD header (J10) are also on the bottom.

### Angled view
![Angled 3D view](images/3D_angle.png)

### Copper layers
| F.Cu (top) | In1.Cu (GND plane) |
|---|---|
| ![F.Cu](images/F.Cu.png) | ![In1.Cu](images/In1.Cu.png) |
| **In2.Cu (signals + GND fill)** | **B.Cu (bottom)** |
| ![In2.Cu](images/In2.Cu.png) | ![B.Cu](images/B.Cu.png) |

<img width="1366" height="728" alt="image" src="https://github.com/user-attachments/assets/876a05f2-2c35-4184-a7a0-e45016c5795f" />


---

## 5. Connectors and pinout



Pin 1 is marked with a triangle on the silkscreen. All connectors are JST-SH 1.0 mm.

### J1: ESC (8-pin), for 4-in-1 ESCs
| Pin | Signal | Notes |
|---|---|---|
| 1 | VBAT | battery in (3S–6S) |
| 2 | GND | |
| 3 | CURR | current sensor from the ESC (PC1, ADC) |
| 4 | TLM | ESC telemetry → UART2 RX (PA3) |
| 5 | M1 | PB4 |
| 6 | M2 | PB5 |
| 7 | M3 | PB0 |
| 8 | M4 | PB1 |

> ⚠️ Check that your ESC's 8-pin cable has the **same order**. Many ESCs use a different one.
> Re-pin the cable if needed. Never trust the colours.

### J2: Receiver (4-pin)
| Pin | Signal | Connect to receiver |
|---|---|---|
| 1 | 5V | 5V |
| 2 | GND | GND |
| 3 | UART1 TX (PA9) | **RX** |
| 4 | UART1 RX (PA10) | **TX** |

### J3: GPS (6-pin)
| Pin | Signal |
|---|---|
| 1 | 5V |
| 2 | GND |
| 3 | UART3 TX (PB10) → GPS RX |
| 4 | UART3 RX (PB11) ← GPS TX |
| 5 | SCL (PB8), compass |
| 6 | SDA (PB9), compass |

### J4: VTX (5-pin)
| Pin | Signal |
|---|---|
| 1 | **10V** (switchable) |
| 2 | GND |
| 3 | Video out (from OSD) |
| 4 | UART4 TX (PA0): SmartAudio / Tramp |
| 5 | UART4 RX (PA1) |

> ⚠️ 10 V: only connect a VTX rated for 7–12 V (or wider) input here.

### J5: Camera (3-pin)
| Pin | Signal |
|---|---|
| 1 | 5V |
| 2 | GND |
| 3 | Video in (to OSD) |

### J6: LED strip (3-pin)
| Pin | Signal |
|---|---|
| 1 | 5V |
| 2 | GND |
| 3 | Data (PB6, TIM4) |

### J7: Buzzer (2-pin)
| Pin | Signal |
|---|---|
| 1 | 5V |
| 2 | Buzzer − (switched to GND by Q1 AO3400A, from PC5) |

### J9: UART6, spare (4-pin)
| Pin | Signal |
|---|---|
| 1 | 5V |
| 2 | GND |
| 3 | UART6 TX (PC6) |
| 4 | UART6 RX (PC7) |

### J10: SWD debug (5-pin, 1.27 mm)
| Pin | Signal |
|---|---|
| 1 | GND |
| 2 | NRST |
| 3 | SWCLK (PA14) |
| 4 | SWDIO (PA13) |
| 5 | 3.3V (sense only, do not power the board from here) |

### Buttons and LED
| Part | Function |
|---|---|
| SW1 | RESET |
| SW2 | BOOT: hold while plugging USB in to enter DFU mode |
| D2 (blue) | status LED (PC4) |

---

## 6. MCU pin map

| Pin | Function | Peripheral | Goes to |
|---|---|---|---|
| PH0 / PH1 | 25 MHz crystal | HSE | X2 |
| PC14 / PC15 | 32.768 kHz crystal | LSE | X1 (not used by Betaflight) |
| PA4 / PA5 / PA6 / PA7 | CS / SCK / MISO / MOSI | SPI1 | gyro U2 |
| PA8 | gyro INT1 | EXTI | U2 |
| PB12 / PB13 / PB14 / PB15 | CS / SCK / MISO / MOSI | SPI2 | OSD U6 |
| PC9 / PC10 / PC11 / PC12 | CS / SCK / MISO / MOSI | SPI3 | flash U4 |
| PB8 / PB9 | SCL / SDA | I2C1 | baro U3, J3 |
| PB7 | baro INT | – | U3 (not used) |
| PB4 / PB5 / PB0 / PB1 | M1–M4 | TIM3 CH1–CH4 | J1 |
| PB6 | LED strip | TIM4 CH1 | J6 |
| PA9 / PA10 | TX / RX | USART1 | J2 receiver |
| PA3 | RX | USART2 | J1 ESC telemetry |
| PB10 / PB11 | TX / RX | USART3 | J3 GPS |
| PA0 / PA1 | TX / RX | UART4 | J4 VTX |
| PC6 / PC7 | TX / RX | USART6 | J9 |
| PC2 | VBAT | ADC | 10k / 1k divider (×11) |
| PC1 | CURR | ADC | J1 pin 3 |
| PC4 | status LED | GPIO | D2 |
| PC5 | buzzer | GPIO | Q1 gate |
| PC8 | VTX power enable | PINIO1 | U12 EN |
| PA11 / PA12 | D− / D+ | USB OTG FS | USB-C |
| PA13 / PA14 | SWDIO / SWCLK | SWD | J10 |
| BOOT0 | boot select | – | SW2, 10k pull-down |

---

## 7. Power system

<img width="880" height="589" alt="Screenshot from 2026-11-25 11-46-02" src="https://github.com/user-attachments/assets/1f38ecc0-45d4-453a-b15a-5e0dccda428a" />


| Rail | Source | Feeds |
|---|---|---|
| VBAT | battery via J1, TVS D3 | U7, U12, voltage divider |
| 5V | U7 LMR33630 (8.2 µH, FB 100k/24.9k); or USB via D4 | RX, GPS, CAM, LED, buzzer, OSD, U8, U1 |
| 10V | U12 LMR33630 (10 µH, FB 100k/11k), EN = PC8 | VTX (J4) |
| 3.3V | U8 AP2112K | MCU, flash, baro, OSD logic |
| 3.3VA | U1 LP5907 | gyro only |

Design choices:
- **LMR33630:** 36 V input, so 6S (25.2 V full) has margin. Its 400 kHz switching is easy
  to lay out well.
- **Separate gyro LDO:** keeps noise from the MCU and the buck converters out of the gyro supply.
- **USB through a Schottky (D4):** the board can be configured with only USB plugged in, and
  USB can never feed back into the battery side.
- **10 V switchable:** the VTX can be turned off on the bench so it doesn't overheat.

---

## 8. PCB design notes

<
**Stack-up (JLC04161H-7628)**

| Layer | Use |
|---|---|
| F.Cu | signals, power, most parts |
| In1.Cu | solid GND plane, **no traces** |
| In2.Cu | signals with GND fill |
| B.Cu | connectors, buttons, some caps, GND fill |

**Rules**
- 0.15 mm tracks / 0.15 mm clearance for signals.
- 0.25 mm for 5V / 3.3V / 10V.
- 0.5 mm with 0.2 mm clearance for VBAT.
- Vias: 0.45/0.25 mm for signals, 0.6/0.3 mm for power.

**Layout rules followed**
- Every buck converter has its 220 nF input cap right across VIN/PGND. The inductor sits next
  to the SW pin, so the SW copper is short (1.6 mm on U12). The boot cap bridges BOOT and SW,
  and the feedback resistors are on the side away from the inductor.
- The exposed pads of the buck ICs have 6 vias each into the GND plane.
- Each 100 nF decoupling cap sits at the VDD pin it serves. Many are directly under the pin
  on the bottom side, with a via.
- Every GND pad has its own via to In1. There are about 90 extra GND stitching vias around
  the board.
- Nothing switching is under the gyro, and the gyro has its own LDO.
- A custom rule (`SkyLine.kicad_dru`) allows the USB-C connector's own pads to sit 0.18 mm
  from its locating pegs. That's how the manufacturer draws the part.

**DRC (KiCad 10, with schematic parity)**

| Check | Result |
|---|---|
| Errors | 0 |
| Unconnected | 0 |
| Schematic parity | 0 |
| Silkscreen warnings | 0 |
| Footprint library notices | 18 (only shown on PCs without my libraries installed) |

<img width="687" height="467" alt="Screenshot from 2026-11-27 10-47-51" src="https://github.com/user-attachments/assets/8ea67970-379d-4b5f-bff7-c5589256a097" />


---

## 9. Repository layout
```
SkyLine/
├── README.md                  ← this file
├── hardware/
│   ├── SkyLine.kicad_pro      KiCad project
│   ├── SkyLine.kicad_sch      schematic
│   ├── SkyLine.kicad_pcb      PCB
│   ├── SkyLine.kicad_dru      custom design rule (USB-C)
│   ├── CHANGES.md             what changed in each revision
│   └── DRC_report.txt / ERC_report.txt
├── production/
│   ├── gerbers/               SkyLine_gerbers_JLCPCB.zip
│   └── assembly/              SkyLine_BOM_JLCPCB.csv, SkyLine_CPL_JLCPCB.csv
├── firmware/
│   ├── betaflight/            .hex, config.h, SETUP.md
│   └── bringup/               STM32CubeIDE test firmware
├── docs/
│   ├── PINOUT.md
│   └── SkyLine_schematic.pdf
└── images/                    renders, layer plots, photos
```
<!-- Move the files into this layout when you upload the project to GitHub. -->

---

## 10. Ordering the PCB (JLCPCB)


<img width="1365" height="629" alt="image" src="https://github.com/user-attachments/assets/c759cbc9-e1da-4681-875c-fc73575b417d" />

![JLCPCB order settings](images/jlcpcb_order.png)

1. Upload `SkyLine_gerbers_JLCPCB.zip`. JLCPCB should detect **4 layers, 36 × 38 mm**.
2. Choose these options:

   | Option | Setting |
   |---|---|
   | Thickness | 1.6 mm |
   | Stack-up | JLC04161H-7628 |
   | Via covering | Tented |
   | Surface finish | ENIG recommended (flat pads for the LGA gyro and baro) |

3. **For assembly:**
   - Choose "both sides".
   - Upload `SkyLine_BOM_JLCPCB.csv` and `SkyLine_CPL_JLCPCB.csv`.
   - In the placement preview, check pin 1 of every IC and the polarity of D2, D3 and D4.
4. **Before ordering:** fill in the LCSC numbers that are still empty in the BOM (see `CHANGES.md`).

How to remake the Gerbers yourself: **File → Fabrication Outputs → Gerbers**, with:
- Protel extensions on
- X2 off
- Netlist attributes off
- Subtract soldermask from silkscreen on

Then **Generate Drill Files**: Excellon, mm, PTH/NPTH separate, alternate oval mode.

---

## 11. Firmware

### Betaflight (to fly)
- Target: `SKYLINEF405`, Betaflight **2026.6.2** (the first version with BMP580 support).
- Files in `firmware/betaflight/`:

  | File | What it is |
  |---|---|
  | `betaflight_2026.6.2_STM32F405_SKYLINEF405.hex` | flash this |
  | `config.h` | board definition |
  | `SETUP.md` | full setup guide |

**Set up the PC (Linux Mint / Ubuntu, once):**
```bash
sudo usermod -aG dialout $USER
```
```bash
echo -e 'SUBSYSTEM=="usb", ATTRS{idVendor}=="0483", ATTRS{idProduct}=="df11", MODE="0664", GROUP="plugdev", TAG+="uaccess"\nSUBSYSTEM=="tty", ATTRS{idVendor}=="0483", ATTRS{idProduct}=="5740", MODE="0664", GROUP="dialout", TAG+="uaccess"' | sudo tee /etc/udev/rules.d/45-stm32-betaflight.rules
```
```bash
sudo udevadm control --reload-rules && sudo udevadm trigger
```
```bash
sudo apt remove modemmanager
```
Then log out and back in. On Windows, run **ImpulseRC Driver Fixer** once with the board in DFU mode.

**Flash:**
1. Hold **BOOT (SW2)** and plug in USB.
2. In Chrome, open **https://app.betaflight.com** and go to **Firmware Flasher**.
3. Click **Load Firmware [Local]** and pick the `.hex`.
4. Turn on **Full chip erase**, then click **Flash Firmware**.
5. Replug USB and click **Connect**.

<img width="1365" height="653" alt="image" src="https://github.com/user-attachments/assets/18c42960-c7e5-447d-9b53-1e6bcff19109" />

**Rebuild from source:**
```bash
git clone --depth 1 --branch 2026.6.2 https://github.com/betaflight/betaflight.git
```
```bash
cd betaflight && make configs && mkdir -p src/config/configs/CUST/SKYLINEF405
```
```bash
cp /path/to/config.h src/config/configs/CUST/SKYLINEF405/ && make arm_sdk_install && make CONFIG=SKYLINEF405
```

### Bring-up firmware (to test the hardware)
`firmware/bringup/` is a small STM32CubeIDE project. It checks the gyro (WHO_AM_I), the flash
(JEDEC ID), the receiver (CRSF) and the motors (DShot600), and prints a status line over USB.
It cannot fly. Use it if Betaflight shows a problem and you want to test one part at a time.
See its own README.

---

## 12. First power-up and testing

> ⚠️ **Props off for every test.** Use a smoke stopper or a current-limited bench supply for
> the first battery power-up.

| # | Test | Expected | Result |
|---|---|---|---|
| 1 | Resistance VBAT→GND and 5V→GND (no power) | not a short (> 1 kΩ) | ☐ |
| 2 | USB only, BOOT held | `lsusb` / Device Manager shows "STM Device in DFU Mode" | ☐ |
| 3 | Flash Betaflight, connect | Setup tab opens, 3D model moves | ☐ |
| 4 | CLI `status` | `GYRO=ICM42688P`, `BARO=BMP580`, CPU 168 MHz | ☐ |
| 5 | Blackbox tab | "Onboard flash 16 MB" | ☐ |
| 6 | Battery via smoke stopper | 5V rail 4.9–5.1 V, 3.3V rail 3.25–3.35 V | ☐ |
| 7 | VTX pad (J4 pin 1) | ~10 V; 0 V when the USER1 switch is on | ☐ |
| 8 | OSD | text shows in the goggles / on screen | ☐ |
| 9 | Receiver | sticks move in the Receiver tab | ☐ |
| 10 | Motors tab (props off) | each motor spins in the right position and direction | ☐ |
| 11 | Gyro direction | nose down / roll right match the 3D model | ☐ |
| 12 | Battery voltage | matches a multimeter (adjust the scale) | ☐ |

