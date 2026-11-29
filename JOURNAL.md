# SkyLine Flight Controller: Build Journal

SkyLine is my own 30.5 × 30.5 mm FPV flight controller: an STM32F405 with an ICM-42688-P gyro, a BMP580 barometer, 16 MB of blackbox flash and an AT7456E OSD, powered from a 3S–6S battery. These are the journal entries I wrote while designing it. Boxes marked **[Add image]** are screenshots still to be added.

---

## Journal 1: Hunting for components

I'm building **SkyLine**, my own flight controller for a 5-inch FPV freestyle quad. It's built around an STM32F405 and runs on a 3S–6S battery. This first entry covers the part nobody shows on YouTube: deciding what goes on the board and actually finding every part online.
 <img width="1274" height="718" alt="Screenshot from 2026-11-28 15-36-43" src="https://github.com/user-attachments/assets/8c014116-16f0-49a6-91d6-d732259dec5e" />

> Save it as `images/j1_inspiration.jpg` and replace this box with `![a commercial F405 flight controller or your quad, the thing you're building your own version of](images/j1_inspiration.jpg)`

###November 16, 2026:
### Why build my own FC?

I wanted to know what is really inside the little board that keeps a drone in the air. I started by learning what a flight controller does: it reads the gyro thousands of times a second, runs PID loops, takes stick commands from the receiver, and tells four ESCs how fast to spin the motors. Then I asked myself which of those parts I could design.

Two early decisions:

- **The ESC stays separate.** Most FPV builds stack the FC on top of a 4-in-1 ESC. Putting 4 × 40 A of motor drivers on my first board was too much, so my FC talks to a commercial ESC through one 8-pin cable.
- **F405, not H7.** I first looked at the STM32H743 (faster, more pins). For a first freestyle board, the F405 is what most Betaflight boards use. It has plenty of UARTs and timers, and firmware support is everywhere.

> **[Add image: a block diagram you sketched: battery, ESC, FC, receiver, GPS, VTX, camera]**
> Save it as `images/j1_block_diagram.jpg` and replace this box with `![a block diagram you sketched: battery, ESC, FC, receiver, GPS, VTX, camera](images/j1_block_diagram.jpg)`
###November 17, 2026:
### The parts list I came up with

I split the board into blocks and picked one chip for each job. Every part had to be on **LCSC**, so JLCPCB can assemble it.

| Job | Part I chose | Why |
| --- | --- | --- |
| Brain | STM32F405RGT6 (LQFP-64) | 168 MHz, 6 UARTs, the standard Betaflight F4 chip |
| Gyro + accelerometer | ICM-42688-P | Low noise, current favourite on modern FCs, fast SPI |
| Barometer | BMP580 | Newer and more precise than the BMP280 |
| Blackbox memory | W25Q128JV (16 MB flash) | Logs flight data for tuning |
| On-screen display | AT7456E | Puts battery voltage and flight time on analog video |
| 5 V / 10 V supplies | LMR33630 buck regulators (×2) | Up to 36 V in, so they survive a 6S battery |
| 3.3 V supplies | AP2112K (MCU) + LP5907 (gyro) | The low-noise LP5907 gives the gyro its own clean rail |
| USB | 16-pin USB-C | For configuring and flashing |
| Crystals | 25 MHz main, 32.768 kHz RTC | Accurate clocks for the MCU |
| Buttons | TS-1088 tactile switches | Reset and BOOT (to flash firmware over USB) |

<img width="1337" height="690" alt="Screenshot from 2026-11-24 08-34-56" src="https://github.com/user-attachments/assets/de65efb9-d096-4c33-9e96-79841227f03f" />

###November 18, 2026:
### How I actually searched

For each block I did the same three steps:

