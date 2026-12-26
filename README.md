# Dust Monitor

A small solar dust and smoke monitor that you can print and build yourself. It hangs on an outside wall and tells you how much fine dust (PM2.5, PM1 and PM10) is in the air. It sends by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

![The dust monitor: a small case with a solar panel on a wall bracket, and a box for the dust sensor hanging below it](docs/images/hero.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

> [!WARNING]
> **The readings are a guide, not a measurement you can rely on.** Sensors of this kind read too high in humid air, often by a lot in fog and rain. This is not a health or safety device, and not a smoke alarm.

## What it does

- **PM2.5, PM1 and PM10** in µg/m³, every 30 minutes.
- **Runs on sunlight.** The sensor's fan needs far more power than our other sensors do, so it runs for only 45 seconds each time. On cloudy days the monitor slows down by itself.
- **Air from below.** The sensor stands in a box that is open only at the bottom, behind steel mesh, to keep out rain and insects.
- **Easy to clean.** Two screws open the box, and the sensor comes out.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  S[Dust sensor in its air box] -- cable --> A[Solar case]
  A -- LoRa --> R[Home receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [What the numbers mean](#what-the-numbers-mean) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Where to put it](#where-to-put-it) · [Check it](#check-it) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the dust monitor on a wall](docs/images/cutaway.png)

![Exploded view of the dust monitor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. They show the hand-wired version.

## How it works

A small fan in the sensor pulls air past a laser. Each particle scatters some light, and the sensor works out from the flashes how many particles there are and how much they may weigh. The fan needs about 30 seconds until it runs evenly. So the program switches the sensor on, waits 30 seconds, takes the mean of the next 15, and switches it off again.

**The fan runs straight from the battery.** The sensor needs 5 V and up to 100 mA, which is about 170 mA from the battery. That is too much for the XIAO's 3.3 V supply. Two transistors switch the battery on to a small step-up board, which makes the 5 V.

**Damp air reads too high.** Particles take up water and grow, and the laser cannot tell water from dust. The program does not correct for this. A large [study by the US EPA](https://amt.copernicus.org/articles/14/4617/2021/) found that monitors with sensors from the same maker read PM2.5 about 40% too high in most of the USA, and that a correction with humidity helps. A [study in Delhi's winter](https://arxiv.org/abs/2504.06615) found that the errors grow with both dust and humidity. We have not measured ours.

**PM10 is the weakest number.** Sensors like this mostly see fine particles and guess the coarse ones. Road or building dust can be missed.

If no valid message comes from the sensor, or it reports no particles at all, twice in a row, the monitor sends `sensor_fault` instead of a number.

## What the numbers mean

India's air quality index sorts the **mean of 24 hours** like this, in µg/m³ ([table](https://pmc.ncbi.nlm.nih.gov/articles/PMC7397983/table/table-1)):

| | Good | Satisfactory | Moderate | Poor | Very poor | Severe |
|---|---|---|---|---|---|---|
| PM2.5 | 0–30 | 31–60 | 61–90 | 91–120 | 121–250 | above 250 |
| PM10 | 0–50 | 51–100 | 101–250 | 251–350 | 351–430 | above 430 |

One reading of this monitor covers only 15 seconds, so a passing truck or a cooking fire can push it up. Compare the mean of a day. For decisions about health, use the official station near you.

## Parts and cost

The electronics cost about **₹3,860**, plus about ₹700 for printing and assembly, so about **₹4,560** in all. Prices are before delivery, seen in December 2026, so check them before you order. Those marked "est." are our estimates. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **3,859** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| **Plantower PMS7003** dust sensor ([DNA Technology](https://www.dnatechindia.com/SENSORS/pms7003-pm25-sensor-plantower-buy-in-india.html)) | 1 | 1,664 |
| Its transfer board and 8-wire cable. Ask the shop if they come with the sensor | 1 | 150 (est.) |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| Step-up board, 0.9–5 V to 5 V, 600 mA, at most 35 × 18 × 10 mm ([ElectronicsComp](https://www.electronicscomp.com/dc-dc-boost-module-0.9v-5v-to-5v-600ma-usb-step-up-board-5v-output)) | 1 | 53 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| SS8550 PNP transistor, TO-92 ([Quartz Components](https://quartzcomponents.com/collections/newest-products/products/ss8550-pnp-transistor-1-5a)) | 1 | 4 |
| 2N3904 NPN transistor, TO-92 | 1 | 3 (est.) |
| Resistors: 330 Ω, 1 kΩ, 10 kΩ, 100 kΩ | 1 each | 10 (est.) |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| **Printing and assembly** | | **700 (est.)** |
| ASA filament, white, about 320 g | | 350 |
| Stainless screws: M3 × 50 mm pan head with locking (nyloc) nuts (4), M2.5 × 14 mm pan head (3), M2.5 × 10 mm pan head (10), M2.5 × 12 mm countersunk with nuts (4) | | 130 |
| Wall: four stainless 4 × 60 mm **pan head** screws with heads up to 8 mm wide, and 40 mm wall plugs | | 40 |
| Stainless steel mesh with openings of about 1 to 1.5 mm, soft closed-cell foam strip 1 to 2 mm thick, neutral-cure silicone, non-conducting foam tape 2.5 mm thick, soft foam for the pads, insulating (Kapton) tape, cable ties, heat-shrink | | 180 |

**Buy the PMS7003, not the PMS7003M**: on that one the air openings are in another place. The PMS5003 does not fit this box.

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. [`dust_monitor_plates.3mf`](hardware/dust_monitor_plates.3mf) has one whole set, ready arranged. [The STEP file](hardware/dust_monitor.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `wall_bracket` | 1 | 5, solid | Prints lying on its side, which makes the arm strong. Do not turn it |
| `air_box` | 1 | 6, 50% | Prints with its roof on the bed. Do not use fewer walls |
| `air_guide` | 1 | 4, 60% | |
| `base`, `sunshade` | 1 each | 4, 30% | The solar case, shared with other sensors |
| `hood` | 1 | 4, 20% | The new hood, 38.4 mm tall as printed. The older one is 35.4 mm, and the circuit board does not fit under it |
| `tray` | 1 | 3, 40% | |
| `spacer_print_4` | 4 | solid | |
| `wire_sleeve` | 1 | solid | |

Use a 0.4 mm nozzle, 0.2 mm layers and ASA, which stands the sun. **Print it in white.** A dark case heats the battery and the sensor.

## Wiring

You can wire it by hand, as here, or use the [circuit board](#circuit-board). The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad, **and** SS8550 emitter |
| Battery −, through the plug | XIAO BAT− pad |
| SS8550 collector | Step-up board IN+ |
| 10 kΩ | Between SS8550 base and emitter |
| 330 Ω | Between SS8550 base and 2N3904 collector |
| 2N3904 emitter | GND |
| 1 kΩ | Between D6 and 2N3904 base |
| 100 kΩ | Between 2N3904 base and GND |
| Step-up board GND | GND |
| Step-up board OUT+ (5 V) | Dust sensor VCC |
| Dust sensor GND | GND |
| Dust sensor TX | D7 |
| Dust sensor RX, SET, RESET, NC | Nothing. Cut them at different lengths and insulate each one |

**Take the order of the transistor's legs from your seller's data sheet.** E, B and C are in a different order on different types. The colours of the sensor's cable differ too, so follow the names on its transfer board.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

### Cut pin D0 before you join the boards

The Wio-SX1262 radio board has a 10 kΩ resistor from D0 to 3V3, and a small button from D0 to GND. No wire goes to D0 here, but the program parks an unused signal there, and the button could short it. We found this in Seeed's board files, not on real boards.

1. With the USB socket at the top, D0 is the first pin on the left. Cut that one pin of the XIAO flush with its black strip, so that it cannot enter the radio board. If the pin strip is not soldered yet, pull that pin out of it instead.
2. Join the two boards. With no battery and no USB, measure between D0 and 3V3 on the XIAO. **The meter must not show about 10 kΩ.** If it does, the pin still touches.

## Circuit board

The pictures of the board are [at the top of this page](#dust-monitor).

The board replaces the wiring above. The radio boards and the 5 V step-up board are the same bought ones, and the program does not change.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/dust_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, and in [`fabrication`](hardware/pcb/fabrication) the Gerber files, the parts list, the placement file, the schematic and an assembly drawing. Order it with 2 layers, 1.6 mm thick, with a lead-free finish. The shop part numbers are left empty on purpose, because we could not check them. If you change the board, start from the KiCad files. `board.py` places the parts, but its automatic routing comes out differently each time.

**What is different from the hand wiring:** a MOSFET is meant to keep a reversed battery away from the XIAO, a 47 µF capacitor steadies the battery when the fan starts, and D0 is not joined to the radio board. So with this board there is no pin to cut. Never plug the radio board straight onto the XIAO here.

| Plug | For |
|---|---|
| J1 BATTERY, small 2-pin (JST PH) | The cell. **Check + and − with a meter first** |
| J2 SOLAR, 2-pin (JST XH) | The panel |
| J3 HEAT SW, 3-pin (JST XH) | The heat switch, on the two outer pins |
| J5 DUST, 4-pin (JST XH) | The dust sensor: 5V to VCC, G to GND, TX to TX. The fourth pin is empty |
| J4, three holes | The step-up board: IN to IN+, G to GND, OUT to OUT+ |

1. Solder the small parts, or have the board maker do it, then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with the wires through the two inner holes: plus to +. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them to 2 mm or less.
3. Solder two 1 × 7 pin rows for the radio board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Wire the step-up board to J4. It lies beside the board, in the corner of the L.
5. Before the battery comes near, check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it first from USB only, and load the program. Then take the USB off, check the battery's polarity and plug it in.

**Three steel tray screws sit under the board**, with less than half a millimetre to spare. Cut all pins under the board to 2 mm or less, and stick insulating tape (Kapton) over the three screw heads before the board goes in. A pin that touches a screw could cause a short.

The board lies on the tray on 2.5 mm thick foam tape that does not conduct. No screw goes through it, because the battery is underneath. **Do not use cable ties for it:** the tray's slots lie under the board or are blocked from below.

Two pads of soft, non-conducting foam hold it down when the hood is closed:

- **On the flat top of the LoRa board**, about 10 × 12 mm and 7 mm thick, between its two rows of pin tips and at the end away from its button. The gap to the hood's roof there is 5.7 mm in the 3D model.
- **On top of the step-up board**, about 11 mm thick. The gap there is about 9.5 mm in the 3D model, for a board 10 mm high on 2.5 mm foam tape. Many boards are flatter and need a thicker pad.

Measure your own gaps, and take foam 1 to 1.5 mm thicker than each. The pads should touch lightly. If the hood does not close by itself, they are too thick.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**. The dust sensor needs no library.
3. Open `firmware/dust_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

For hand wiring, [cut pin D0](#cut-pin-d0-before-you-join-the-boards) before you join the two boards. Then load the firmware and try everything on the table before you put it in the case.

**The case**

Do all the soldering before the battery comes near. A hot iron or a slipped wire can set a LiPo cell on fire.

1. Lead the **bare ends** of the sensor's cable up through the hole in the case base, and leave about 12 cm with the small plug hanging below. Solder the other ends (or a JST XH plug, for the circuit board).
2. Solder the battery lead to the BAT pads, finish the wiring, insulate every joint with heat-shrink, and fix the boards to the tray, side by side. Hand-wired radio boards take a cable tie through the two slots under them. The step-up board lies on foam tape that does not conduct, with a soft foam pad on top, 1 to 1.5 mm thicker than the gap to the hood's roof. Do not use the slots beside the step-up board: they are blocked from below, and a tie there would press on the battery. The [circuit board](#circuit-board) needs no ties. Put a cable tie on the sensor's cable inside the case, so that a pull does not reach the solder.
3. If the cell's plug does not match yours, change it **one wire at a time**: cut one, join it, insulate it with heat-shrink, and only then cut the other. Both cut at once can touch and short the cell.
4. Tape the battery to the case base with the heat switch touching it, unplugged. Screw the tray over them with the three M2.5 × **14 mm** screws.
5. Stick the LoRa antenna flat inside the hood's long wall. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel, and seal its edge, the wire sleeve and the screws with silicone.

**The air guide**

6. Cut two pieces of steel mesh to fit the two seats of the air guide, and bond them in with a little silicone round the edge. Keep the openings free, and leave no loose wire ends.
7. Stick thin foam strips round the two openings on the mesh side, and one strip between them. They press on the sensor and keep fresh air and used air apart.

**On the wall**

8. Fix the bracket **first**, because the case and the air box cover its screws. Use the four 60 mm pan head screws, in brick or concrete. Plaster alone does not count.
9. Press the four M3 locking nuts into the pockets on top of the arm, with their plastic ring up. A dab of silicone holds them.
10. Put a ring of silicone round the arm's slot. Let the sensor's plug hang down through the slot, and screw the case base on from below with four M2.5 × 10 mm screws.
11. Put a ring of silicone round the slot on top of the air box, and lead the plug through it too. Push the four M3 × 50 mm screws up from inside the box into the nuts. Tighten them gently, crosswise, until you feel the plastic ring grip and nothing moves. Do not use thread glue, which can crack ASA.
12. Plug the cable and the transfer board into the sensor. Slide the sensor up into the front pocket, **with its two air openings down** and its socket towards the wall. The sensor's metal shell is joined to its ground, so no bare wire may touch it.
13. Screw the air guide on with two M2.5 × 10 mm screws. The rib points down. The openings must sit under the sensor's two openings, with the smaller window under the inlet.
14. **Check the battery's + and − with a meter before you plug it in, even if the plug fits.** These plugs are sold with either wire order, and the wrong one can destroy the board and overheat the cell. Then plug it in and close the hood with four M2.5 × 10 mm screws, each with a dab of silicone.
15. Pull firmly on the case and on the air box. Nothing may move.

## Where to put it

- **On a wall that gets sun for some hours**, best in the morning. It needs more sun than our other sensors.
- **Never above people, a path or a street**, because nothing but its screws holds it.
- **1.5 to 3 m up**, in moving air, and not in a corner. The sensor's maker asks for at least 20 cm above the ground.
- **Away from the kitchen exhaust, an incense stand, a generator or a parked car**, unless that is what you want to know about.
- **Not in spray**: not beside a garden sprinkler, a cooling tower or an AC outlet that drips.

## Check it

1. Connect the battery. After the first measurement, about a minute later, the receiver shows a PM2.5 number.
2. Blow out a match about 30 cm below the box, just before a measurement. The number should jump, and fall again at the next one or two.
3. For a week, compare the daily mean with the nearest official station, on dry days. If yours is always higher by about the same share, set `scale_per_mille`: 850 shows 85% of what the sensor says. This does not correct for damp days.
4. After the first heavy rain, open the air guide. The sensor should be dry.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. Open the card's settings and give it a name. The receiver can also warn when the dust passes a limit that you choose there.

| Setting | At first | What it does |
|---|---|---|
| **Time between readings** (`period_s`) | 1800 s | Each reading costs about 2 mAh. Below 30 minutes, the battery runs down on cloudy days |
| **Scale** (`scale_per_mille`) | 1000 | Corrects all three numbers, in thousandths, after a comparison |

It reports:

| Name | Meaning |
|---|---|
| `pm2_5` | Dust up to 2.5 µm, in µg/m³. The number to look at |
| `pm1` | Dust up to 1 µm |
| `pm10` | Dust up to 10 µm, a rough guess |
| `sensor_fault` | Two measurements in a row failed, so look at the cable, the fan and the 5 V. The dust numbers are then left out |
| `battery_mv`, `charging`, `battery_low` | Its battery |

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set scale_per_mille 850`. Close the Serial Monitor and the sensor starts again with them.

The dust sensor works only with the battery connected, not from USB alone.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 30}` | `00 01 90 1C` | Minutes between readings, 1 to 720. Below 30 the battery runs down |
| `{"scale_per_mille": 850}` | `00 06 A4 0D` | Shows 85% of what the sensor says |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked.

## Battery life

**These are estimates. Nothing has been measured.** They use the maker's highest current, 100 mA at 5 V, and an efficiency of 85% for the step-up board.

| | mAh a day |
|---|---|
| Use, a reading every 30 minutes | about 104 |
| Use, a reading every hour | about 53 |
| Gain on a sunny day (4.5 hours of full sun) | about 240 |
| Gain on a cloudy day (2 hours) | about 110 |
| Gain on a very dark day (0.7 hours) | about 40 |

So a sunny day should refill more than two days' use, and an ordinary cloudy day about one. When the battery falls below 3.75 V, the monitor measures only once an hour. Below 3.5 V it stops and waits for the sun. From a full battery that gives **about six days without any light**, and longer with a little. Several dark weeks in the monsoon can still stop it.

The heat switch stops charging above 40 °C, so on hot afternoons the panel's best hours can be lost. A wall in full shade does not work.

To charge by USB, take the hood off in a dry place. The heat switch does not stop charging by USB.

## Limits and cautions

- **Not for decisions about health or safety.** It is not a smoke alarm, and it does not notice gases such as carbon monoxide.
- **Too high in damp air.** In fog, rain and early mornings, do not trust the number. See [How it works](#how-it-works).
- **Made for indoor use.** The maker describes the PMS7003 as a sensor for common indoor places and asks for protection outdoors. The air box is ours, and nobody has tested it in rain, dust storms or salt air. The sensor's limits are −10 to 60 °C.
- **It wears out.** The maker states a mean life of at least three years. Fluff and spiders can block the mesh: look every two months, and brush it clean. Do not open the sensor or look into it when it runs, because there is a laser inside.
- **It must not fall.** It weighs about 400 g. Check the screws after storms and twice a year.
- **Strength is only a calculation.** Every figure is an estimate for ASA at 60 °C, as times the strength it needs. We aimed for at least 2. This is no physical test.

  | Load | Part | Estimate |
  |---|---|---|
  | Someone pushes down on the case with 10 kg | Bracket | 3.9 |
  | Case pushed sideways / pulled from the wall with 10 kg | Bracket | 3.7 / 3.4 |
  | Air box pushed sideways / pulled from the wall with 10 kg | Bracket | 3.5 / 3.4 |
  | Own weight for 10 years | Bracket | 8.6 |
  | Knock at the bottom edge with 10 kg, side / front to back | Air box | 3.0 / 2.7 |
  | 10 kg hanging on it | Air box | 3.7 |

  The screws, the wall, the plugs, shaking, sunlight on the plastic and poor prints were not checked.
- **Battery.** Do not use a swollen, dented or unprotected cell. In hot, still sun the case may reach 50 °C or more, which ages the cell, so look at it twice a year and replace it when it swells, or after two years. Nothing stops it from charging below 0 °C, which harms the cell, so do not use it where it freezes.
- **The case** sheds rain but is not sealed against standing water or a water jet.
- **Lightning.** Do not make it the highest point, and stay away from it in a storm.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the dust monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 220 x 130 x 175 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- The readings beside an official station for a year, in dry heat, in the monsoon and in winter smog.
- Whether the box changes the reading: air drawn in twice, heat, wind across the bottom.
- Rain driven by wind, dust storms and insects.
- The real current of the fan, the start of the step-up board on a low battery, and a cloudy fortnight.
- The bracket and the air box with real loads, heat and shaking.
- The circuit board, which nobody has made yet.

**Improve**

- Add a humidity sensor and correct for damp air, or dry the air with a small heated inlet.
- Use a dust sensor made for outdoors, with a data sheet that covers it.
- A larger panel and cell, so that it can measure every ten minutes.
- One circuit board with its own certified radio module and the step-up converter on it, coated against damp.
- A second holder or a safety cord, so that a loose screw cannot let it fall.
- Measure the cell's temperature, and stop charging when it is too cold or too hot, by USB as well.
- A watchdog that restarts the program when it hangs, and a factory key of its own for every unit.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| Measuring dust | India's CPCB rules for ambient air monitoring, EN 16450 for automatic instruments, CEN/TS 17660-2 for low-cost dust sensors, the US EPA's performance targets for PM2.5 sensors |
| Laser inside the sensor | IEC 60825-1, from the sensor maker's papers |
| Water and dust | IEC 60529 (IP rating) |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Electrical safety and EMC | IEC 62368-1, EN 301 489 |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/dust_monitor`](firmware/dust_monitor) | The program. `dust_monitor.ino` and `dust_math.h` are about the dust sensor. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too. The 3D models of standard parts in the circuit board's STEP file come from KiCad's library (CC BY-SA 4.0 with an exception for designs).
