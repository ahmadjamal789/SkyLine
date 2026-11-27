# SkyLine – v3 (decoupling re-placed, re-routed, silkscreen and DRC cleaned)

Open `SkyLine.kicad_pro` in KiCad. Keep all the files in this folder together:
`SkyLine.kicad_dru` holds one custom design rule (see "USB-C" below).

## DRC result (Inspect → Design Rules Checker, with "Test for parity" on)

| | v2 (your screenshot) | v3 |
|---|---|---|
| Errors | 4 | **0** |
| Unconnected | 0 | **0** |
| Schematic parity | 336 | **0** |
| Silkscreen warnings | ~550 | **0** |
| Other warnings | – | 18 (library notices only, see below) |

The 18 notices that are left:
- 15 × *"library not found"*: my computer does not have your `lcsc` / `lcsc-flight` / `skyline`
  footprint libraries. On your PC (where those libraries are installed) these go away.
- 3 × *"footprint does not match the library copy"*: on R5, R26 and L2 I moved one
  silkscreen line off a pad. This is harmless. Do **not** run "Update footprints from library"
  on them, or the silk overlap comes back.

## 1. Decoupling capacitors and buck converters
Each part now sits next to the pin it serves (see the table at the end).

**U7 (5 V buck): rebuilt as one tight group** (the "good" picture from the guide):
- C7 (220 nF) sits right across pin 2 (VIN) and pin 1 (GND), so the hot loop is a few mm.
- L1 sits beside pin 8 (SW), so the switching node is short.
- C9 (boot cap) bridges pins 7 and 8; C12 (VCC cap) sits on pin 6.
- R4/R3 (FB divider) are at pin 5, on the side **away from** the inductor.
- R5 (PG pull-up) is at pin 4; C10 (output cap) is under the inductor's output end.

**U12 (10 V VTX buck):** U12 stays where you placed it, with the same arrangement around it as
far as the space allows. C33/C32 input caps are below VIN; C34 boot and C35 VCC are on their pins.
L2 is 6 mm from the SW pin because there is no free room nearer. It is the VTX supply (switched
off when not needed), so this is acceptable, but you can push it closer by hand if you rearrange
the parts above the MCU.

**MCU, sensors, flash, OSD:**
- Every 100 nF cap is on its VDD pin. Many sit directly **under** the pin on the bottom side,
  joined by a via, which is the usual way on 30×30 boards.
- VCAP1/VCAP2, VDDA (with L3) and VBAT caps are at their pins.
- The gyro and baro caps are on their pins. The gyro area on the bottom is kept free.

**Moved to make room:** U8 (3.3 V LDO) moved 4.5 mm on the top side. Its caps moved with it.

## 2. Routing
Re-routed the whole board for the new placement, with the same rules as v2:
- 0.15 mm signals; 0.25 mm power; 0.5 mm battery.
- In1 is a solid GND plane with no traces. In2 carries signals plus GND fill.
- Every GND pad has its own via; 93 GND stitching vias.

## 3. Silkscreen
- Values (100nF, 10K, …) are on the Fab layer only, not printed.
- References are printed (0.8 mm, the board's minimum) only where they fit cleanly, which is
  mostly connectors, switches and the big parts. The small R/C ones are hidden, like on most
  30×30 FC boards. JLCPCB assembly uses the position file, not the silkscreen.
- Silk lines that touched pads or other silk moved to the Fab layer.
- Pin-1 marks: every IC, connector and diode still has one.

## 4. The 4 USB-C errors
These were inside the USB-C footprint itself: its GND/VBUS pads are 0.18 mm from its own plastic
locating pegs (NPTH holes). That is how the manufacturer draws this part, so I did not edit the
footprint. Instead `SkyLine.kicad_dru` has a rule that allows 0.15 mm **for USB1 only**
(File → Board Setup → Custom Rules). Every other part still uses the 0.25 mm rule.

## 5. Schematic parity (the 336)
The schematic in v2 was your old one (with BQ25883, TPS63070, and so on). This is the 3S–6S
schematic, with:
- The SWD header renamed J8 → **J10** to match the board, and the symbol flipped so pin 1 = GND …
  pin 5 = +3.3 V, the same as the footprint. Please check: with the pins flipped, wire your
  ST-Link by the pin numbers (1 GND, 2 RESET, 3 SWCLK, 4 SWDIO, 5 3V3).
- Every footprint field set to the footprint used on the board.
- Mounting holes H1–H4 marked "Not in schematic" on the board.

ERC: 0 errors. The 124 warnings are the same as before (pin-type warnings on power pins and
library notices). None of them are wiring mistakes.

## 6. Common-mistakes checklist
- [x] No traces on the In1 GND plane
- [x] Exposed pads of U7 and U12 have 6 vias each to GND
- [x] Buck input cap at VIN/GND pins, small SW node, boot cap at BOOT/SW
- [x] FB resistors away from the inductor
- [x] Decoupling caps at the pins they serve
- [x] Connectors face the board edge (unchanged from your placement)
- [x] Pin-1 marks on every IC and connector
- [x] No silk on pads, nothing too close to the board edge

## Decoupling distances (pad centre to pin centre; ~1–2 mm means touching)
| Part | Job | Distance |
|---|---|---|
| C7 | U7 input 220 nF | 1.9 mm |
| C9 / C12 | U7 boot / VCC | 1.6 / 1.6 mm |
| R4 | U7 FB | 1.2 mm |
| L1 | U7 SW | 3.5 mm |
| C8 | U7 10 µF bulk | 7.4 mm (the 220 nF carries the fast current) |
| C33 / C32 | U12 input | 3.1 / 4.0 mm |
| C34 / C35 | U12 boot / VCC | 2.3 / 2.9 mm |
| L2 | U12 SW | 6.2 mm |
| C46, C48, C49, C47 | MCU VBAT / VDD | under the pin (via) |
| C45 | MCU VDD 19 | 2.3 mm |
| C40 / C39 | VCAP1 / VCAP2 | 4.1 / 3.0 mm |
| C70 | VDDA | under the pin (via) |
| C1 / C2 | gyro VDD / VDDIO | 1.4 / 3.0 mm |
| C3 / C4 | baro | 1.0 mm / under the pin |
| C60 | flash | 2.4 mm |
| C61 / C63 / C65 | OSD | under the pin / 5.9 / 5.3 mm |
| C5 / C6, C41 / C42 | LDOs | 0.3–3 mm |
