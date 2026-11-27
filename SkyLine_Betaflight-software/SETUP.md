# SkyLine F405: Betaflight 2026.6.2

| File | What it is |
|---|---|
| `betaflight_2026.6.2_STM32F405_SKYLINEF405.hex` | Ready to flash |
| `config.h` | The board definition (all pins). Keep it, because you need it to rebuild |

Built from Betaflight **2026.6.2** (the first release with BMP580 support).
Everything below is set as a default, so the board works right after flashing:

| Function | Pin | Connector | Default |
|---|---|---|---|
| Gyro ICM-42688-P | SPI1, CS PA4, INT PA8 | U2 | align **CW270** (check this, step 4) |
| Blackbox flash W25Q128 | SPI3, CS PC9 | U4 | blackbox → onboard flash |
| OSD AT7456E | SPI2, CS PB12 | U6 | analog OSD on |
| Baro BMP580 | I2C1 | U3 | on |
| Motors 1–4 | PB4, PB5, PB0, PB1 (TIM3) | J1 pins 5–8 | DShot |
| Receiver | UART1 | J2 | Serial RX, **CRSF** (ELRS) |
| ESC telemetry | UART2 RX | J1 pin 4 | ESC sensor |
| GPS | UART3 | J3 | (turn on in Ports) |
| VTX control | UART4 | J4 | (turn on in Ports) |
| Spare | UART6 | J9 | – |
| LED strip | PB6 | J6 | – |
| Beeper | PC5 | J7 | on |
| VTX 10 V supply | PC8 = PINIO1 | U12 | **on**; an AUX switch on USER1 turns it off |
| Battery voltage | PC2 | – | scale 110 (10k/1k divider) |
| Current | PC1 | J1 pin 3 | scale 400: **change to your ESC's value** |

## 1. Install the Betaflight App
Download the **Betaflight App** (the new name for Betaflight Configurator) from
<https://app.betaflight.com> or its GitHub releases. Version 2026.6 or newer is needed for
2026.6 firmware. On Windows, also install the driver it offers (ImpulseRC Driver Fixer or Zadig)
so DFU mode works.

## 2. Flash the board (props off, no battery)
1. Hold the **BOOT** button (SW2), plug in USB, then let go. The board is now in DFU mode
   (the LED stays off).
2. In the App: **Firmware Flasher** tab.
3. Click **Load Firmware [Local]** and pick `betaflight_2026.6.2_STM32F405_SKYLINEF405.hex`.
4. Turn **Full chip erase** on, then click **Flash Firmware**. Wait for "Programming: SUCCESSFUL".
5. Unplug and plug USB back in **without** pressing BOOT, then click **Connect**.

If the board isn't found in step 4, the DFU driver is missing (Windows: run ImpulseRC Driver
Fixer). If it still fails, check the 25 MHz crystal (X2) and the BOOT0 resistor (R20).

## 3. First connect: check the hardware
**Setup** tab:
- The 3D model should move when you move the board.
- The sensor icons at the top must be lit: Gyro, Accel, **Baro**.

Then check each part:

| Where | What you should see | If not |
|---|---|---|
| **Blackbox** tab | "Onboard flash: 16 MB" | Check U4 soldering, CS PC9 |
| **OSD** tab | Shows "MAX7456" with a font | Check U6 and its 5 V; the OSD needs 5 V (battery or USB with 5 V) |
| **CLI** → `status` | Lists `GYRO=ICM42688P, ACC=ICM42688P, BARO=BMP580` and CPU 168 MHz | Send me the full `status` output |

## 4. Gyro direction (important)
I set CW270 assuming the **top edge of the PCB is the front**, with USB at the back.
1. Setup tab: tilt the board's **nose down**. The 3D model must also tip nose down.
2. Roll it **right**. The model must roll right.
3. If either is wrong: **Configuration** tab → *Board and Sensor Alignment* → try
   **CW0 / CW90 / CW180** until both are right, then Save.
4. If you mount the board with a different front, set **Board alignment Yaw** (for example
   90°) instead.

## 5. Ports tab
| UART | Set it to |
|---|---|
| UART1 | Serial Rx: already on |
| UART2 | Sensor input: **ESC** (only if your ESC has telemetry) |
| UART3 | Sensor input: **GPS** (then turn GPS on in Configuration) |
| UART4 | Peripherals: **VTX (TBS SmartAudio)** or **IRC Tramp**, whichever your VTX uses |

Click **Save and Reboot** after changing them.

## 6. Receiver (ELRS)
1. Wire it like this:

   | Receiver | Board |
   |---|---|
   | TX | J2 pin 4 (UART1 RX) |
   | RX | J2 pin 3 (UART1 TX) |
   | 5V | J2 pin 1 |
   | GND | J2 pin 2 |

2. **Receiver** tab: should already show Serial, CRSF. Move the sticks and check that the bars
   move in the right order (AETR).
3. **Modes** tab:
   - Add **ARM** on a switch.
   - Optionally add **USER1** on a switch, to switch the VTX power off (for example on the bench).

## 7. Motors (props OFF)
1. **Motors** tab: protocol **DShot600**.
2. Turn on "I understand the risks", then spin each motor and check:
   - The motor number matches the position in the picture.
   - The direction is correct. Fix it in the ESC configurator if not.
3. If your motor order doesn't match the picture, use the **Reorder motors** button.

## 8. Battery and current
- **Power & Battery** tab: plug in a battery and compare the voltage with a multimeter.
  Adjust **Voltage scale** (110 is the starting point) until they match.
- **Amperage scale** depends on your 4in1 ESC. Use the value from its manual.

## 9. Save your settings
**CLI** tab: type `diff all` and copy the text into a file. Paste it back after any re-flash.

## Rebuilding the firmware yourself (optional)
```bash
git clone --depth 1 --branch 2026.6.2 https://github.com/betaflight/betaflight.git
```
```bash
cd betaflight && make configs
```
```bash
mkdir -p src/config/configs/CUST/SKYLINEF405 && cp /path/to/config.h src/config/configs/CUST/SKYLINEF405/
```
```bash
make arm_sdk_install && make CONFIG=SKYLINEF405
```
The hex appears in `obj/`.