1. **Find the chip** on LCSC by function ("6-axis IMU", "buck converter 36V") and check stock. If a part shows "0 in stock" or isn't JLCPCB-assemblable, it's useless to me.
2. **Open the datasheet** and look for the "typical application" circuit. That page tells you every resistor and capacitor the chip needs around it.
3. **Save the LCSC number** (like C1850418 for the ICM-42688-P), because that number is what JLCPCB uses to place the part.

<img width="1337" height="690" alt="Screenshot from 2026-11-24 08-34-56" src="https://github.com/user-attachments/assets/f02749ea-06b0-47a9-9b3e-2c74e162d120" />

> Save it as `images/j1_lcsc_icm42688.png` and replace this box with `![the LCSC page of the ICM-42688-P showing stock and the C-number](images/j1_lcsc_icm42688.png)`
###November 19, 2026:
### Decisions that took the longest

**Barometer: BMP580 vs BMP280.** Both were in stock. The BMP280 is older and on tons of boards. The BMP580 is newer, more precise and lower noise, and the price difference was tiny. I went with the **BMP580**.

**Can JLCPCB even place TI parts?** I was worried that Texas Instruments chips (the LMR33630 and the LP5907) wouldn't be available for assembly. I checked each one on LCSC: they have stock and C-numbers, so they're fine.

<img width="1366" height="728" alt="image" src="https://github.com/user-attachments/assets/3f6309a8-f4a1-4d3c-80f7-48af12d803f4" />

###November 20, 2026:
### Getting the parts into KiCad

Finding a part is only half the job. KiCad needs three things for each one: a **symbol** (for the schematic), a **footprint** (the copper pads on the PCB) and a **3D model** (to check fit). I used the `easyeda2kicad` tool, which downloads all three straight from an LCSC number.

```
easyeda2kicad --full --lcsc_id=C1850418
```
<img width="1312" height="726" alt="Screenshot from 2026-11-20 17-48-42" src="https://github.com/user-attachments/assets/049ba6ff-963d-46c8-adef-7a9f98917ffc" />


It didn't all go smoothly:

- **403 errors.** Some downloads failed with "403 Forbidden", which meant the server refused the request. I retried later and got some of them; for the rest I made the symbols by hand.
- **Missing symbols.** A few parts (like the AT7456E OSD chip) had no usable symbol, so I built one in KiCad's Symbol Editor from the datasheet pin table.
- **Libraries everywhere.** I ended up with several libraries (`lcsc-flight`, `lcsc-SkyLine`, `FPV`). Next time I'll keep one project library from day one.


### What I learned

- Picking parts is design work. Every choice (battery voltage, regulator, gyro) changes the rest of the board.
- Always check **stock and the LCSC number before** falling in love with a chip.
- The "typical application" circuit in the datasheet is your best friend.
- I used an AI assistant (Claude) to explain things I didn't understand, like how PID tuning and the OSD chip work, and to sanity-check my choices. The choices themselves are mine.

---
###November 22, 2026:
## Journal 2: Finishing the schematic

The SkyLine schematic is finished: 108 parts on one A2 sheet, a clean electrical rules check, and a footprint on every component. Getting there took two rounds: drawing everything, then a review that found mistakes serious enough to destroy the board on first power-up.

<img width="880" height="589" alt="Screenshot from 2026-11-25 11-46-02" src="https://github.com/user-attachments/assets/518cc2ec-d638-48fa-b54e-4213d561d506" />

### Round 1: drawing it

I split the sheet into labelled boxes so it reads like a map: USB, Crystals, Switches, Decoupling, Pressure Sensor, IMU, MCU, OSD, Memory/Blackbox, the power supplies, Battery/ESC and Connectors. Each block was wired from the datasheet's typical application circuit. To keep the sheet readable, I used **net labels** (like `ICM_MISO` or `UART1_TX`) instead of long wires across the page.

<img width="386" height="532" alt="Screenshot from 2026-11-25 11-46-57" src="https://github.com/user-attachments/assets/3d912594-cddb-4546-bb84-d9628fc5d3ba" />

### Round 2: the review that saved the board

