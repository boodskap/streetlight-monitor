# Streetlight Monitor

A small solar box for a lamp post that you can print and build yourself. It tells you when a streetlight stays dark at night, burns in daylight, or keeps going off and on.

![The solar case on a lamp post, held by two steel bands, with its lead going down into a closed box](docs/images/on_a_lamp_post.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

> [!CAUTION]
> **Mains voltage can kill.** The clamp goes round a mains wire, so only a licensed electrician may fit it, with the lamp's supply switched off and tested. Read [Mains safety](#mains-safety) first.

## What it does

- **Watches the lamp's current.** A clamp closes round the outside of one insulated wire. Nothing is cut, and no mains wire enters the case.
- **Knows day from night.** A light sensor looks down through a clear window, where rain and dust hardly reach it.
- **Finds three faults:** dark at night, lit in full daylight, and going off and on more than five times in a night, as a worn-out lamp or driver does.
- **Doesn't call every shadow a fault.** A fault has to last 30 minutes at first. A storm cloud, a passing car or a short power cut is over by then.
- **Says when it can't tell.** If the clamp's circuit or the light sensor fails, it reports that, and doesn't claim that the lamp is fine.
- **Runs on sunlight.** By our calculation the battery alone lasts about [five months](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it. For a town's streets, LoRaWAN is the right choice.

**Where it can help:** towns and cities (streets, parks), housing societies and campuses, industrial estates and ports, highways, car parks, and railway and bus station yards.

```mermaid
flowchart LR
  L[Lamp's insulated wire] -. clamp .-> S[Streetlight monitor]
  D[Daylight] --> S
  S -- LoRa --> R[Receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

> [!WARNING]
> **Never use it to decide whether a wire is dead.** A lamp that shows as "off" can still have full mains voltage on it. It is also not made for lights that people's safety depends on, such as traffic signals, railway signals, airfield, tunnel or emergency lights, and not for places with explosive gas or dust. Its messages can be late or lost.

## Contents

[Mains safety](#mains-safety) · [How it fits together](#how-it-fits-together) · [How it decides](#how-it-decides) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Putting it together](#putting-it-together) · [Fitting it](#fitting-it) · [Readings and settings](#readings-and-settings) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery) · [Limits](#limits) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## Mains safety

Nothing in this design connects to the mains. The danger is in reaching the wire, and in the post itself.

- **Get permission.** The post belongs to a town, a power company, a road authority or a housing society. Only they decide who may work on it.
- **Use an electrician.** Switch the lamp's supply off, lock it so that nobody and no timer can switch it on again, and test that the wire is dead. A streetlight that is dark in the day is usually off only because of its timer.
- **Test the post too, before anyone touches it.** A damaged cable can make a metal post live. If it is, keep people away and call the owner.
- **Clamp an insulated wire only.** Never strip, cut or join a mains wire for this, and never clamp bare metal.
- **Keep the clamp in a closed box:** the post's own junction space with its cover on, or a bought weatherproof box. The clamp is not made for rain. If the cover doesn't close without squeezing a wire, do not use it there.
- **Keep the clamp's lead away from mains wires and terminals.** Its thin insulation is not made to touch them. Give it its own insulating sleeve, its own cable entry with a gland, and tie it down.
- **Buy the right clamp.** The SCT-013-**005** has its load resistor inside. The SCT-013-**000** has none, and its open lead can reach a dangerous voltage.
- **Switch the lamp's supply off before you open the monitor or plug in USB.** If the clamp or its lead were ever damaged, the electronics could become live.

## How it fits together

![Cutaway of the streetlight monitor on a lamp post: battery and radio in the case, the light sensor above its window in the mount, and the lead that goes down to the clamp](docs/images/cutaway.png)

The clamp and the lamp's wire are drawn in the open here so that you can see them. In use they are inside a closed box.

![Exploded view of the streetlight monitor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the inner wires and the antenna are not shown.

## How it decides

It looks once a minute, at the lamp's current and at the light.

| It sees | For | It reports |
|---|---|---|
| Darker than `dark_lux`, and the lamp draws less than `lamp_ma` | `alarm_delay_min` | Lamp fault: dark at night |
| Ten times brighter than `dark_lux`, and the lamp is lit | `alarm_delay_min` | Lamp fault: burning in daylight |
| More than five starts in one night | at once | Lamp fault: going off and on |

All three arrive as `lamp_fault`. `lamp_on` and `light` in the same report tell the first two apart.

- **A fault stays until the lamp is seen doing right.** A dead lamp does not count as mended when the sun rises. A lamp that went off and on has to burn for three hours without a break.
- **The time between dusk and daylight belongs to nobody.** The lamp may be on or off then, so photocells and timers that switch a little early or late raise no alarm.
- After a restart it has forgotten the fault, and finds it again on the next night.

**When many posts on a street report at once,** look at the supply, the fuse or the timer, and not at the lamps.

## Parts and cost

About **₹3,200** for one hand-wired monitor, before delivery and the electrician. Prices were seen in December 2026, and those marked "est." are our estimates. The receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Current clamp **SCT-013-005**, 5 A gives 1 V ([Robozar](https://www.robozar.com/product/sct-013-005-non-invasive-split-core-current-transformer-ac-current-sensor-5a/), or [Probots](https://probots.co.in/sct-013-005-non-invasive-ac-current-sensor-5a-voltage-output.html) at ₹489 + GST) | 440 |
| Light sensor board GY-302 with BH1750 chip ([Robocraze](https://robocraze.com/products/gy-302-bh1750-light-intensity-module), [Hubtronics](https://hubtronics.in/gy-302-bh1750-light-intensity-module)) | 81 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 15 |
| Two resistors 470 kΩ, one 10 kΩ, one ceramic capacitor 1 µF | 10 (est.) |
| PG7 cable gland with nut | 14 (est.) |
| Clear acrylic (PMMA) disc, 16 mm across, 2 mm thick | 20 (est.) |
| About 370 g of ASA filament | 370 (est.) |
| Screws, see below, and two stainless steel bands | 180 (est.) |
| Thin wire, insulating sleeve, heat-shrink tube, neutral-cure silicone, foam tape and a soft foam pad 3 mm thick, cable ties | 120 (est.) |

If the post has no room for the clamp, the electrician also needs a weatherproof box, IP65 or better, with cable glands, about ₹200 (est.).

**Stainless screws**

| Screw | Number | Where |
|---|---|---|
| M2.5 × 10 mm, pan head | 4 | Hood |
| M2.5 × 12 mm, countersunk | 2 | Bridge over the light sensor |
| M2.5 × 12 mm, countersunk, with nuts | 4 | Sunshade |
| M2.5 × 14 mm, pan head | 3 | Tray |
| M2.5 × 20 mm, countersunk | 4 | From below, through the mount into the case |

## Printing

> [!TIP]
> Measure the light sensor board, the solar panel, the gland and the battery before you print, because sellers do not state every size. The bridge suits a GY-302 of about 18.5 × 14 mm.

Print in ASA, which stands the sun, with a 0.4 mm nozzle and 0.2 mm layers. The files already lie the right way up and need no supports by our check. PLA softens in the sun.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls, infill |
|---|---|---|
| `pole_mount` | 1 | **8, 100%** |
| `light_bridge` | 1 | 4, 100% |
| `case_base`, `tray`, `hood`, `sunshade`, `wire_sleeve` | 1 each | 4, 30% |
| `spacer_print_4` | 4 | 4, 100% |

Do not save filament on the mount, because the [strength figures](#limits) are for a solid one. [`all_printed_parts.3mf`](hardware/all_printed_parts.3mf) is a ready plate with everything. A slicer may not take the walls and infill from it, so check them. [`streetlight_monitor.step`](hardware/streetlight_monitor.step) is for changing the parts in a CAD program.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Light sensor VCC | 3V3, not 5V |
| Light sensor GND | GND |
| Light sensor SCL | D6 |
| Light sensor SDA | D7 |
| 470 kΩ, between 3V3 and the midpoint | Midpoint |
| 470 kΩ, between the midpoint and GND | Midpoint |
| 1 µF, between the midpoint and GND | Midpoint |
| Clamp, one wire | Midpoint |
| Clamp, other wire | 10 kΩ, and from there to D0 |

The light sensor's ADDR pin stays empty. The clamp's two wires may go either way round. Cut the 3.5 mm plug off its lead. Before you cut, find the two signal wires with a meter: they go to the plug's tip and sleeve.

> [!IMPORTANT]
> **Cut the XIAO's D0 pin before you join the two boards.** The radio board has a 10 kΩ resistor and a button on D0, which would spoil the clamp's signal.
>
> 1. With the USB socket at the top, D0 is the first pin on the left. Cut it flush with its black strip, so that it cannot enter the radio board.
> 2. Solder the wire from the 10 kΩ resistor to what is left of D0 on the XIAO.
> 3. Join the boards. With no battery, no USB and no clamp connected, measure between D0 and 3V3. If the meter shows about 10 kΩ, the pin still touches.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#streetlight-monitor).

The board replaces the wiring above. The radio boards, the clamp and the light sensor are the same bought ones, and the program does not change. You can still build the monitor by hand instead.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/streetlight_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What it adds to the hand wiring:** a transistor that keeps a reversed battery away from the XIAO, two small capacitors at the supplies, and a protection chip (U3) right at the clamp's plug. That chip is meant to take static and the spikes that distant lightning puts on the lead. It does not help against a direct or near strike. D0 is not joined to the radio board here, so **the XIAO's D0 pin stays uncut**.

| Plug | Socket on the board | What goes there |
|---|---|---|
| BATTERY | JST PH, 2 pins | The cell. Check its plus and minus with a meter all the same |
| SOLAR | JST XH, 2 pins | The panel |
| HEAT SW | JST XH, 3 pins | The heat switch, on the outer two pins |
| CLAMP | JST XH, 5 pins | The clamp's two wires, on the outer pins **A** and **B**, either way round. The middle ones stay empty |
| LIGHT | JST XH, 4 pins | The light sensor: **3V** to VCC, **G** to GND, **CL** to SCL, **DA** to SDA |

The files are in [`hardware/pcb`](hardware/pcb): a KiCad 9 project, a 3D model, and in [`fabrication`](hardware/pcb/fabrication) the files for the board maker, the parts list, the [schematic](hardware/pcb/fabrication/streetlight_monitor_schematic.pdf) and the [assembly drawing](hardware/pcb/fabrication/streetlight_monitor_assembly_drawing.pdf).

**To order,** send `streetlight_monitor_gerbers.zip`: 2 layers, 1.6 mm thick, lead-free finish. The parts list has no shop numbers, because we could not check them. The cost of the board is not in the table above.

**To put it together:**

1. Solder the small parts, or have the board maker do it. Then solder the five sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes, plus to plus. Check that they touch nothing else, and solder the 14 pins and the two wires.
3. Solder two rows of 7 pins for the LoRa board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Cut all pins under the board as short as you can, 2 mm at most. With a meter, check that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and load the program.
6. **Stick insulating (Kapton) tape over the steel heads of the tray's screws.** Two of them are under the board, and on the computer the nearest pins pass them by only about 0.3 mm. A pin that touches one could cause a short circuit.
7. Lay the board on the tray on 2.5 mm thick foam tape that does not conduct. There are no screws, because the battery is right below. Don't use cable ties: the tray's slots can't hold this board, and a tie over the battery would take the room it needs to swell.
8. Stick a pad of soft foam, about 10 × 15 mm, on the flat top of the LoRa board, between its two rows of pins and clear of the sunshade's nuts. The closed hood presses on it and keeps the board down. By our sizes the gap is 5.7 mm, so use a pad about 7 mm thick, but measure yours. It should touch lightly.
9. Unplug the USB cable, check the battery's plus and minus with a meter, and plug it in.

On the computer the board fits the case without touching anything. Measure your radio boards before you order, because the height of their sockets (8.5 mm) and their thickness (1.2 mm) are our estimates.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/streetlight_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

First load the firmware and try everything on the table. **Finish all the soldering before the battery goes into the case.** If you have to change the plug on the battery, cut and join one wire at a time, so that the two never touch.

1. **Bond in the window.** Lay the acrylic disc into its seat in the mount's pocket with a thin ring of neutral-cure silicone, and let it dry. Keep the middle clear. Peel the paper or film off both sides first.
2. **Solder four thin, flexible wires** of about 15 cm to the light sensor: VCC, GND, SCL and SDA. No pins, because there is no room for a plug.
3. **Cut a ring from the 3 mm soft foam** and lay it on the window, with a hole of about 8 mm. It keeps stray light out and presses the board against the bridge.
4. **Put the light sensor on it, chip down,** with the chip over the hole. Screw the bridge over it with the two countersunk M2.5 × 12 mm screws, only hand-tight.
5. **Fit the gland** in the other hole, with its nut inside the pocket. Push the clamp's lead up through it, leave about 15 cm inside, and tighten the gland until the lead does not slip.
6. Keep the small hole in the pocket's floor open, because it lets damp air out.
7. Lead all the wires up through the hole in the case base, and **screw the base to the mount** from below, with four countersunk M2.5 × 20 mm screws. The case closes the pocket. Run a thin line of silicone round the joint to keep rain out.
8. Lead the wires up through the tray's opening. Hand-wired: strap the two radio boards to the tray with a cable tie through the two slots beside them. Leave the two slots at the other end empty, because they are over the battery. Finish all the wiring with the battery out of the case and unplugged, and put heat-shrink tube over each joint.
9. Tape the battery to the base with the heat switch touching it, then screw the tray over them with three **M2.5 × 14 mm** screws. Shorter ones barely grip, and the boards could then shift onto the battery.
10. Stick the antenna flat inside the hood, on the long wall that will be **away from the post**.
11. Screw the sunshade to the hood through the spacers, with four countersunk M2.5 × 12 mm screws and nuts, and lead the panel's wires down through the sleeve. Bond in the panel, and seal its edge, the sleeve and the screws with silicone.
12. **Check the battery's plus and minus with a meter before you plug it in.** They must match the XIAO's battery wires, because JST plugs are sold with either wire order, and the wrong one can destroy the board. Then plug it in and close the hood with four M2.5 × 10 mm screws. A thin screwdriver reaches the two back screws through the two holes in the mount's plate, so do this before the mount goes on the post.

**Test it on the table, without the mains.** Set `alarm_delay_min` to 1 on the receiver's page. Cover the window: `light` should fall below 10, and after a minute or two `lamp_fault` should come, because the clamp sees no lamp. **Then set it back to 30.** An electrician can check the current reading with a lamp of known power.

## Fitting it

> [!WARNING]
> - This is work for the post's owner and a licensed electrician. Read [Mains safety](#mains-safety).
> - Do not climb for it. Work at height and beside traffic is for people who are trained and secured, with the road closed off as the rules ask.
> - **On posts that carry overhead lines, only the power company may work.**
> - **Do not drill into a lamp post.** There are mains cables inside, and a hole weakens the post and lets it rust. Use the bands.
> - Do not fit it to a post that leans, is cracked or has rusted through at its foot.

1. Choose a place **below the lamp**, high enough that nobody walks into it or pulls at it, where the panel gets some hours of sun. In India that is the south side of the post. No lamp or shop window may shine straight up into the light sensor.
2. Hold the monitor in place and check the signal on the receiver's page before you fix it. A steel post weakens the radio on its far side, so turn the case toward the receiver or gateway if you can.
3. Fix the mount with **two stainless steel bands** up to 13 mm wide, one through the upper slots and one through the lower. **Always both.** The channel in the back sits on posts from 48 mm across. Tighten them until nothing moves, and secure them against loosening. On a wall or a solid wooden post without cables in it, use four 5 mm screws instead.
4. Tie the lead to the post no more than 10 cm below the case, and again beside the box, so that a pull never reaches the electronics.
5. **Electrician, with the supply off, locked and tested:** bring the lead into the box through its own gland, in its own sleeve. Close the clamp round **one** insulated live wire that feeds only this lamp, until it clicks. Round live and neutral together it reads nothing. Fasten the clamp and close the box.
6. Switch the supply back on and light the lamp for a few minutes. Write down `current`.

**Then set two numbers:**

- `lamp_ma` to about **40 % of the lamp's current**. A lamp that is dimmed to half at night then still counts as lit, and one that has mostly failed does not. If your lamps dim lower, go below that.
- `dark_lux`, if needed. Look at `light` in the middle of the night, once with the lamp lit and once with it off. Both must be clearly below `dark_lux`. If the lamp's own light or a shop keeps it above, raise `dark_lux`, or a dead lamp may go unnoticed.

| Lamp, for example | Draws about, at 230 V | `lamp_ma` |
|---|---|---|
| LED, 20 W | 0.09 A | 35, better with [more turns](#limits) |
| LED, 40 W | 0.18 A | 70 |
| LED, 90 W | 0.41 A | 165 |
| LED, 150 W | 0.69 A | 275 |

These are worked out for a power factor of 0.95. Your own reading is better.

## Readings and settings

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there. It reports at once when the lamp goes on or off and when a fault comes or goes, and otherwise every half hour.

| Reading | Meaning |
|---|---|
| `lamp_on` | The lamp draws at least `lamp_ma`. It counts as off again below 80 % of that |
| `lamp_fault` | One of the [three faults](#how-it-decides). The receiver warns when this says yes |
| `sensor_fault` | The clamp's circuit or the light sensor gave bad readings three times. That reading is then left out |
| `light` | Light that comes **up from the ground**, very roughly a tenth of the daylight. Good for telling day from night, not as a measurement of light |
| `current` | Of the lamp, in mA |
| `battery_mv`, `charging`, `battery_low` | Its battery |

| Setting | First value | Meaning |
|---|---|---|
| `period_s` | 1800 | Seconds between reports when nothing happens |
| `lamp_ma` | 50 | A lit lamp draws at least this many mA |
| `dark_lux` | 10 | Night is below this |
| `alarm_delay_min` | 30 | Minutes that a fault has to last |

Change the settings on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. A setting sent by radio arrives with the monitor's next report.

**Silence is not good news.** The receiver shows when a sensor has not reported for a long time. Go and look then.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"lamp_ma": 70}` or `{"dark_lux": 20}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour, so a warning can be late when the link is weak. A whole street that switches at the same minute also sends at the same minute, and some of those messages will collide. The next report brings the state again.

## Battery

**Expected life without any sun: about five months.** This is a calculation and not a measurement, from about 400 usable mAh:

| Use | mAh a day |
|---|---|
| The cell's own loss | 0.5 |
| Sleeping | 0.6 |
| The light sensor board and the clamp's two resistors at rest | 0.2 |
| A look every minute | 0.8 |
| About 50 reports | 0.5 |
| **Together** | **about 2.6** |

Sums like these tend to be hopeful, and heat and a weak radio link shorten the life. The panel gives up to 60 mA, so an hour of good sun should be far more than a day's use. Below 3.55 V the receiver says that the battery is low, and below 3.3 V the monitor stops measuring until the sun is back.

Solar charging stops while the battery is above 40 °C, which on a hot day can mean that it charges only in the morning and evening. To charge by hand, take the hood off and use the XIAO's USB-C socket, indoors. The heat switch does not act on USB charging.

> [!WARNING]
> - Do not use a swollen, dented, wet or unprotected cell.
> - Do not charge below 0 °C. The heat switch does not protect against cold.
> - In full summer sun, measure the temperature inside the case before you leave it there for good. Lithium cells usually must not get hotter than 60 °C.

## Limits

- **One lamp for each monitor.** If the wire feeds several lamps, one dead lamp among them may not show.
- **It sees current, not light.** A lamp that draws its current but gives little light, because it is old or dirty, counts as lit.
- **Current range:** about 0.05 to 5 A by our estimate. How exact the clamp is at small currents has not been measured, and it is weakest there. For lamps under 20 W the electrician can lead the insulated wire through the clamp several times. Set `CLAMP_TURNS` in [`config.h`](firmware/streetlight_monitor/config.h) to that number. A clamp that shows more than a few mA with the lamp's supply off needs a higher `NOISE_MA` there.
- **Lamps with a motion sensor** that switch off fully will look as if they were going off and on. This monitor does not suit them. Dimming is fine, if `lamp_ma` is low enough.
- **A broken clamp lead** looks like a dead lamp. That raises a fault at night, but the cause is a different one.
- **No receiver, no message.** Messages need the receiver or gateway, its power and your internet. After a power cut the monitor still runs, but the receiver may not.
- **Heat.** ASA and the battery are good for 60 °C. Under a dark steel lamp in full sun, measure it first.
- **Rain.** The case sheds rain but is not sealed against standing water or a pressure washer.
- **Strength is simulated, not a physical test.** We loaded the mount on a computer with 100 N (about 10 kg) at the case, for solid ASA at 60 °C. The goal was twice the strength it needs:

  | Mount | Pushed down | Pulled away from the post | Pushed sideways |
  |---|---|---|---|
  | On two bands round a post | 7.9 | 3.3 | 3.3 |
  | On four screws | 11.6 | 3.1 | 3.5 |

  A hard tug of 200 N on the lead gave **2.4**, the weakest result. A poor print could already break near these loads. Its own weight for ten years came out at 11. The bands, the screws and what they are fixed to were not checked, nor was the shaking of a post in the wind and traffic over years.
- **Lightning.** A strike near the post can destroy the electronics.
- **Readings to the home receiver** are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the streetlight monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 275 x 255 x 140 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print, the wiring, the clamp at small currents, the light at real posts by night, the radio range beside steel, the battery life, rain, summer heat, and years of wind.

**What to improve**

- Measure the clamp against a good meter from 20 mA to 5 A, and correct each unit in the factory.
- Try it on a real street for a year beside a hand-kept fault list. Count what it missed and what it reported wrongly.
- Measure voltage as well, so that a dead lamp and a dead supply can be told apart, and power and energy can be reported. This brings mains into the product and needs a safety-certified design.
- Judge a whole street together in the software: many at once means the supply, one alone means the lamp.
- Learn each lamp's usual current, so that nobody has to set `lamp_ma`, and warn when it slowly changes.
- A small random delay before reports, so that a street does not send all at once.
- A moulded case with a gasket and a vent, a metal bracket, and a clamp with a double-insulated lead rated for mains surroundings.
- A version that plugs into the lamp's own control socket (NEMA/ANSI C136.41 or Zhaga Book 18). It needs no battery and no clamp, but it is a mains or driver-powered device with its own approvals.
- A cell for high temperatures, or lithium iron phosphate, and a charger with a temperature sensor.
- A different key in each unit, set at the factory, encryption on the home link too, and software updates by radio.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| A sensor clamped to mains wires | IEC 61010-1 and IEC 61010-2-032, for hand-held and clamp-on current sensors |
| Work on the post in India | The Central Electricity Authority's safety regulations, and the owner's own rules |
| Rain and dust | IEC 60529 for the IP rating |
| Heat, shaking and shock | The IEC 60068-2 tests |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |

## In this repository

| Folder | What is in it |
|---|---|
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`hardware/pcb`](hardware/pcb) | The circuit board, not made or tested yet. `board.py` is the short description that the KiCad files were made from |
| [`firmware/streetlight_monitor`](firmware/streetlight_monitor) | The program. `street_logic.h` decides what is a fault, and `light_chip.h` reads the light sensor. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
