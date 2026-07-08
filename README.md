# UNITAP — Offline NFC Attendance Recognition System

A completely offline, NFC-based attendance and access system built for environments where power and internet are not guaranteed.

Built as a first hardware project, from scratch. Open-sourced so anyone can use it, fork it, or finish what's left.

## Why

Paper attendance sheets are still the default in a lot of places in 2026. This project was built around three constraints:

- **Affordable** — low-budget component choices throughout
- **Power-outage resilient** — UPS + RTC on the server, battery-backed terminals
- **Fully offline** — no internet dependency at any point in the flow

## Status

V1 complete. Not under active development — open-sourced for anyone to pick up, use, or extend.

## Architecture

Three-device ecosystem, all communicating over the local network — no internet required:

1. **Attendance terminal** — NFC tap-in/tap-out for class check-in
2. **Security terminal** — one-way gate access control (yes/no on tap)
3. **Offline server** — Raspberry Pi running its own local server, holds all records

Terminals don't store data locally. Every tap is sent to the Raspberry Pi server, which is the single source of truth.

## How it works

**Attendance terminal**
1. Student selects their class and duration using the rotary encoder
2. Tap in within a 4-minute window after class start
3. Tap out within a 4-minute window after class end
4. Miss either tap and you're not marked present
5. Each tap sends a record to the Pi and confirms locally via LED

**Security terminal**
1. Tap card at the gate
2. Terminal checks authorization status against the server
3. Authorized → green LED / yes
4. Unauthorized → red LED / no, gate stays closed
5. Personnel access a dashboard as the source of truth for who's cleared to leave

## Hardware

**Terminal**
- Custom PCB (assembled)
- ESP32 microcontroller
- MFRC522 NFC reader module
- OLED / LCD display
- Audio feedback kit
- Li-ion battery
- Power ICs (TP4056 charger, DW01A protection, buck/boost regulator)
- 3D-printed enclosure
- NFC tags/cards

**Server**
- Raspberry Pi 4
- UPS HAT + RTC module
- SD card
- Power cable

## Repo structure

```
hopefully all folders are self explaining. but still
```


## Setup

*this was all written in arduino ide hence the bit confusing file strcuture*
1. download the whole repo
2. place all of the folders into a folder (it should be the same name with the main .ino file)
3. open up the new folder with arduino ide
4. Flash and upload this into your esp32 ide

## components used for this particular build:
1. Esp32 (i used the dev board build)
2. a rfid module
3. a buzzer
4. rotary encoder
5. lcd module (16*4)

## License

MIT License. See `LICENSE` file.

## Credits

Built by a student, first hardware project. Grant support from Bagel Fund made this possible.

📍 Ibadan, Nigeria