Before going near a PCB, I ran KiCad's **ERC** (Electrical Rules Check) and had the schematic reviewed line by line with an AI assistant. The first ERC showed **207 problems**. Most were small, but a few were deadly:

| Problem | What would have happened | Fix |
| --- | --- | --- |
| One wire in the OSD block joined **GND to +5V** | Short circuit the moment power is applied | Deleted that wire |
| Decoupling caps wired **in series** with the MCU power pins | MCU, flash and OSD get no power | Pins straight to 3.3 V, caps to GND |
| 3.3 V regulators fed from the battery rail (8.4 V) | AP2112K (6 V max) and LP5907 burn out | Fed them from 5 V instead |
| The "3.3 V" regulator was set to **5 V** | 5 V on the MCU and gyro | Made it the real 5 V rail |
| Regulator FB pins connected only through a capacitor | Output runs to full battery voltage | Wired FB straight to the divider |
| Labels that didn't match (`ICM_SDO` vs `ICM_MISO`, `USB-DP` vs `USB_DP`) | Gyro and USB not connected at all | Renamed to match |
| UART1 on PA14/PA15, UART3 on PB14/PB15 | Those pins can't do UART on the F405 | Moved to PA9/PA10 and PB10/PB11 |
| Values typed as `1mF` instead of `1uF` | Wrong parts in the BOM | Fixed every value |

<img width="687" height="467" alt="Screenshot from 2026-11-27 10-47-51" src="https://github.com/user-attachments/assets/8f2addf7-68c4-4a39-b94a-63059c32e2ea" />
###November 23, 2026:
### The big redesign: 2S charger → 3S–6S

My first version had a **BQ25883** charger to charge a 2S battery over USB. During the review I realised that doesn't fit a freestyle quad: the chip only handles 2S, USB can't charge a 6S pack in reasonable time, and LiPos need balance charging anyway. So I took it out and switched the whole board to **3S–6S**:

- Battery comes in through the 8-pin ESC connector, with an **SMAJ26A** surge diode and a 10k/1k divider so the MCU can read battery voltage.
- **LMR33630 → 5 V** for the logic, receiver, camera and LEDs.
- **LMR33630 → 10 V** for the video transmitter, switchable from the MCU (PC8) so I can turn the VTX off on the bench.
- USB 5 V feeds in through a Schottky diode, so the board boots on USB alone for setup.
<img width="285" height="270" alt="Screenshot from 2026-11-25 11-49-41" src="https://github.com/user-attachments/assets/89ed4036-bf5e-4e60-8dfe-35dcb0e57b26" />

### Adding the missing features

The first version had MCU pins labelled but nothing attached. I added:

- Connectors for the receiver (ELRS), GPS + compass, VTX, camera, LED strip, buzzer, a spare UART and SWD debug pads
- A status LED and a MOSFET buzzer driver
- I2C pull-ups for the barometer, a BOOT1 pull-down so USB flashing works, and a filter on the MCU's analog supply

<img width="687" height="542" alt="Screenshot from 2026-11-27 12-14-33" src="https://github.com/user-attachments/assets/05105fad-dc89-41a6-9691-6945e48437e1" />

### Footprints

With the schematic clean, I gave every part a footprint: 0402 resistors and small caps, 0805/1206 for the big power caps, 5×5 mm inductors for the regulators, and JST-SH 1 mm connectors for the peripherals. I checked that every footprint's pad numbers match its symbol pins; that's an easy mistake that ruins a board. One catch: my SMAJ26A surge diode was drawn backwards, which would have shorted the battery. I flipped it.
<img width="1357" height="724" alt="Screenshot from 2026-11-25 12-34-01" src="https://github.com/user-attachments/assets/cdd6204a-8540-417e-b250-b1c1e10bdc31" />



### What I learned

- **Run ERC early and often**, and actually read every error.
- Check every chip's **maximum input voltage** against the rail feeding it.
- One pin-map table (pin → job → net name) stops most label mistakes.

