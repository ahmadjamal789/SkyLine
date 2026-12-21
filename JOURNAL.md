---
title: "SkyLine"
github: "https://github.com/ahmadjamal789/SkyLine"
description: "SkyLink is a 4-layer flight controller for FPV drones and multirotors with an ExpressLRS (ELRS) 2.4 GHz receiver built onto the board. Normally the receiver is a separate module wired to the flight controller. SkyLink puts the radio, the flight computer and the power system on one 30.5 × 30.5 mm board, which saves weight, wiring and failure points.\n\nThe project builds on an earlier flight controller design and adds RF circuit design and controlled-impedance layout, which are new skills for this series."
created_at: "2026-11-19"
total_time: "43h 24m"
---

# November 25, 2026: Hunting for components
<!-- fabricate:entry 3905 -->

I'm building SkyLine, my own flight controller for a 5-inch FPV freestyle quad. It's 
built around an STM32F405 and runs on a 3S–6S battery.
 


![](https://fabricate.hackclub-assets.com/8febdc7ee1bfd6c7de50fedaaeb25aef1a81cc7c25dc35b386c3086ac84a1aa0/image-png/image.png)



This is the second flight controller I am building. 
It reads the gyro thousands of times a second, runs PID loops, takes stick commands from the receiver, and tells four ESCs how fast to spin the motors. Then I asked myself which of those parts I could design.

Two early decisions:
• The ESC stays separate. Most FPV builds stack the FC on top of a 4-in-1 ESC. Putting 4 × 40 A of motor drivers on my first board was too much, so my FC talks to a commercial ESC through one 8-pin cable.

• F405, not H7. I first looked at the STM32H743 (faster, more pins). For a first freestyle board, the F405 is what most Betaflight boards use. It has plenty of UARTs and timers, and firmware support is everywhere.

![](https://fabricate.hackclub-assets.com/1d50653a71e33e7879b2b9177575257b23a2ceb7565b37d4624e28676c635ff9/image-png/image.png)


The parts list I came up with
I split the board into blocks and picked one chip for each job. Every part had to be on LCSC, so JLCPCB can assemble it.

THE PARTS;
Brain
•STM32F405RGT6 (LQFP-64) → 168 MHz, 6 UARTs, the standard Betaflight F4 chip

Gyro + accelerometer
•ICM-42688-P → Low noise, current favourite on modern FCs, fast SPI

Barometer
•BMP580 → Newer and more precise than the BMP280

Blackbox memory
•W25Q128JV (16 MB flash) → Logs flight data for tuning

On-screen display
•AT7456E → Puts battery voltage and flight time on analog video

5 V / 10 V supplies
•LMR33630 buck regulators (×2) → Up to 36 V in, so they survive a 6S battery

3.3 V supplies
•AP2112K (MCU) + LP5907 (gyro) → The low-noise LP5907 gives the gyro its own clean rail

USB 
•16-pin USB-C  → For configuring and flashing

Crystals
•25 MHz main, 32.768 kHz RTC → Accurate clocks for the MCU

Buttons
•TS-1088 tactile switches → Reset and BOOT (to flash firmware over USB)

![](https://fabricate.hackclub-assets.com/c9543f658b7ac84f0a318836fd28385f397f246f7d97c1566f36de2ca41b8a3d/image-png/image.png)


How I actually searched

For each block I did the same three steps:
1.  Find the chip on LCSC by function ("6-axis IMU", "buck converter 36V") and check stock. If a part shows "0 in stock" or isn't JLCPCB-assemblable, it's useless to me.
2.  Open the datasheet and look for the "typical application" circuit. That page tells you every resistor and capacitor the chip needs around it.
3.  Save the LCSC number (like C1850418 for the ICM-42688-P), because that number is what JLCPCB uses to place the part.
![](https://fabricate.hackclub-assets.com/e82c7b52ea64e6f2d0fe4b8ed459fc12fbc0ebcab53ae93d3f71a7263f65d851/image-png/image.png)

![](https://fabricate.hackclub-assets.com/7a52989d5f221d588f47c7942f27bc1fc82e989507df6050c39fae7bed3228ee/image-png/image.png)



Decisions that took the longest
Barometer: BMP580 vs BMP280. Both were in stock. The BMP280 is older and on tons of boards. The BMP580 is newer, more precise and lower noise, and the price difference was tiny. I went with the BMP580.
Can JLCPCB even place TI parts? I was worried that Texas Instruments chips (the LMR33630 and the LP5907) wouldn't be available for assembly. I checked each one on LCSC: they have stock and C-numbers, so they're fine.

![](https://fabricate.hackclub-assets.com/4890e6dc66a642585cb207a05fe6a05a6b7c09dc902201dd4bbf588ad2199943/image-png/image.png)


Getting the parts into KiCad
Finding a part is only half the job. KiCad needs three things for each one: a symbol (for the schematic), a footprint (the copper pads on the PCB) and a 3D model (to check fit). I used the easyeda2kicad tool, which downloads all three straight from an LCSC number.
easyeda2kicad --full --lcsc_id=C1850418
![](https://fabricate.hackclub-assets.com/20ba3901082192c169c586fc1072c14666d545dce46d03bad90f7f6f6fc91aa9/image-png/image.png)


It didn't all go smoothly:
• 403 errors. Some downloads failed with "403 Forbidden", which meant the server refused the request. I retried later and got some of them; for the rest I made the symbols by hand.
• Missing symbols. A few parts (like the AT7456E OSD chip) had no usable symbol, so I built one in KiCad's Symbol Editor from the datasheet pin table.
• Libraries everywhere. I ended up with several libraries (lcsc-flight, lcsc-SkyLine, FPV). Next time I'll keep one project library from day one.
![](https://fabricate.hackclub-assets.com/1705eafb960b286bdf48674453c1551936aece1d10f09fb280e77aed2679bd94/image-png/image.png)


What I learned
• Picking parts is design work. Every choice (battery voltage, regulator, gyro) changes the rest of the board.
• Always check stock and the LCSC number before falling in love with a chip.
• The "typical application" circuit in the datasheet is your best friend.
• I used an AI assistant (Claude) to explain things I didn't understand, like how PID tuning and the OSD chip work, and to sanity-check my choices. The choices themselves are mine.

![](https://fabricate.hackclub-assets.com/da0fa921273864f895ef31337df51a638e2aeb331a4bc6ec7d89d7764a975185/image-png/image.png)

Next: wiring it all up in the schematic, and the bugs I found when I reviewed it.

**Total time spent: 7h**

# November 27, 2026: SCHEMATICS !!!
<!-- fabricate:entry 4003 -->

The SkyLine schematic is finished: 108 parts on one A2 sheet, a clean electrical rules check, and a footprint on every component. Getting there took two rounds: drawing everything, then a review that found mistakes serious enough to destroy the board on first power-up.

![](https://fabricate.hackclub-assets.com/76c009daad8551329792cc4e64c01537763a62d6d5572cccc494ad9c662f8057/image-png/Screenshot%20from%202026-11-25%2011-46-02.png)

Round 1: drawing it
I split the sheet into labelled boxes so it reads like a map: USB, Crystals, Switches, Decoupling, Pressure Sensor, IMU, MCU, OSD, Memory/Blackbox, the power supplies, Battery/ESC and Connectors. Each block was wired from the datasheet's typical application circuit. To keep the sheet readable, I used net labels (like ICM_MISO or UART1_TX) instead of long wires across the page.

![](https://fabricate.hackclub-assets.com/86732b884e12209a70846172b469a1856ea324532d4fb49a3a0fd1939b12b8c5/image-png/Screenshot%20from%202026-11-25%2011-46-57.png)


![](https://fabricate.hackclub-assets.com/b289261be43d7e0fd2466d05ac43dbd8bb259c7e4f7794603e3182aae554f19a/image-png/Screenshot%20from%202026-11-25%2011-47-14.png)

![](https://fabricate.hackclub-assets.com/e3dd4806854c424114676e69f324a660a13739e237d9e887a57073e99d2ba5c1/image-png/Screenshot%20from%202026-11-25%2011-48-00.png)


Round 2: the review that saved the board
Before going near a PCB, I ran KiCad's ERC (Electrical Rules Check) and had the schematic reviewed line by line with an AI assistant. The first ERC showed 207 problems. Most were small, but a few were deadly:
Problem
What would have happened
Fix
One wire in the OSD block joined GND to +5V
Short circuit the moment power is applied
Deleted that wire
Decoupling caps wired in series with the MCU power pins
MCU, flash and OSD get no power
Pins straight to 3.3 V, caps to GND
3.3 V regulators fed from the battery rail (8.4 V)
AP2112K (6 V max) and LP5907 burn out
Fed them from 5 V instead
The "3.3 V" regulator was set to 5 V
5 V on the MCU and gyro
Made it the real 5 V rail
Regulator FB pins connected only through a capacitor
Output runs to full battery voltage
Wired FB straight to the divider
Labels that didn't match (ICM_SDO vs ICM_MISO, USB-DP vs USB_DP)
Gyro and USB not connected at all
Renamed to match
UART1 on PA14/PA15, UART3 on PB14/PB15
Those pins can't do UART on the F405
Moved to PA9/PA10 and PB10/PB11
Values typed as 1mF instead of 1uF
Wrong parts in the BOM
Fixed every value


![](https://fabricate.hackclub-assets.com/e8bde7097440c2c90db6ed6564c0551a9d30ff7dd45e77335a2aa43d15998dbd/image-png/image.png)


![](https://fabricate.hackclub-assets.com/a3043a799be7ddf49677e2b439f5315a7b0f8e3dac3829ad2b22e60706f61bb5/image-png/image.png)

Lesson: KiCad only connects wires at their ends. A power symbol dropped in the middle of a wire, or two labels with slightly different spellings, look connected but aren't.
The big redesign: 2S charger → 3S–6S
My first version had a BQ25883 charger to charge a 2S battery over USB. During the review I realised that doesn't fit a freestyle quad: the chip only handles 2S, USB can't charge a 6S pack in reasonable time, and LiPos need balance charging anyway. So I took it out and switched the whole board to 3S–6S:
• Battery comes in through the 8-pin ESC connector, with an SMAJ26A surge diode and a 10k/1k divider so the MCU can read battery voltage.
• LMR33630 → 5 V for the logic, receiver, camera and LEDs.
• LMR33630 → 10 V for the video transmitter, switchable from the MCU (PC8) so I can turn the VTX off on the bench.
• USB 5 V feeds in through a Schottky diode, so the board boots on USB alone for setup.


![](https://fabricate.hackclub-assets.com/fe97afc12640183f228e20ffa1c968c62a36ce7a9bc7e6b0d71ba9be700b78c9/image-png/Screenshot%20from%202026-11-25%2011-50-02.png)
![](https://fabricate.hackclub-assets.com/d25da9b2bb4da869826240910d5c7809bf1bb34223db8d7c94e93ba85516478c/image-png/Screenshot%20from%202026-11-25%2011-50-17.png)

Adding the missing features
The first version had MCU pins labelled but nothing attached. I added:
• Connectors for the receiver (ELRS), GPS + compass, VTX, camera, LED strip, buzzer, a spare UART and SWD debug pads
• A status LED and a MOSFET buzzer driver
• I2C pull-ups for the barometer, a BOOT1 pull-down so USB flashing works, and a filter on the MCU's analog supply
![](https://fabricate.hackclub-assets.com/6f85c72efde1d2d7a28418d8a1775f39bb9b729a53f1d9437580da9f43bffebe/image-png/Screenshot%20from%202026-11-25%2011-51-20.png)


![](https://fabricate.hackclub-assets.com/cb42c212f228892972d876b24572c342fdfd0095675512bea45ac9eaac2c39ee/image-png/image.png)

Footprints
With the schematic clean, I gave every part a footprint: 0402 resistors and small caps, 0805/1206 for the big power caps, 5×5 mm inductors for the regulators, and JST-SH 1 mm connectors for the peripherals. I checked that every footprint's pad numbers match its symbol pins; that's an easy mistake that ruins a board. One catch: my SMAJ26A surge diode was drawn backwards, which would have shorted the battery. I flipped it.


![](https://fabricate.hackclub-assets.com/35e89380662c406d868db25d6520f1af41683df3913ab6c834e55c648f140ab0/image-png/image.png)

Firmware so far
To be ready for the first power-up, I set up an STM32CubeIDE test project. It reads the ELRS receiver (CRSF protocol), checks the gyro and flash chip, measures the battery, and spins the motors with DShot600 (props off!). The firmware pins match this schematic.


![](https://fabricate.hackclub-assets.com/e9699ff9196b6676854cb694469908b9b179ed889c390376812111b1ca3a79c3/image-png/image.png)

[VIDEO (optional): scrolling through the finished schematic, block by block]
What I learned
• Run ERC early and often, and actually read every error.
• Check every chip's maximum input voltage against the rail feeding it.
• One pin-map table (pin → job → net name) stops most label mistakes.
Next: PCB layout. Placing the parts on a 30.5 mm mounting pattern and routing the power and gyro carefully.

**Total time spent: 16h 36m**

# November 28, 2026: Finished the layout and Routing !!!
<!-- fabricate:entry 4105 -->

Today we laid out the SkyLine PCB: a 4-layer, 36 by 38 mm flight controller for a 30.5 mm stack. It finished with 0 DRC errors and a schematic that matches the board exactly.
Choosing the layers
We picked 4 layers because the STM32F405 has 64 fine-pitch pins to bring out, the gyro needs a quiet ground, and two switching regulators make noise. The top layer holds the parts and short signals. Inner layer 1 is a solid ground plane with no traces at all. Inner layer 2 carries the long signals, with ground fill around them. The bottom layer holds the connectors. We used JLCPCB's standard 1.6 mm stack-up, where the ground plane sits only 0.2 mm under the top layer, so every top trace has its return path right underneath it.
![](https://fabricate.hackclub-assets.com/0c9ed30bb230446bf60cb9232df77064391da26096262dadbc7c77b68ca34164/image-png/Screenshot%20from%202026-11-25%2012-34-01.png)

 
Placement
Before placing anything, we set the outline, the four M3 holes on the 30.5 mm square, and the track widths: 0.15 mm for signals, 0.25 mm for power and 0.5 mm for the battery line. Then we put the MCU in the middle, turned 30 degrees, with each chip next to the pins it uses. The gyro sits away from the regulators, with nothing switching under it. All the JST connectors went on the bottom, facing the edges.

![](https://fabricate.hackclub-assets.com/e77128c92438af85c19294870798e71b522e57dd3b6c37bcd57c1139a2b3e06a/image-png/Screenshot%20from%202026-11-25%2012-35-53.png)
![](https://fabricate.hackclub-assets.com/0e799f90110e33718a1764af3e3ab327c18593cecbe5e717ee17fec87e014556/image-png/image.png)

 
Decoupling and the regulators
In our first placement, some capacitors sat 7 to 14 mm from their pins, too far to do their job. We moved each one to touch its pin. On the 5 V regulator, the input capacitor now sits across VIN and GND (from 7.7 mm to 1.9 mm away), the inductor is next to the switching pin, and the feedback resistors sit on the far side, away from the inductor.
 
![](https://fabricate.hackclub-assets.com/6bae054116d3b498f03347fbe40d0538fb241b81a25f85f81e23ffd7ae281f92/image-png/image.png)

 
Routing and ground
We routed on three layers and never on the ground plane: MCU pins first, then power, then signals, with long signals dropping to the inner layer. Every ground pad has its own via, and 94 stitching vias tie the ground layers together. Our first try put the regulator on the bottom under the MCU, which blocked the MCU's vias. Moving it back to the top let the routing finish.
 
![](https://fabricate.hackclub-assets.com/44540627d6860e363fea12457bab48b53dede7159df12d9b567d71e222442807/image-png/Screenshot%20from%202026-11-28%2015-35-17.png)

![](https://fabricate.hackclub-assets.com/f374e5d3380625f6ddb1d91441b99ded6c30fc19c65a1fe7572600591fde311a/image-png/Screenshot%20from%202026-11-28%2015-34-37.png)


Checks
DRC went from 4 errors, 336 parity problems and about 550 silkscreen warnings down to zero. The 4 errors were inside the USB-C footprint, so we fixed them with a rule for that one part. The parity problems all came from an old schematic file. The silkscreen warnings were labels printed on top of pads.

![](https://fabricate.hackclub-assets.com/7bf23b7cd8a276fbf96cff2b5bad9be09867a444bb57ee5e4c8257fe78d594af/image-png/Screenshot%20from%202026-11-28%2015-36-43.png)
![](https://fabricate.hackclub-assets.com/094e7170abd3093445f8627f7f75a8aa6a010bfbea212ddc5c5ccea9a2eef6ff/image-png/Screenshot%20from%202026-11-28%2015-37-26.png)
![](https://fabricate.hackclub-assets.com/8130e5ffa98d520d02d5c2ac53b4644f876b4248cbaa383d0affc731a5bbdc8e/image-png/Screenshot%20from%202026-11-28%2015-37-54.png)

What we learned
Placement decides everything: good placement made the routing finish, bad placement made it impossible. Next we make the Gerbers and the BOM, and order the first boards.


![](https://fabricate.hackclub-assets.com/5218b660c8377ff0b1a46ea028ab5b7c2a4dcf36718a91b011fc7c250ad4dfe7/video-mp4/rrr.mp4)

**Total time spent: 8h 18m**

# November 28, 2026 (entry 2): Firmware and Ordering the PCB
<!-- fabricate:entry 4171 -->

GETTING STARTED WITH THE FIRMWARE

Moving from PCB Design to Firmware
After spending quite some time working on the PCB design for SkyLine, it was finally time to move to another important part of the project: the firmware.
So far, most of our work had been around designing the flight controller, selecting components, connecting them in the schematic and arranging everything on the PCB.The flight controller also needs software that tells those components what to do and how to communicate with one another.

![](https://fabricate.hackclub-assets.com/065d35c4650fa9ed4d7d55e89f1ece85c65e73e48ec6a5d1adcb7cc5b09a38bb/image-png/image.png)

For SkyLine, I planned to use Betaflight. It is one of the well-known firmware projects used in FPV flight controllers, so it made sense to explore it and see how I could adapt it to work with my own board.
![](https://fabricate.hackclub-assets.com/e131f6d71325db77c80bd45adf1294cbd92c277dd21757b0d0fbbac9323f7ef9/image-png/Screenshot%20from%202026-11-27%2015-08-51.png)

I thought I could get most of the firmware work done before the physical board was ready.
I figured out that I have to get the flight controller before I can use the software.
but I still generated the code from STM32CubeMX




I could prepare firmware files and work on the configuration using my computer, but I couldn't properly confirm that everything would work without the actual flight controller.
It is one thing to configure a gyroscope in the firmware, but it is another thing to connect the physical board and confirm that the gyroscope is actually communicating correctly.
The same applies to the other components. Without the board, I couldn't properly check the real connections or confirm that the firmware was behaving as expected.
I didn't want to spend too much time assuming everything was working when I hadn't tested it on the actual hardware.
At this point, I decided that the best thing to do was to focus on completing the PCB and getting the physical flight controller ready first.
This meant moving from the software side back to the hardware side of the project. I needed to make sure the PCB was ready for manufacturing and that the components could be properly assembled.
There is a connection between both sides of this project that became much clearer to me during this process. The PCB determines how the components are physically connected, while the firmware determines how the microcontroller interacts with those components.
They cannot really be treated as completely separate parts of the project.
 
 
Preparing for the Physical Build
The next step was preparing for the physical assembly of the board.
I had to think about the components that would go onto the PCB, their positions and how everything would fit together. This is important because even a well-designed PCB still needs to be assembled correctly before it can be tested.
I also started thinking about the testing process that would come after assembly. I wanted to be able to connect the board to my computer, install the firmware and check whether the different parts were communicating properly.
This would give me a much better idea of how the design was performing in real life instead of relying only on what I could see on the computer.
What Happens After Assembly?
Once the board is assembled, the plan is to install Betaflight and begin checking the hardware.
I will start by connecting the flight controller to my computer and checking whether it is detected correctly. From there, I can work through the different components and confirm that they are communicating with the firmware as expected.
Some of the things I want to check include the gyroscope, barometer, receiver connections, USB communication and motor outputs.
I also want to check the board's orientation and make sure the sensor readings correspond correctly to the physical movement of the board.
Of course, this will be a gradual process. I don't expect everything to work perfectly on the first attempt. There may be configuration problems, incorrect connections or other issues that I will need to investigate.
That is part of building something from scratch, and it is also one of the reasons I find this project interesting.
 

One thing I learnt during this stage is that having a firmware configuration ready does not automatically mean the hardware is ready to run it.

I initially wanted to move quickly into Betaflight, but I realised that I needed the physical board to properly test and validate the configuration.


Although I couldn't complete the physical firmware testing at this point, I now have a clearer idea of what needs to happen next.

For now, the focus is on getting the PCB manufactured and assembled so that I can move from preparing the firmware to testing it on the actual flight controller.

SkyLine is still a work in progress, but each stage is bringing the project closer to becoming a physical device.

The next exciting part will be seeing the board come together, connecting it to the computer and finding out how well the hardware and firmware work together.





I generating the Gerber files from KiCad. These files contain the information a PCB manufacturer needs to produce the board, including the different copper layers, solder mask, silkscreen and board outline.


After exporting the files, I moved over to JLCPCB, which is the manufacturer I chose for producing the SkyLine PCB. I uploaded the Gerber files to the platform so that I could view the board and prepare it for ordering.
![](https://fabricate.hackclub-assets.com/a5ea53394de1e128bcc6a2761af2be93bcbb1b4c3387c6567c9075f39cf961fb/image-png/image.png)



Seeing the design appear on the JLCPCB preview was a pretty exciting moment. It was one thing to look at the board inside KiCad, but seeing it in a manufacturing preview made the whole project feel much closer to reality.
 

![](https://fabricate.hackclub-assets.com/851238ed7fac52f826d0e8a825ed25a380328a20f57407aec327f11c3e2c875f/image-png/Screenshot%20from%202026-11-27%2015-07-33.png)

At this point, the files have been exported and uploaded. The next step is to complete the ordering process and wait for the manufactured PCB to arrive.

I haven't received the board yet, so the physical assembly and testing are still ahead of me. Once it arrives, I can begin putting the components onto the board and move closer to testing the firmware on the actual hardware.

For now, the SkyLine PCB design has made it to the manufacturing preparation stage, and the Gerber files are already on JLCPCB.

The next major milestone is getting the physical PCB delivered. I'm looking forward to seeing how the design looks outside the computer and finally having something physical to work with.
There is still a lot to do, especially with assembly and firmware testing, but we're getting there, one step at a time!

**Total time spent: 3h 30m**

# December 21, 2026: Made Changes
<!-- fabricate:entry 7195 -->

   So my project was sent back for changes. So I had to make a lot of changes. My board had a lot of issues, like component placements, the placement of the decoupling capacitors. They weren't going to function properly because I they were not placed at the right place. I also did a lot of mistake by putting vias on pads like and also my routing needed a lot of it had a lot of issues.

   So I had to fix my routing, and also I had to change the arrangement of my PCB layout. I had to rearrange everything. So I had to like make the MCU at 0 degrees, unlike as I placed it before. So I was able to fix everything and place everything and make sure it functions. And I also had to check the ERC checker so as to make sure that there are no errors in what I did. I was able to complete the design and fix the problems and also follow the reviewer guidelines. And also my readme had it was AI generated, so I had to rewrite it and edit some part of it.

 
![](https://fabricate.hackclub-assets.com/9777661ec52df759142d9ee47429e929c43c50f9d5b1aae34292a65d947165dc/image-png/image.png)

![](https://fabricate.hackclub-assets.com/46dc0416dcd0a19d4511e08a41a99c6d010696e8990fd757ff1c8964128b774c/image-png/image.png)



And then I went to JLCPCB. To upload the new design.
![](https://fabricate.hackclub-assets.com/7223e6178cf1b42ec80f85929ccd91157d3aa57078c86bcbe508f6286555571b/image-png/image.png)

**Total time spent: 8h**
