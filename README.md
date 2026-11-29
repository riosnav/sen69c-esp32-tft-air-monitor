# SEN69C Air Monitor

Firmware for a small indoor air-quality monitor built from an **Adafruit ESP32-S3 Reverse TFT Feather** (an
ESP32-S3 microcontroller board with a built-in screen and three buttons) and a **Sensirion SEN69C** sensor module,
connected through Adafruit's SEN6x breakout board. The three boards plug together with cables, with no soldering
(see [What you need](#what-you-need)). It measures particles (PM1, PM2.5, PM4, PM10), carbon dioxide (CO₂), formaldehyde, volatile organic
compounds and nitrogen oxides (as VOC and NOₓ indices), temperature and humidity. It shows them on its built-in
screen with green, amber and red levels, and warns you when the air gets unhealthy. Over Wi-Fi it adds a web page
and can send everything to Home Assistant; without Wi-Fi it works just the same. Its warnings are on the screen
only, without sound, and it is not a smoke or carbon monoxide alarm.

![The monitor's main screen: CO₂ and PM2.5 in large digits, the other gases below them, then temperature and
humidity, all in green](docs/screen.png)

> **Status:** version 1.3.1.
>
> **Made with AI:** the code and documentation were written by an AI, Anthropic's Claude, working in Claude Code.
> The author set the requirements, made the design decisions and tested the monitor on the real hardware.

## Features

- Every value on the built-in 240×135 colour screen, with green / amber / red levels.
- A pop-up alert (which also wakes the screen, and closes by itself after a minute) when a value leaves the
  healthy range; the board's small colour LED shows the overall air quality. *Silence* keeps the screen and LED
  dark at night, by hand or from Home Assistant.
- Trend graphs of the last hour, 24 hours and 7 days for every value.
- A settings menu on the device, worked with its three buttons. Settings survive restarts and power cuts.
- Wi-Fi setup from a phone, no reprogramming: scan the QR code on the screen and pick your network. Up to five
  networks are saved; the monitor joins the strongest one in range.
- A web page on your network with live values (optionally with the sensor's tolerance), trend charts, a CSV
  download of the last 7 days, settings, maintenance and firmware updates over Wi-Fi (confirmed with a button on
  the monitor, and rolled back automatically if an update fails).
- Home Assistant integration: the monitor appears as a device with a sensor for every value, and Home Assistant
  can switch *Silence* on and off.
- Works fully offline; Wi-Fi is optional and everything stays on your network (no cloud).

## What you need

| Qty | Part | Notes |
|---|---|---|
| 1 | [Adafruit ESP32-S3 Reverse TFT Feather](https://www.adafruit.com/product/5691), product **5691** | The microcontroller board with the screen and buttons. Not product 6303, the version for an external antenna. |
| 1 | [Sensirion SEN69C](https://sensirion.com/products/catalog/SEN69C) sensor module, order code **SEN69C-SIN-T** | Sold by electronics distributors such as Digi-Key or Mouser. Not the SEK-SEN69C evaluation kit. |
| 1 | [Adafruit SEN6x Breakout](https://www.adafruit.com/product/6331), product **6331** | Sold "for Sensirion SEN66"; it fits the whole SEN6x family, including the SEN69C. Comes **without** cables or sensor. |
| 1 | [Adafruit JST GH 6-pin cable, 100 mm](https://www.adafruit.com/product/5754), product **5754** | Sensor → breakout. |
| 1 | [STEMMA QT / Qwiic cable, 100 mm](https://www.adafruit.com/product/4210), product **4210** | Breakout → Feather. STEMMA QT is Adafruit's 4-pin plug-in connector, the same as SparkFun's Qwiic; any length works. |
| 1 | USB-C cable that carries **data** | To program the board: USB-A to C or C to C, to fit your computer. Some cables only charge; they won't work for that. |
| 1 | USB charger (5 V) | To power the monitor afterwards; a phone charger is fine. |
| opt. | LiPo battery (3.7 V, 250 mAh or more) with a JST-PH 2-pin plug | Only as a backup for power cuts or moving it around; the monitor is meant to run from USB. Adafruit's own LiPo batteries fit, and have the protection circuit a battery needs against running completely flat; some from other sellers lack it, or are wired the other way round, which can destroy the board. |

No soldering or tools are needed: the Feather comes with loose header pins, which you don't use. A 3D-printable
[enclosure](#enclosure) is optional.

## Assembly

1. Connect the SEN69C to the breakout with the 6-pin JST GH cable.
2. Connect the breakout to the Feather with the STEMMA QT cable. Either of the breakout's two STEMMA QT
   connectors works. This cable also powers the breakout and the sensor from the Feather.

That's all. The connectors are keyed and only fit one way round; push them in fully. Leave the breakout's row of
pin holes empty.

> ⚠️ If you ever wire the breakout with jumper wires instead, connect its `VIN` to the Feather's **3V** pin, never
> to 5 V or USB: its data lines are pulled up to `VIN`, and the ESP32-S3 can be damaged by 5 V.

Where to put it: mount the sensor with its openings facing sideways (not up or down), away from or below the
Feather (whose heat skews the temperature reading), and out of direct sunlight. Without an enclosure, double-sided
foam tape on a piece of card or plastic holds the three boards in place.

## Enclosure

![The monitor in its white 3D-printed enclosure: the screen and buttons in a window on the sloping front, held by
four black nylon screws, and the sensor's openings below them](docs/enclosure.jpg)

The `enclosure` folder has a 3D-printable enclosure in two parts, as STEP files: `main_enclosure.step`, the body,
and `lid.step`. It is a rough first version: some edges may need filing before the parts fit together.

Besides the parts above, you need four nylon screws with nuts for the Feather, two **M2.5** and two **M2**, and
preferably some insulating foam and a soft pad. The screws pass through 3.5 mm before the nut, so they need that
length plus the nut's height and a little more, e.g. 8 mm.

- **The Feather** sits behind the window in the sloping front, with its screen and buttons showing through. The
  screws go in from the front, through its mounting holes, with the nuts behind the board: the two holes at the USB
  end are larger and take the M2.5 screws, the two at the other end take the M2 ones. The USB-C socket stays
  reachable through an opening in the side.
- **The sensor** presses into place and clips onto the enclosure, with its openings at the front, below the screen.
  Insulating foam or similar material behind and around it shields it from other heat, such as the Feather's.
- **The breakout and the cables** lie loose inside.
- **The lid** is held by friction. If the print is too loose for that, a bit of tape on the lid's inner tabs makes
  it fit tighter.
- **A soft pad** under the enclosure dampens vibrations.

Printed in white or translucent filament, the enclosure lets the board's colour LED, which shows the overall air
quality, glow through somewhat.

## Installing the firmware

You need a computer with Windows 10/11, macOS or Linux, an internet connection and about 5 GB of free disk space;
no drivers are needed.

The Feather's three buttons beside the screen are **D0**, **D1** and **D2**: holding the board with them on the
left, D0 is the top one. Its **Reset** button is a separate small button; the board has one on each side.

1. **Get the code.** On [this project's GitHub page](https://github.com/riosnav/sen69c-esp32-tft-air-monitor)
   click **Code → Download ZIP** and unzip it, or clone it with git. You get a folder called
   `sen69c-esp32-tft-air-monitor` (from the ZIP: `sen69c-esp32-tft-air-monitor-main`; if you find a folder inside a
   folder, use the inner one, which contains `platformio.ini`). Put it somewhere that isn't synced by
   OneDrive, iCloud or Dropbox (for example `C:\Projects` on Windows): the build writes hundreds of MB of files,
   and syncing them can make builds fail.
2. **Install [Visual Studio Code](https://code.visualstudio.com/)** (free).
3. **Open the project.** In VS Code choose *File → Open Folder…* and pick that folder. If asked whether you trust
   the authors, answer yes. VS Code then offers, at the bottom right, to install the recommended extensions: accept,
   which installs **pioarduino IDE** (the community version of PlatformIO that supports this board's software). If
   you missed the offer, open the Extensions view (the four-squares icon on the left), search for
   *pioarduino IDE* and click *Install*. If you already have the classic *PlatformIO IDE* extension, disable it,
   as the two conflict.
4. **Wait for the extension.** The first time, it installs its tools (progress at the bottom right) and may ask
   you to reload the window. It's ready when a pioarduino icon appears in the left sidebar and **✓** and **→**
   buttons appear in the status bar at the bottom.
5. **Connect the Feather** to the computer with the USB-C data cable.
6. **Build and upload.** Click the **→** (Upload) button in the status bar, or open the pioarduino icon in the
   left sidebar and choose *Project Tasks → feather_s3_reversetft → General → Upload*. The very first time, this
   downloads about 3–4 GB of tools and can take 10–30 minutes; later builds take about a minute. The terminal at the
   bottom shows the progress and ends with **SUCCESS**.
7. The monitor restarts and shows its *Air quality* page. If the screen stays dark, press **Reset**.

If the upload can't find the board, put it in its bootloader mode: hold **D0**, press and release **Reset**,
release **D0**, then click Upload again and press **Reset** when it has finished. On Linux the upload may also fail
with "permission denied" on the serial port; install
[PlatformIO's udev rules](https://docs.platformio.org/en/latest/core/installation/udev-rules.html) and log out and
back in.

Uploading this firmware replaces the demo that Adafruit ships on the board and its UF2 bootloader. Adafruit's
[factory reset page](https://learn.adafruit.com/esp32-s3-reverse-tft-feather/factory-reset) explains how to put
them back.

## First start

- The screen shows the *Air quality* page. The level at the top right reads "..." and the colour LED glows
  blue-green until every value has a reading; then both show the overall level: **GOOD** (green), **FAIR** (amber)
  or **POOR** (red).
- Most values appear within a minute. Formaldehyde needs about 10 minutes to be accurate, and CO₂ about an hour.
  On the very first use, leave it running for 12 hours and air the room at least once, so the CO₂ reading can
  settle. The VOC and NOₓ indices learn your room's usual air over the first hours.
- The *Device* page should say **Sensor OK** (press **D0** once to get there: the pages wrap around). If the
  screen says **No sensor** or **Sensor not found**, check that both cables are pushed in fully.

Then, in the settings (hold **D1**; see [Settings](#settings)):

1. Set your **Altitude** in metres; the CO₂ reading depends on air pressure.
2. After an hour, compare the temperature with a thermometer and set the **Temp. offset** to the thermometer's
   reading minus the monitor's (usually negative: the board warms the sensor a little).
3. Optionally, set up Wi-Fi (see [Wi-Fi and the web page](#wi-fi-and-the-web-page)).

## Using it

Hold the monitor with the buttons on the left: **D0** at the top, **D1** in the middle, **D2** at the bottom.
Small symbols next to each button show what it does on the current screen.

| | D0 | D1 | D2 |
|---|---|---|---|
| Pages | previous page | page action (see below) · **hold**: settings | next page |
| Settings | up | select · **hold**: close | down |
| Changing a value | increase (hold to repeat) | done | decrease (hold to repeat) |
| Confirmation (e.g. factory reset) | cancel | **hold**: confirm | cancel |
| Alert | dismiss | dismiss | dismiss |
| Wi-Fi setup screen | – | cancel, or done once connected | – |
| Firmware update sent from the web page | **hold 5 s**: install · press: refuse | same | same |

Pages: *Air quality* (overview), *Particles*, *Gases*, *Comfort*, the trends of the last hour, the last 24 hours
and the last 7 days, *Wi-Fi* and *Device*.
D1 on a trend page shows the next value. On the Wi-Fi page it starts Wi-Fi setup (or turns Wi-Fi back on), or,
once connected, shows a QR code that opens the web page on a phone. On the *Device* page it clears a sensor error:
the sensor keeps reporting most errors until they are cleared, even once they are gone, so one that comes back is
still there.
The screen dims after 2 minutes without use (changeable); when it is dimmed, the first press only wakes it.

### Levels and alerts

| Value | Fair (amber) | Poor (red) | Basis |
|---|---|---|---|
| CO₂ | 950 ppm | 2500 ppm | UNE 171330:2024: IDA 2, 500 ppm above outdoor air (taken as 450 ppm) / maximum. Germany's Federal Environment Agency: harmless below 1000 ppm, unacceptable above 2000 ppm |
| PM2.5 | 15 µg/m³ | 50 µg/m³ | UNE 171330:2024: IDA 2, the same as the WHO 2021 24-hour guideline / maximum. EU outdoor limit: 25 µg/m³ daily average |
| PM10 | 45 µg/m³ | 150 µg/m³ | EU daily limit from 2030 (Directive 2024/2881), the same as the WHO 2021 guideline / WHO 24-hour interim target |
| Formaldehyde | 40 ppb | 80 ppb | UNE 171330:2024: 50 µg/m³ / WHO Europe 30-minute guideline (0.1 mg/m³), also Germany's indoor guide value |
| VOC index | 150 | 250 | Sensirion index: 100 is the sensor's learned typical air |
| NOₓ index | 20 | 150 | Sensirion index: 1 is the sensor's learned typical air |
| Temperature | below 18 or above 26 °C | below 17 or above 30 °C | EN 16798-1 for homes: at least 18 °C (as the WHO advises), at most 26 °C / UNE 171330:2024 limit; 30 °C allows for homes without air conditioning |
| Humidity | below 30 or above 60 % | below 20 or above 70 % | UNE 171330:2024: winter range (40–70 % in summer) / its 70 % limit, above which mould grows; below 20 % the air is very dry |

UNE 171330:2024 is Spain's standard for indoor air quality inspections. A building passes when most readings are
below its *acceptable* values and none is above its *maximum*, which is what Fair and Poor mean here. IDA 2 is its
category for offices and classrooms, the closest to a home. Its values are for single readings, like the monitor's;
the EU and WHO values are mostly 24-hour averages. The monitor has no clock, so it can't follow the standard's
seasonal temperature and humidity ranges.

PM1 and PM4 have no limits and are shown for information. A level only drops back once the value is a little
inside the limit again, so readings near a limit don't flicker. The overall level is the worst of them.

When a value turns Fair or Poor, a pop-up names it and the screen comes on. It closes with a short press of any
button, or by itself after a minute on screen, and the same value only alerts again if it gets worse. While a Poor
alert is showing, the LED blinks red. *Silence* (below) keeps some or all alerts from turning the screen on, e.g.
at night: they wait on the screen until a button wakes it.

### Accuracy

Typical tolerances from Sensirion's SEN6x datasheet. The web page can show them as `±` on each value and as a
shaded band on the charts.

| Value | Tolerance |
|---|---|
| CO₂ | ±(100 ppm + 10 % of the reading) |
| PM1, PM2.5 | ±(5 µg/m³ + 5 %) up to 100 µg/m³; ±10 % above |
| PM4, PM10 | ±25 µg/m³ up to 100 µg/m³; ±25 % above |
| Formaldehyde | ±20 ppb or ±20 %, whichever is larger |
| Temperature | ±0.45 °C (the sensor alone, 15–30 °C) |
| Humidity | ±4.5 % (30–70 %) |

Much of this is a steady error of the individual sensor, so changes over time are more reliable than absolute
values. The VOC and NOₓ indices have no tolerance: every sensor reads 100 and 1 in a room's usual air.

### Settings

Hold **D1** to open them. They are kept through restarts and power cuts. The trend graphs are not: they are kept
in memory and start over after a restart or update (the web page can download them first, as a CSV file).

| Setting | What it does |
|---|---|
| Brightness, Dim after, Idle screen, Units, Status LED | Screen brightness; when the screen dims, and whether it dims or switches off then (the sensor keeps measuring, and a button press or an alert wakes it, unless silenced); °C or °F; and how bright the colour LED is (or off). |
| Silence | Keeps the monitor dark, e.g. at night. *Warnings*: only Poor alerts and a very low battery turn the screen on; *All*: no alert does. Either way the screen switches off when idle, instead of dimming (after the *Dim after* time, or 2 minutes if that's *Never*), and the LED stays off, except while a Poor alert is showing with *Warnings*. Home Assistant can switch it, e.g. at bedtime and in the morning. |
| Wi-Fi | Turns Wi-Fi on or off. |
| Set up Wi-Fi | Adds a network from a phone (see below). |
| Forget Wi-Fi | Deletes every saved network. |
| Temp. offset | Added to the measured temperature, to correct the warmth of the board. |
| Altitude | Your height above sea level, for the CO₂ reading. |
| CO₂ self-calibration | Keeps the CO₂ reading accurate on its own. Leave it on if the room gets fresh air at least once a week. |
| Calibrate CO₂ | Sets the current reading to 420 ppm, the CO₂ of outdoor air. **Only outdoors** (power it from a power bank or the battery), after 3 minutes in fresh air; indoors it makes the readings wrong. |
| Reset CO₂ calibration | Erases every CO₂ calibration, e.g. to undo one made indoors by mistake. Self-calibration starts over, so the reading can be off until the monitor has had fresh air for a while. |
| Clean fan | Runs the sensor's fan at full speed for 10 s to blow out dust. The sensor doesn't do this by itself. |
| Heat humidity sensor | Heats the humidity sensor for a second. After a long time in very humid air (a bathroom, a damp cellar) the humidity reads too high; this fixes it. Readings pause for about a minute. |
| Restart VOC learning | The VOC and NOₓ indices compare the air with what they have learned over the last hours. This makes them start afresh, e.g. after moving the monitor to a room with different air, as unplugging it would: readings pause for about a minute, then the indices relearn over about 12 hours. CO₂ calibrations are kept. |
| Restart | Restarts the monitor. |
| Power off | Switches the monitor off, e.g. to carry it around on its battery. The screen shows how to turn it on again for 10 s: hold **D1** or **D2** for 2 s; USB power alone doesn't. The countdown can't be cancelled. Switched off, it still draws a little current, so a connected battery slowly runs down: unplug it if the monitor won't be used for weeks. |
| Factory reset | Erases all settings, saved Wi-Fi networks, the web password and the Home Assistant settings. |

If a LiPo battery is connected, the monitor notices by itself within about 2 minutes. (Without one, the board's
battery gauge reads the charger instead; the monitor tells the two apart.) With a battery:

- The *Device* page shows the battery's charge, and whether it's charging or running the monitor. Home Assistant
  gets a *Battery* sensor.
- USB power charges the battery to full whenever it's connected; the board can't stop at a lower level.
- While the monitor runs on battery, a pop-up warns when the battery is low and again when it's very low, and the
  web page shows a banner: at 20 % and 10 %, or earlier if the voltage shows it running out sooner.
- At about 3.5 V the monitor switches itself off: below that, the board can't give the sensor the voltage it needs,
  and the readings would be wrong. Once USB power is back it starts again by itself within 5 minutes. D1 or D2
  starts it sooner, as soon as the monitor can tell USB power is back, up to a minute after plugging in; until
  then they show why it can't start.
- The charge shown counts down to that point. Running the monitor, a small battery reaches 3.5 V while the gauge
  still reads about 20 %. So the first time the monitor switches itself off, it remembers where "empty" is for its
  battery, and from then on 0 % means it's about to switch off. Until then, e.g. with a new battery, it shows the
  gauge's own percentage.
- The monitor draws about 250–300 mA, so a full battery lasts about 1¼ hours for 400 mAh, or about 3 hours for
  1000 mAh.

## Wi-Fi and the web page

1. On the Wi-Fi page press **D1** (or choose *Set up Wi-Fi* in the settings). The monitor opens a temporary
   hotspot and shows a QR code, with the hotspot's name and password for typing them in by hand.
2. Scan the QR code with your phone's camera and join the hotspot. If the phone warns that the network has no
   internet, choose to stay connected. A setup page opens; if it doesn't, the screen shows a second QR code and the
   address to open.
3. Pick your home network and enter its password. After a few seconds the phone and the monitor show that it
   worked, with the monitor's address, e.g. `http://airmonitor-a1b2.local/`, and its IP address.
4. Tap **Done** on the phone (or press **D1** on the monitor). The hotspot closes and the phone goes back to its
   usual Wi-Fi, from where the address opens the monitor's web page.

Notes:

- Only 2.4 GHz networks work (an ESP32-S3 limitation), with WPA2 or WPA3, or no password. Networks with the older
  WEP or WPA aren't listed, since the monitor can't join them.
- The monitor gets its address from the router (DHCP). To give it a fixed one on a network, use *IP address* next
  to that network on the web page; other networks still use DHCP. A router setting that always gives the monitor
  the same address (often called a DHCP reservation) does the same without this.
- Up to five networks are saved (saving a sixth drops the oldest). The monitor joins the strongest one in range
  and keeps looking, slowly, when none is. More networks can be added from the web page or by running the setup
  again.
- Addresses ending in `.local` don't open on every device (some Android phones); use the QR code on the Wi-Fi page
  (D1) or the IP address.
- The setup hotspot has a random password, shown on the screen. It closes 2 minutes after a successful setup, after
  10 minutes without use, or after 30 minutes at most.

The web page shows the readings, trend charts and device status to anyone on your network, and so do the
Wi-Fi and Home Assistant sections: the names of the saved networks, any fixed addresses, and the broker's address
and user name (never a password). Changing settings,
maintenance and firmware updates need the **web password**, shown on the monitor's Wi-Fi page (the page asks for
it once per browser tab). A random one is created on first start; it can be changed or removed on the web page,
and a factory reset creates a new one. The connection is plain HTTP, as is usual for devices on a home network, so
don't reuse a valuable password. The Wi-Fi and broker passwords are kept in the monitor's flash memory
unencrypted, so someone with the monitor in hand can read them.

Against guessing: after 3 wrong passwords in a row, the monitor refuses every password for a minute, then twice as
long after each further miss, up to 15 minutes at a time. Someone on your network who keeps sending wrong passwords
can keep you out this way; restarting the monitor (*Restart* in its settings, or unplugging it) clears the count.
The *Device* page on the monitor and on the web page count the wrong passwords. And a firmware update only installs
once someone holds a button on the monitor itself, so even a stolen password isn't enough to replace the firmware.

![The web page: a card per value with its accuracy, and a trend chart of the last hour with the sensor's
tolerance as a shaded band](docs/web-page.png)

Its *Device* section also says why the monitor last started: plugged in, restarted from the menu, the web page or an
update, or on its own after a crash, a hang (watchdog) or a power dip.

The web page is served by the monitor itself, so it also works on networks without Home Assistant, e.g. when you
take the monitor elsewhere.

## Home Assistant

The monitor can send its readings to [Home Assistant](https://www.home-assistant.io/) through an MQTT broker (a
small message server). Home Assistant then lists it as a device with a sensor for every value, a *status* sensor
(Good, Fair or Poor) for every value that has limits, the overall air quality, the Wi-Fi signal and, if one is
connected, the battery, without any YAML (it uses Home Assistant's MQTT discovery).

![The monitor's device page in Home Assistant: device info with a link to the web page, and the sensors, each value
followed by its status](docs/home-assistant.png)

1. In Home Assistant, install and start the **Mosquitto broker** app from *Settings → Apps* (called *Add-ons*
   before Home Assistant 2026.2). If your Home Assistant runs in Docker ("Container") it has no apps: run a
   Mosquitto broker yourself and use its address below.
2. Under *Settings → Devices & services*, add the **MQTT** integration it discovers.
3. Create a user for the monitor: turn on *Advanced mode* in your profile, then *Settings → People → Users →
   Add user* (not an administrator). Mosquitto accepts Home Assistant users.
4. On the monitor's web page, open *Home Assistant*, tick *Send readings to Home Assistant* and enter the broker's
   address (your Home Assistant's, e.g. `homeassistant.local` or its IP address), port 1883, and that user name and
   password.

The monitor's Wi-Fi page and the web page show whether it is connected, or why not (e.g. "Wrong user name or
password"). Readings are sent every 30 s; if the monitor loses power, Home Assistant shows its sensors as
unavailable after about 90 s. Without the broker (e.g. on another network) the monitor works as usual and keeps
retrying in the background.

The device also has a *Silence* setting (Off, Warnings or All; see [Settings](#settings)) under *Configuration*.
To keep the monitor dark at night, add two automations (*Settings → Automations & scenes*): at bedtime, a *Time*
trigger and the action *Select: Select option* on the monitor's *Silence* with *All* (or *Warnings*); in the
morning, the same with *Off*.

Anyone who can publish to your broker can change *Silence* as well, so keep the broker for your own users, as
the Mosquitto app does. The connection to the broker isn't encrypted (plain MQTT, as is usual on a home network).

## Updating the firmware

Get the new version of the code (download it again and open the new folder in VS Code, or `git pull`) and build
it with the **✓** (Build) button. Settings, saved Wi-Fi networks and the web password are kept; the trend graphs
start over. Then either upload it over USB as in [Installing the firmware](#installing-the-firmware), or over
Wi-Fi: on the web page open *Firmware update* and choose

```text
sen69c-esp32-tft-air-monitor/.pio/build/feather_s3_reversetft/firmware.bin
```

(not `firmware.factory.bin`, which is only for USB). Once it's uploaded, the monitor asks whether to install it:
**hold any of its buttons for 5 s** to install it. A short press refuses it, and so does waiting 2 minutes; the
web page shows which happened. `.pio` is a hidden folder on macOS and Linux: in the file
chooser press Cmd+Shift+. (macOS) or Ctrl+H (Linux) to see it. Or, from a command line in the project folder
(in VS Code: *Terminal → New Terminal*), with the web password from the monitor's Wi-Fi page and your monitor's
address (any user name works; on Windows type `curl.exe`):

```sh
curl -u any:WEBPASSWORD -H 'X-Requested-With: curl' --data-binary @.pio/build/feather_s3_reversetft/firmware.bin http://airmonitor-a1b2.local/api/ota
```

and then hold a button on the monitor as above. The monitor restarts into the new firmware, which confirms itself once it has rejoined Wi-Fi. If it crashes
first, or can't rejoin within 5 minutes, the monitor goes back to the previous firmware.

## Troubleshooting

| Problem | What to do |
|---|---|
| No ✓ / → buttons or pioarduino icon in VS Code | Install the *pioarduino IDE* extension (step 3 of [Installing the firmware](#installing-the-firmware)) and reload the window. |
| The upload can't find the board | Use a USB-C cable that carries data. Put the board in bootloader mode: hold **D0**, press and release **Reset**, release **D0**, upload again, then press **Reset**. On Linux, see the udev rules above. |
| Dark screen after uploading | Press **Reset**. |
| **No sensor** / **Sensor not found** | Push both cables in fully, at the sensor, the breakout and the Feather. |
| Values show `--` | The sensor is still starting; wait a minute. |
| Can't join Wi-Fi | Only 2.4 GHz networks work. The Wi-Fi page says why, e.g. "Couldn't join … Wrong password?"; run the setup again with the right password. |
| The `.local` address doesn't open | Use the IP address shown on the Wi-Fi page, or its QR code (D1). |
| Home Assistant doesn't connect | The Wi-Fi page shows the reason, e.g. "HA: Wrong user name or password" or "HA: Can't reach the broker"; check the settings on the web page. |
| Lost the web password | It is shown on the monitor's Wi-Fi page. |
| "Too many wrong passwords" | Wait as long as the message says (15 minutes at most), then enter the password from the monitor's Wi-Fi page. |
| Can't reach the monitor after giving it a fixed address | Its Wi-Fi page shows the address it uses: open the web page there and choose *IP address* next to the network, then *Automatic, from the router (DHCP)*. Or choose *Forget Wi-Fi* in its settings and set up Wi-Fi again. |
| Start over | *Factory reset* in the settings. |

## For developers

### Command line

The extension's command-line tool `pio` is not on the system path. Open a terminal that has it from the pioarduino
sidebar (*Quick Access → Miscellaneous → PlatformIO Core CLI*), or run it directly (`~/.platformio/penv/bin/pio`; on Windows
`%USERPROFILE%\.platformio\penv\Scripts\pio.exe`):

```sh
pio run                 # build
pio run -t upload       # build and flash
pio device monitor      # log output over USB (115200 baud)
```

The web pages live in [web/](web/); a build step (`scripts/embed_web.py`) compresses them into the firmware. The
sensor is on I²C address `0x6B`.

### Running the tests

The hardware-independent logic (`lib/aqcore`: limits, history, buttons, comfort maths; `lib/netcore`: choosing
which Wi-Fi network to join, the delays after wrong web passwords, checking fixed addresses; `lib/powercore`:
what the battery readings mean: whether one is connected and charging, the warnings, when to switch off) has
Unity tests that run either on a PC (without the hardware, using `tools/host-tests`) or on the
board.

On a PC:

```sh
tools/host-tests/run.sh          # Linux / macOS
```

```powershell
tools\host-tests\run.ps1         # Windows (Visual Studio C++ tools)
```

On the board (with native USB the serial port disappears while the board restarts, so upload and test in two steps):

```sh
pio test --without-testing      # build and flash the test firmware
pio test --without-uploading    # read the results (within 15 s)
pio run -t upload               # put the normal firmware back
```

### Screen renderer

[tools/screen-renderer](tools/screen-renderer) draws the monitor's screen on a PC (Linux or Windows) and saves it
as PNG files, from the firmware's own UI code: to see every screen without the hardware, or to check a change to
the UI. The screenshot at the top of this README comes from it. Its README explains how to build and run it.

### Code documentation

The C++ code is documented for [Doxygen](https://www.doxygen.nl/): run `doxygen` in the project folder, and open
`.doxygen/html/index.html`. With [Graphviz](https://graphviz.org/) installed, the pages also show class and include
diagrams. The screen renderer has its own settings: run `doxygen` in `tools/screen-renderer`. The web page's
JavaScript has JSDoc comments.

### JSON API and MQTT topics

The web page uses a small JSON API (`/api/state`, `/api/history?metric=co2&range=hour|day|week`, `/api/settings`,
...), listed at the top of [src/net/Web.h](src/net/Web.h). Requests that change something (POST) need an
`X-Requested-With` header with any value, e.g. `curl -H 'X-Requested-With: curl'`: it keeps other web sites from
making your browser send changes. Metric names: `pm1 pm25 pm4 pm10 co2 hcho voc nox
temp rh`. History values are `null` where there was no reading. `/api/history.csv` has every value's 1-minute
means for the last 7 days. The monitor has no clock, so
its first column says how many seconds ago each minute started; the web page's download turns that into times.

Over MQTT, with `<host>` the monitor's host name (e.g. `airmonitor-a1b2`): `<host>/state` carries all the values
as JSON, `<host>/status` is `online` or `offline`, `<host>/silence/set` takes `Off`, `Warnings` or `All`, and the
discovery message is `homeassistant/device/<host>/config`. See [src/net/MqttService.h](src/net/MqttService.h).

### Optional local settings

`platformio.ini` loads `platformio_override.ini` if it exists (git-ignored). Use it for machine-specific
settings, for example to keep the build output (about 250 MB) out of a cloud-synced folder:

```ini
[platformio]
workspace_dir = C:/path/outside/the/synced/folder
```

The firmware files (`firmware.bin`) are then under that folder instead of `.pio`. The tools themselves (about
3.6 GB) live in `~/.platformio` and are not affected.

## Disclaimer

This project is provided "as is", without warranty of any kind, express or implied, including the warranties of
merchantability and fitness for a particular purpose. You build and use it at your own risk. To the extent the law
allows, the author accepts no liability for any damage, injury or loss arising from it, including from the
hardware, a battery, or decisions based on its readings.

The monitor is not a medical, safety or certified measuring device. Its readings can be wrong (for example while
the sensor warms up, or if it fails), so don't rely on them where health or safety depends on it.

## License

Copyright © 2026 Francisco de los Ríos.

This program is free software: you can redistribute it and/or modify it under the terms of the
GNU General Public License as published by the Free Software Foundation, either version 3 of the
License, or (at your option) any later version. See [LICENSE](LICENSE).

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
more details.

Third-party components and their licenses are listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
