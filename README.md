# ESP32 DFPlayer Mini MP3 Player

Arduino project for a 38-pin ESP32-WROOM DevKit and a DFPlayer Mini shield, with 10 direct-select buttons for MP3 tracks 1–10.

## Repository contents

- `firmware/esp32_dfplayer_mini.ino` — Arduino firmware
- `hardware/ESP32_DFPlayer_mini.kicad_pro` — KiCad 10 project
- `hardware/ESP32_DFPlayer_mini.kicad_sch` — schematic
- `hardware/ESP32_DFPlayer_mini.kicad_pcb` — PCB layout
- `hardware/ESP32_DFPlayer_mini.kicad_prl` — local KiCad project settings
- `make-zip.sh` — creates a downloadable project archive

## Hardware

- ESP32-WROOM 38-pin DevKit board
- DFPlayer Mini shield/module with separate `VCC`, `GND`, `RX`, `TX`, `SPK1`, and `SPK2` connections
- USB-C 5 V and/or external 5 V supply
- 8 Ω speaker
- 10 normally-open momentary buttons
- LEDs for power and activity indication

### Button mapping

| Button | ESP32 GPIO | Track |
|---|---:|---:|
| 1 | 4 | 1 |
| 2 | 5 | 2 |
| 3 | 13 | 3 |
| 4 | 14 | 4 |
| 5 | 18 | 5 |
| 6 | 19 | 6 |
| 7 | 21 | 7 |
| 8 | 22 | 8 |
| 9 | 23 | 9 |
| 10 | 27 | 10 |

All buttons connect between their GPIO and GND. The firmware enables internal pull-ups.

### Other pin mapping

| Function | ESP32 GPIO |
|---|---:|
| DFPlayer RX input | 17 through 1 kΩ |
| DFPlayer TX output | 16 |
| Power LED | 25 |
| Activity LED | 26 |

The activity LED flashes when a track is selected.

### Wiring

```text
ESP32 5V  ------------------------ DFPlayer VCC
ESP32 GND ----------------------- DFPlayer GND
ESP32 GPIO17 -- 1 kΩ resistor -- DFPlayer RX
ESP32 GPIO16 -------------------- DFPlayer TX
DFPlayer SPK1 ------------------- Speaker +
DFPlayer SPK2 ------------------- Speaker -
```

Add a 100 µF electrolytic and 100 nF ceramic capacitor across DFPlayer `VCC` and `GND`. Keep the speaker wiring short and use a common ground.

## Power

Do not directly tie USB 5 V and external 5 V together. A selector switch or ideal-diode/power-MUX solution should be used so only one source feeds the board at a time. USB 5 V should first pass through the ESP32 DevKit's onboard protection circuitry.

## DFPlayer SD card

Format the card as FAT32 and place files in the `MP3` folder. Firmware track selection uses `playMp3FolderTrack(n)`:

```text
/MP3/0001.mp3
/MP3/0002.mp3
/MP3/0003.mp3
...
/MP3/0010.mp3
```

DFRobotDFPlayerMini or compatible library names may refer to the same files as folder 1 / track 1. The included firmware uses `playMp3FolderTrack(n)`.

## Arduino setup

1. Install `DFRobotDFPlayerMini` through the Arduino Library Manager.
2. Select an ESP32 Dev Module under **Tools → Board**.
3. Set the serial baud to 115200 for USB monitoring.
4. Install the board using Espressif Systems' ESP32 package.
5. Upload `firmware/esp32_dfplayer_mini.ino`.
6. Insert the prepared FAT32 microSD card.

## KiCad

Open `hardware/ESP32_DFPlayer_mini.kicad_pro` in KiCad 10.0 or newer. The PCB is supplied as a layout-ready scaffold; before fabrication, update footprints and place the ESP32 DevKit headers and DFPlayer shield according to the manufacturer's dimensions.

## Building an archive

On Linux or macOS:

```bash
./make-zip.sh
```

This produces `ESP32_DFPlayer_mini.zip`.
