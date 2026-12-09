# BadUSB — ESP32-S3 USB HID Keyboard

A tiny **BadUSB** built on an **ESP32-S3**. When plugged into a PC, the board
identifies itself as a **USB keyboard** and automatically types a short script.
It shows how a USB device can act as a keyboard and inject keystrokes the moment
it's connected, which is exactly why you should never plug an untrusted USB
device into your computer.

## What it demonstrates

- **USB HID** (Human Interface Device) keyboard emulation with TinyUSB
- Native USB on the ESP32-S3 (no extra USB chip needed)
- Keystroke injection: key combos (Win+R), typing strings, and Enter
- A one-shot payload that runs automatically on power-up

## How it works

1. On boot the board starts the USB stack and presents itself as a keyboard.
2. It waits 2 seconds so the host OS finishes recognizing the new keyboard
   (keystrokes sent during enumeration are lost).
3. It "presses" **Win+R**, types `cmd`, presses **Enter**, waits for the prompt,
   then types a command and runs it.

It runs **once per boot**, plugging the board in (or pressing RST) triggers it.

## The payload

The current payload opens a command prompt and runs `shutdown /s /t 0`, which
powers the PC off immediately. Change it in the `payload()` function of
[`BadUSB.ino`](BadUSB.ino).

## Hardware

- ESP32-S3 DevKitC-1 (N16R8)
- A USB-C **data** cable (the board's native USB port)

## Build & flash (Arduino CLI)

Board option: **USB Mode = USB-OTG (TinyUSB)**.

```bash
arduino-cli compile --fqbn esp32:esp32:esp32s3:USBMode=default,CDCOnBoot=cdc,FlashSize=16M,PSRAM=opi BadUSB
arduino-cli upload  --fqbn esp32:esp32:esp32s3:USBMode=default,CDCOnBoot=cdc,FlashSize=16M,PSRAM=opi -p <PORT> BadUSB
```