---

## Journal 3: PCB layout and layers

Today we laid out the SkyLine PCB: a 4-layer, 36 by 38 mm flight controller for a 30.5 mm stack. It finished with 0 DRC errors and a schematic that matches the board exactly.

### Choosing the layers

We picked 4 layers because the STM32F405 has 64 fine-pitch pins to bring out, the gyro needs a quiet ground, and two switching regulators make noise. The top layer holds the parts and short signals. Inner layer 1 is a solid ground plane with no traces at all. Inner layer 2 carries the long signals, with ground fill around them. The bottom layer holds the connectors. We used JLCPCB's standard 1.6 mm stack-up, where the ground plane sits only 0.2 mm under the top layer, so every top trace has its return path right underneath it.

![SkyLine 4-layer stack-up](images/stackup.png)

### Placement

Before placing anything, we set the outline, the four M3 holes on the 30.5 mm square, and the track widths: 0.15 mm for signals, 0.25 mm for power and 0.5 mm for the battery line. Then we put the MCU in the middle, turned 30 degrees, with each chip next to the pins it uses. The gyro sits away from the regulators, with nothing switching under it. All the JST connectors went on the bottom, facing the edges.

<img width="1366" height="728" alt="Screenshot from 2026-11-27 14-54-23" src="https://github.com/user-attachments/assets/ce6ed502-04af-4400-92d7-ca3a1c2396aa" />


![SkyLine in 3D](images/3D_angle.png)

### Decoupling and the regulators

In our first placement, some capacitors sat 7 to 14 mm from their pins, too far to do their job. We moved each one to touch its pin. On the 5 V regulator, the input capacitor now sits across VIN and GND (from 7.7 mm to 1.9 mm away), the inductor is next to the switching pin, and the feedback resistors sit on the far side, away from the inductor.

![Before: capacitors spread out around the regulators](images/before_v2_top.png)

![After: the 5 V regulator with its parts right at the pins](images/buck_closeup.png)

### Routing and ground

We routed on three layers and never on the ground plane: MCU pins first, then power, then signals, with long signals dropping to the inner layer. Every ground pad has its own via, and 94 stitching vias tie the ground layers together. Our first try put the regulator on the bottom under the MCU, which blocked the MCU's vias. Moving it back to the top let the routing finish.

![All routing layers together](images/all_layers.png)

### Checks

DRC went from 4 errors, 336 parity problems and about 550 silkscreen warnings down to zero. The 4 errors were inside the USB-C footprint, so we fixed them with a rule for that one part. The parity problems all came from an old schematic file. The silkscreen warnings were labels printed on top of pads.


### What we learned

Placement decides everything: good placement made the routing finish, bad placement made it impossible. Next we make the Gerbers and the BOM, and order the first boards.

---

## Journal 4: Getting started with the firmware

### Moving from PCB Design to Firmware

After spending quite some time on the PCB design for SkyLine, it was finally time to move to another important part of the project: the firmware.

So far, most of our work had been designing the flight controller, selecting components, connecting them in the schematic and arranging everything on the PCB. But a flight controller is more than a board with components soldered onto it. It also needs software that tells those components what to do and how to talk to each other. That is where the firmware comes in.

For SkyLine, I planned to use Betaflight. It is one of the best-known firmware projects for FPV flight controllers, so it made sense to explore it and see how I could adapt it to my own board.
###November 25, 2026:
### My First Attempt with Betaflight

At first, I thought I could get most of the firmware work done before the physical board was ready. I began preparing the configuration for my custom flight controller, looking at the microcontroller, the sensor connections and the communication interfaces.

One thing I found interesting was that firmware is not simply about downloading a program and putting it on a board. The firmware needs to know how the hardware is connected: which pins talk to the gyroscope, which connections the receiver uses, and where everything else is connected. So I had to keep the PCB design open while working on the firmware. A small mismatch between the two could cause problems later.

