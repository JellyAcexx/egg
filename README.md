# Egg Sorter Project

This workspace contains two connected parts:

1. `src/` and `platformio.ini`
   Arduino firmware for the load cell and sorter hardware.
2. `eggsort/`
   Web dashboard and local API server for sessions, records, users, sales, alerts, and camera-based egg inspection.

## Project Structure

```text
egg/
|- src/
|  `- main.cpp            Arduino firmware
|- include/               PlatformIO headers
|- lib/                   PlatformIO local libraries
|- test/                  PlatformIO tests
|- platformio.ini         Arduino build configuration
`- eggsort/
   |- src/                React frontend
   |- server/             Database and Python worker files
   |- server.ts           Express API server
   |- database_store.json Local JSON database
   |- best.pt             YOLO model
   `- package.json        Web app scripts
```

## What Was Cleaned Up

- Shared record typing now matches the backend data shape.
- Auth token handling is consistent across the frontend.
- Egg records search and reset behavior is more reliable.
- Windows-incompatible cleanup scripting was replaced.
- Arduino serial speed now matches the server default.
- Arduino firmware now responds to `STATUS`, `SMALL`, and `LARGE`.

## Run The Web App

```bash
cd eggsort
npm install
npm run dev
```

Open `http://localhost:3000`.

## Build The Arduino Firmware

Use PlatformIO from VS Code or a local CLI installation:

```bash
pio run
```

If `pio` is not installed globally, build from the PlatformIO extension inside VS Code.

## Hardware Notes

- HX711 pins:
  - `DOUT`: Arduino pin `3`
  - `CLK`: Arduino pin `2`
- Servo pin:
  - `SERVO_PIN`: Arduino pin `9`
- Serial baud rate:
  - Firmware and dashboard both use `115200`
