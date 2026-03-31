# AstroLib - Cross-Platform Arduino Game Framework 🚀

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

**A highly adaptable game development library for Arduino-compatible boards, demonstrated via a classic Asteroids clone.** This project aims to provide a flexible framework for creating simple 2D games on a wide range of boards using various displays, input methods, and optional audio.

The current core provides a functional Asteroids game using an SSD1306 OLED display and an analog joystick, and is designed to run on **ESP32, ESP8266, AVR-based Arduinos (Uno, Nano, Mega), and other Arduino-compatible boards**.

The current core provides a functional Asteroids game using an SSD1306 OLED display and an analog joystick.

![Gameplay Screenshot/GIF]
_([ YOUR GIF/SCREENSHOT HERE ] - Replace this line with an actual image/gif link once uploaded, e.g., `![Gameplay Screenshot](docs/gameplay.gif)` )_

## Vision & Goals ✨

The goal is to evolve this library into a mini-framework where core game logic is separated from hardware specifics. Key design goals include:

*   **Hardware Abstraction:** Easily swap display drivers (OLED, LCD), input controllers (buttons, joysticks, potentiometers), and audio outputs.
*   **Modularity:** Enable/disable features like audio or specific game elements easily.
*   **Extensibility:** Provide a base for creating other simple 2D arcade-style games.
*   **Performance:** Keep the core loop efficient for ESP32 capabilities.

## Current Features (Asteroids Implementation)

*   ✅ Classic Asteroids gameplay mechanics (ship rotation/thrust, asteroids, bullets).
*   ✅ Vector-style graphics rendering (lines/outlines) via `Adafruit_GFX`.
*   ✅ Specific support for SSD1306 128x64 OLED display (I2C).
*   ✅ Specific support for 2-axis analog joystick with button input.
*   ✅ Basic state machine (Start Menu, Game, Game Over).
*   ✅ Screen wrapping for game objects.
*   ✅ Asteroids break into smaller fragments.
*   ✅ Basic scoring and lives system.
*   ✅ Wave progression (simple difficulty increase).
*   ✅ **Cross-platform:** Works on ESP32, ESP8266, AVR Arduino (Uno/Nano/Mega), and more.
*   ✅ **AstroMath:** Built-in math library (no `<cmath>` dependency) — works on all boards.
*   ✅ **Cross-platform storage:** High score saved via Preferences (ESP32), EEPROM (AVR), or gracefully skipped on unsupported boards.
*   ✅ **Cross-platform audio:** `tone()`/`noTone()` supported where available; no-op stub on unsupported boards.

## Roadmap 🗺️

This outlines the planned development path. Checked items are implemented in the current version.

**Core Gameplay Engine:**
*   [x] Basic Entity Management (Ship, Asteroids, Bullets)
*   [x] 2D Physics (Position, Velocity, Angle, Friction)
*   [x] Collision Detection (Simple Circle-based)
*   [x] Game State Machine

**Display Abstraction:**
*   [ ] Abstract Display Driver Interface (Define common drawing methods)
*   [x] Concrete SSD1306 I2C Driver Implementation
*   [ ] Add support for other OLED displays (e.g., SH1106)
*   [ ] Add support for common LCD displays (e.g., ST7735, ST7789, ILI9341 via SPI)
*   [ ] Support for different screen resolutions/orientations

**Input Abstraction:**
*   [ ] Abstract Input Controller Interface (Define common actions: Up, Down, Left, Right, Fire, Select, Back, Hyperspace)
*   [x] Concrete Analog Joystick Implementation (now with variable intensity)
*   [x] Add support for Digital Buttons (GPIO) mapping to Fire action
*   [x] Add support for Digital Buttons (GPIO) mapping to Hyperspace action
*   [ ] Support for other analog inputs (e.g., potentiometers, buttons, etc.)

**Audio Engine:**
*   [ ] Abstract Audio Output Interface (Play tone, Play SFX)
*   [x] Add support for basic Tone output (ESP32 `tone()`)
*   [ ] Add support for simple DAC/PWM audio playback (requires more setup)
*   [x] Implement basic sound effects (Shoot, Explosion, Thrust, Hyperspace)
*   [x] Variable pitch for thrust sound (basic implementation)
*   [ ] Add optional background music support (simple looping tones)

**User Interface:**
*   [x] Basic Start/Game Over Screens
*   [ ] Implement a navigable Menu System (using abstracted input)
*   [x] Add High Score display / tracking (in memory)
*   [ ] Add High Score saving/loading (e.g., NVS/Preferences)
*   [ ] Add basic Settings screen (e.g., toggle sound, adjust difficulty?)

**Gameplay Enhancements (Asteroids Specific):**
*   [ ] Add UFO Enemy (different movement patterns/firing)
*   [x] Implement Hyperspace jump feature (with cooldown & risk - risk currently just random placement)
*   [ ] Refine difficulty scaling (more sophisticated than just asteroid count)

**Technical Improvements:**
*   [ ] Replace `delay()` calls with non-blocking timers (e.g., for wave transitions, debounce)
*   [ ] Code optimization for performance/memory usage.
*   [x] Improved code documentation (Doxygen `@file`/`@class`/`@param`/`@return` blocks on all headers; inline comments throughout `.cpp` files).
*   [x] Split library code into multiple files (`.h`/`.cpp`) for better organization.
*   [x] Cross-platform support via `#ifdef` board detection (ESP32, ESP8266, AVR, ARM, generic).
*   [x] Custom `AstroMath` math library replacing `<cmath>` for full board compatibility.
*   [x] Cross-platform persistent storage abstraction (`AstroStorage`).
*   [x] Cross-platform audio engine (tone/noTone with no-op fallback).
*   [ ] Add more examples demonstrating different features/hardware.