![Part of the Betaflight configuration file for SkyLine](images/config_h.png)
###
### Back to the Hardware

I decided the best thing to do was to finish the PCB and get the physical flight controller ready first. This meant moving from the software side back to the hardware side of the project.

During this process, the link between the two became much clearer to me. The PCB decides how the components are physically connected, while the firmware decides how the microcontroller talks to them. They can't really be treated as separate parts of the project.

###November 28, 2026:
### The Problem I Ran Into

As I continued, I realised there was a limit to what I could do. I could prepare the firmware files on my computer, but I couldn't confirm that anything would actually work without the real flight controller.

It is one thing to set up a gyroscope in the firmware, and another thing to plug in the physical board and see the gyroscope actually responding. The same goes for every other part. I didn't want to spend too much time assuming everything worked when I hadn't tested it on real hardware, so I decided to change my approach.

### Back to the Hardware

I decided the best thing to do was to finish the PCB and get the physical flight controller ready first. This meant moving from the software side back to the hardware side of the project.

During this process, the link between the two became much clearer to me. The PCB decides how the components are physically connected, while the firmware decides how the microcontroller talks to them. They can't really be treated as separate parts of the project.

###November 28, 2026:
### Preparing for the Physical Build

Next, I started preparing for the assembly of the board. I had to think about the components that would go onto the PCB, their positions and how everything would fit together. Even a well-designed PCB still has to be assembled correctly before it can be tested.

I also planned what happens after assembly. The plan is to connect the board to my computer, check that it is detected, install Betaflight, and then work through each part: the gyroscope, barometer, receiver, USB connection and motor outputs. I also want to check that the sensor readings match the way the board actually moves.

I don't expect everything to work perfectly the first time. There may be configuration problems or wrong connections to track down, but that is part of building something from scratch, and it is one of the reasons I find this project so interesting.

![The prepared Betaflight firmware build](images/build_output.png)

### Getting the PCB Ready for Manufacturing

This was where things started to feel real. Until now, everything existed on my computer. I could view the schematic, inspect the layout and even look at the board in 3D, but I didn't have a physical board yet.

To move forward, I generated the Gerber files from KiCad. These files hold everything a PCB manufacturer needs to make the board: the copper layers, solder mask, silkscreen and board outline.

![The Gerber files exported from KiCad](images/gerber_files.png)

I then moved over to JLCPCB, the manufacturer I chose for SkyLine, and uploaded the Gerber files so I could view the board and prepare it for ordering. Seeing the design appear in the JLCPCB preview was a pretty exciting moment. Looking at the board in KiCad is one thing, but seeing it in a manufacturing preview made the whole project feel much closer to reality.
<img width="1366" height="728" alt="Screenshot from 2026-11-29 07-23-37" src="https://github.com/user-attachments/assets/70344c82-2727-41ed-811c-68ffe78c5487" />


### A Small Lesson from This Stage

One thing I learnt is that having a firmware configuration ready does not mean the hardware is ready to run it. I wanted to jump straight into Betaflight, but I needed the physical board to properly test it. Hardware and software development take a lot of back-and-forth. Sometimes you have to go back a stage, make changes and then carry on.

###November 29, 2026:
### Where We Are Now

The Gerber files are exported and uploaded to JLCPCB. The next step is to finish the order and wait for the PCB to arrive. Once it does, I can put the components on, connect it to my computer and finally test the firmware on real hardware.

There is still a lot to do, especially assembly and testing, but we're getting there, one step at a time. Hopefully the next update will have more than screenshots and designs, and I'll be working with the actual board!

<img width="1274" height="718" alt="Screenshot from 2026-11-28 15-36-43" src="https://github.com/user-attachments/assets/ff62e82c-b2f4-45a3-9bd9-539c288e2925" />
<img width="1282" height="718" alt="Screenshot from 2026-11-28 15-37-26" src="https://github.com/user-attachments/assets/dc7f9378-dba2-4b1d-9038-cb414cba6487" />
