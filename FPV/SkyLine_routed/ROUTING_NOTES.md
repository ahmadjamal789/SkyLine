# SkyLine - routed board

Open `SkyLine.kicad_pro` in KiCad 10. All copper is routed on 4 layers. **Every net is connected (DRC: 0 unconnected, 0 clearance, 0 shorts).**

## Design check (DRC) result
| Check | Result |
|---|---|
| Clearance / shorts / track crossing | 0 |
| Unconnected | 0 |
| hole_clearance (4) | Inside the LCSC USB-C footprint (its plastic locating holes sit 0.18 mm from its own pads). Comes from the part, JLCPCB builds it fine. |
| Silkscreen warnings (~210) | Text overlapping pads/each other. Cosmetic: tidy labels before ordering. |
| lib_footprint_issues | Only because your LCSC libraries are not installed on my side. |

## Layer use
- Layer 1 (F.Cu): parts + signals, GND fill
- Layer 2 (In1.Cu): solid GND plane, no traces
- Layer 3 (In2.Cu): signals + GND fill
- Layer 4 (B.Cu): connectors, signals, GND fill
- Every GND pad has its own via to the plane; 74 extra GND stitching vias.

## Track widths
Signals 0.15 mm, power (+5V, +3.3V, +3.3VA, +10V, VBUS, VDDA) 0.25 mm, +BATT 0.5 mm, USB 0.25 mm. Vias 0.45/0.25 mm (power 0.6/0.3 mm).

## Changes I made to your layout
1. Mounting holes moved to a true 30.5 x 30.5 mm pattern (yours were 30.5 x 32.5 mm, which fits no standard frame or ESC stack).
2. Parts nudged away from the moved holes (0.15-1.15 mm): D4, C6, U6, C8, C7, J4, J3, C50, J6, J5, J1, J2 (re-centred), R4 (+0.06 mm, was too close to U8).
3. R26 (OSD reset pull-up) rotated 180 degrees so its two nets do not cross.
4. USB-C locating holes set to non-plated (the footprint had them as plated pads with no copper).
5. Net-class rules fixed: Power clearance was 0.4 mm (impossible with 0.5 mm-pitch chips) -> 0.15 mm; Battery clearance 0.1 -> 0.2 mm, width 0.5 mm; `USB_DN` pattern fixed to `/USB_DN`.

## UART4_RX
Routed last, from MCU pin 15 (PA1) to J4 pin 5. Short pieces of two nearby traces (SPI2_MOSI, UART4_TX) were re-routed locally to make room.

## Not perfect yet (worth knowing)
- A few slow signals (BOOT, RESET, CURR, VBAT_SENSE, LSE_OUT) and the gyro's own SPI pass on layers 3/4 under the gyro. Layer 2 (GND) shields it, so this is acceptable, but a hand clean-up there is a nice-to-have.
- Traces were placed on a fine grid by my router, so some have small jogs. Electrically fine; KiCad's "Optimize track" can tidy them.
