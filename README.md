# The Sound of Trim

A touch-sensitive sailing instrument built around a model sailboat, an ESP32 TTGO T-Display, copper tape, and a browser-based sound engine. The piece turns the boat into a interface: touching different structural parts of the boat brings in different sailing-inspired sound layers, while combinations of touches change the behavior of the system.

Each touch region maps to a different part of the sensory experience of sailing: sail flutter, trim line tension, wind in the ears, hull wash, and stern wake.

## Display / Interface

<table>
  <tr>
    <td><img src="images/final_exhibit.jpeg"/></td>
  </tr>
</table>

## Touch Regions

| Region | Sound Layer |
|---|---|
| **Main Sail** | sail flutter / luffing in wind |
| **Boom** | trim line / rope tension |
| **Mast** | wind whistle / air in the ears |
| **Hull** | water against the side of the boat |
| **Stern** | wake / trailing turbulence |

## Interaction Modes

| Mode | Description |
|---|---|
| **Steady Sail** | calmer, more environmental soundscape |
| **Heavy Air** | sharper, more unstable, more reactive version of the same layers |

The mode is switched from the interface itself using a two-touch combination.

## Hardware

- **ESP32 TTGO T-Display** (LilyGo TTGO T1) — ESP32 microcontroller with capacitive touch support
- Breadboard
- Model sailboat
- Copper tape touch pads
- Multistrand hookup wire
- Data-capable c cable
- Laptop for browser-based audio output

## Software Dependencies

| Tool | Version |
|---|---|
| VSCode | latest |
| PlatformIO extension | latest |
| Arduino framework (via PlatformIO) | bundled |
| Google Chrome | latest |
| Python 3 | latest |

## Installation

### 1. Install the USB serial driver

**macOS:**
```bash
brew install --cask wch-ch34x-usb-serial-driver
```

Or download from: https://github.com/WCHSoftGroup/ch34xser_macos

Restart your machine after installing.

**Windows:** install the CH340/CH341 driver for your version of Windows.

### 2. Install VSCode + PlatformIO

Install [VSCode](https://code.visualstudio.com/). Inside VSCode, install the [PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode).

### 3. Clone this repo and open in VSCode

```bash
git clone https://github.com/YOUR_USERNAME/the-sound-of-trim
cd the-sound-of-trim
code .
```

Open the folder in VSCode. PlatformIO should detect `platformio.ini` automatically.

## Configuration

`platformio.ini` is already configured for the TTGO T1 board — no edits needed:

```ini
[env:ttgo-t1]
platform = espressif32
board = ttgo-t1
framework = arduino
```

## Build & Upload

Connect the board via USB, then either:

- Via PlatformIO sidebar: click **Build**, then **Upload**.
- Via terminal (my preferred):

```bash
pio run            # build only
pio run -t upload  # build and flash
```

The ESP32 will begin reading the touch sensors immediately after startup and stream the sensor data over serial.

## Running the Sound Interface

The sound engine runs in the browser using Web Serial and the Web Audio API.

### 1. Start a local server

From the project folder:

```bash
python3 -m http.server 8000
```

### 2. Open the browser interface

In Google Chrome, open: `http://localhost:8000`

### 3. Connect the board

1. Click **Resume Audio**
2. Click **Connect**
3. Select the ESP32 serial device
4. Touch the copper regions on the boat

> **Important:** make sure the PlatformIO serial monitor is closed before connecting from the browser, or Chrome will not be able to access the serial port.

## Touch Pin Mapping

| Boat Part | GPIO |
|---|---|
| Main sail | 33 |
| Boom | 32 |
| Mast | 15 |
| Hull | 13 |
| Stern | 12 |

## Project Structure

```
the-sound-of-trim/
├── src/
│   └── main.cpp       # ESP32 touch sensing + serial output
├── index.html         # Browser-based sound engine / Web Serial interface
├── images/            # Photos / screenshots / documentation
├── platformio.ini
└── README.md
```

## How it works

### ESP32 side (`src/main.cpp`)

- Five capacitive touch pads are connected to the ESP32 touch-capable GPIO pins.
- On startup, the ESP32 measures a baseline for each touch region.
- During runtime, it continuously reads the touch values and compares them against the baseline.
- Each sensor is converted into a normalized intensity value from 0.0 to 1.0.
- The ESP32 sends the live sensor values and combo states to the laptop as CSV over serial.

### Browser side (`index.html`)

- The browser reads the serial stream using Web Serial.
- Incoming sensor values are parsed and mapped to different audio layers using the Web Audio API.
- Each touch region controls a different continuous sound texture.
- Two-touch combinations intensify or alter the sound behavior.
- A mode switch changes the overall character of the soundscape.

## Serial Output Format

The ESP32 sends one CSV line per frame in this format:

```
main,boom,mast,hull,stern,mode,cMainMast,cMainBoom,cHullStern,cBoomMast
```

Example:

```
0.214,0.000,0.481,0.162,0.000,1,1,0,0,0
```

Where:

- the first 5 values are normalized touch intensities (0.0–1.0)
- `mode` is 0 or 1
- the remaining values are combo flags (0 or 1)

## Combo Behaviors

| Combo | Effect |
|---|---|
| Main + Mast | stronger wind loading the rig |
| Main + Boom | trimming under pressure |
| Hull + Stern | stronger sensation of motion / wake |
| Boom + Mast | rig under pressure |
| Boom + Stern | toggles interaction mode |

## Build Notes

A few things that mattered more than expected:

- Copper tape size affects sensitivity a lot
- Long wire runs increase noise and accidental triggering
- The weakest point is usually the wire-to-copper-tape connection

In this build, the wiring was intentionally routed to visually echo the rigging of the sailboat, using white outer sheathing to better match the object rather than reading as generic electronics.

## Media Documentation

<table>
  <tr>
    <td><img src="images/IMG_0276.jpeg" width="150"/></td>
    <td><img src="images/IMG_0278.jpeg" width="150"/></td>
    <td><img src="images/IMG_0279.jpeg" width="150"/></td>
  </tr>
</table>
<table>
  <tr>
    <td><img src="images/IMG_0274.jpeg" width="150"/></td>
  </tr>
</table>

