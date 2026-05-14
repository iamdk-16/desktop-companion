# DK — ESP32 Desktop Companion (Lite)

An animated OLED desktop companion built on ESP32. Shows expressive character animations on a 128×64 display with touch control and a WiFi configuration dashboard.

> **This is the lite/open-source version.**  
> The full version includes additional features and is planned for commercial release.

---

## Preview

![DK Companion Front](images/image1.jpeg)
![DK Companion Internals](images/image2.jpeg)

## Circuit Diagram

![Circuit Diagram](circuit%20diagram/circuit_diagram.png)

## Features

- 14 OLED animations (expressions, effects, characters)
- Startup logo
- Tap touch sensor to cycle animations
- Random or sequential animation mode
- Startup sound on passive buzzer
- WiFi AP web dashboard — change speed, delay, and mode from your phone browser

## Hardware

| Component | Details |
|---|---|
| Microcontroller | ESP32 or ESP32-C3 Mini |
| Display | SH1106 OLED 128×64 (I2C) |
| Touch | TTP223 capacitive touch module |
| Audio | Passive buzzer |
| Power | USB or LiPo + TP4056 |

## Wiring

| Signal | ESP32-C3 | ESP32 |
|---|---|---|
| OLED SDA | GPIO 20 | GPIO 21 |
| OLED SCL | GPIO 21 | GPIO 22 |
| Touch OUT | GPIO 1 | GPIO 1 |
| Buzzer | GPIO 2 | GPIO 2 |

Pin definitions are at the top of `DK_Companion.ino` — change to match your board.

## Libraries Required

Install via Arduino Library Manager:

- `Adafruit GFX Library`
- `Adafruit SH110X`

## Getting Started

1. Clone this repo
2. Open `DK_Companion.ino` in Arduino IDE
3. Place your animation frame headers in `cpp_headers/`
4. Select your board and port
5. Upload

Once running:
- **Touch** — tap to skip to next animation
- **WiFi** — connect to `DK-Config` (password: `12345678`) and open `192.168.4.1`

## Animation Frames

Animation bitmaps are not included in this repo. Each animation is a set of 128×64 monochrome PROGMEM bitmaps. Use [image2cpp](https://javl.github.io/image2cpp/) to convert images to PROGMEM arrays and place them in `cpp_headers/`.

## Project Structure

```
desktop-companion/
├── DK_Companion.ino      ← main firmware
├── dk_animations.h       ← animation catalog
├── cpp_headers/          ← your animation frame headers go here
└── README.md
```

## Debugging Notes

- If display doesn't initialize at `0x3C`, the code automatically tries `0x3D`
- Touch debounce is set to 300ms — adjust in `handleTouch()` if needed
- `server.handleClient()` must run every loop iteration — don't add blocking delays

---

**Author:** Dinesh Kunjeda  
**GitHub:** [github.com/iamdk-16](https://github.com/iamdk-16)  
**License:** MIT