## Hardware Required (Current Example) ⚙️

*   **Any Arduino-compatible board** (ESP32, ESP8266, Arduino Uno/Nano/Mega, or similar)
*   **SSD1306 OLED Display (128x64, I2C)**
*   **Analog Joystick Module** (2-axis with push button switch)
*   Breadboard and Jumper Wires

> **Board Compatibility:** The library automatically detects your board at compile time and uses the appropriate storage, audio, and math backends. No code changes are needed in the library itself — just provide the correct pin numbers for your board in your sketch.

| Board | Storage | Audio | Math |
|---|---|---|---|
| ESP32 | Preferences (NVS) | tone()/noTone() | AstroMath |
| ESP8266 | Stub (no save) | tone()/noTone() | AstroMath |
| AVR (Uno/Nano/Mega) | EEPROM | tone()/noTone() | AstroMath |
| ARM (Due, etc.) | Stub (no save) | tone()/noTone() | AstroMath |
| Other | Stub (no save) | Stub (silent) | AstroMath |

## Dependencies 🔗

Requires the following libraries (install via Arduino Library Manager):

1.  **Adafruit GFX Library**
2.  **Adafruit SSD1306**

> **No `<cmath>` dependency.** This library includes its own `AstroMath` module for math functions (sin, cos, sqrt, atan2, etc.), ensuring compatibility with all boards — including those that do not ship with `<cmath>` (e.g., AVR-based Arduinos).

> **No `Preferences` dependency on non-ESP32 boards.** Storage is handled automatically at compile time: Preferences on ESP32, EEPROM on AVR, and a no-op stub elsewhere.

## Installation

1.  **Download:** Click "Code" -> "Download ZIP".
2.  **Install:** In Arduino IDE: `Sketch` -> `Include Library` -> `Add .ZIP Library...`.
3.  **Restart IDE.**

## Hardware Setup / Wiring (Current Example) 🔌

> **Pin numbers must match your specific board.** Supply the correct pin numbers for your board in your sketch — the library accepts them as arguments and does not hard-code any pins.

**ESP32 example (GPIO numbers):**

| Component        | Pin Name | ESP32 Pin          | Notes                             |
| ---------------- | -------- | ------------------ | --------------------------------- |
| OLED Display     | VCC      | **3.3V**           | **Use 3.3V!**                     |
| OLED Display     | GND      | GND                |                                   |
| OLED Display     | SDA      | GPIO 21 (Default)  |                                   |
| OLED Display     | SCL      | GPIO 22 (Default)  |                                   |
| Analog Joystick  | VCC / +  | **3.3V**           | **Use 3.3V!**                     |
| Analog Joystick  | GND      | GND                |                                   |
| Analog Joystick  | VRx      | **GPIO 34**        |                                   |
| Analog Joystick  | VRy      | **GPIO 35**        |                                   |
| Analog Joystick  | SW       | **GPIO 33**        |                                   |

**Arduino Uno/Nano example:**

| Component        | Pin Name | Arduino Pin        | Notes                             |
| ---------------- | -------- | ------------------ | --------------------------------- |
| OLED Display     | VCC      | **5V or 3.3V**     | Check your module's voltage!      |
| OLED Display     | GND      | GND                |                                   |
| OLED Display     | SDA      | A4                 |                                   |
| OLED Display     | SCL      | A5                 |                                   |
| Analog Joystick  | VCC / +  | **5V**             |                                   |
| Analog Joystick  | GND      | GND                |                                   |
| Analog Joystick  | VRx      | **A0**             |                                   |
| Analog Joystick  | VRy      | **A1**             |                                   |
| Analog Joystick  | SW       | **D2**             |                                   |

## Basic Usage (Current Example)

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <AstroLib.h> // Include the library

// --- Display Setup ---
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); // Uses constants from library

// --- Pin Definitions ---
const int VRx_PIN = 34;
const int VRy_PIN = 35;
const int FIRE_BUTTON_PIN = 33;

// --- Game Object ---
// Pass the specific display object for now
AstroLib game(display);

// --- Setup ---
void setup() {
    Serial.begin(115200);
    // Initialize Display
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { /* Error handling */ }
    // Initialize Input Pins
    pinMode(FIRE_BUTTON_PIN, INPUT_PULLUP);
    // Seed Random Generator
    randomSeed(millis());
    // Initialize the Game Logic
    game.begin(-1); // Pass -1 to indicate no audio pin (or specify a pin if you have a buzzer connected)
    Serial.println("Asteroids Example Started");
}

// --- Main Loop ---
void loop() {
    unsigned long frameStart = millis();
    // 1. Read Inputs (specific to current hardware)
    int joyXValue = analogRead(VRx_PIN);
    int joyYValue = analogRead(VRy_PIN);
    bool fireButtonState = (digitalRead(FIRE_BUTTON_PIN) == LOW);
    // 2. Update Game State (pass raw/processed inputs)
    game.update(joyXValue, joyYValue, fireButtonState);
    // 3. Draw Game Screen
    game.draw();
    // 4. Frame Limiting
    unsigned long frameTime = millis() - frameStart;
    if (frameTime < 33) { delay(33 - frameTime); }
}
