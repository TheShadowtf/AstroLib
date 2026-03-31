/**
 * @file AstroLib.h
 * @brief Main header for the AstroLib cross-platform Asteroids game library.
 *
 * AstroLib provides a self-contained Asteroids game engine that runs on any
 * Arduino-compatible board. It handles game logic, rendering (via Adafruit_SSD1306),
 * input, audio, and persistent high-score storage — all with automatic
 * board detection at compile time.
 *
 * ### Quick Start
 * ```cpp
 * #include <AstroLib.h>
 * Adafruit_SSD1306 display(128, 64, &Wire, -1);
 * AstroLib game(display);
 *
 * void setup() {
 *     display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
 *     game.attachFireButtonPin(12);
 *     game.begin(13); // 13 = buzzer pin, -1 = no audio
 * }
 * void loop() {
 *     game.update(analogRead(A0), analogRead(A1), false);
 *     game.draw();
 * }
 * ```
 *
 * ### Board Compatibility
 * | Board          | Storage          | Audio              |
 * |----------------|------------------|--------------------|
 * | ESP32          | Preferences/NVS  | tone()/noTone()    |
 * | AVR (Uno/Nano) | EEPROM           | tone()/noTone()    |
 * | ESP8266 / ARM  | None (stub)      | tone()/noTone()    |
 * | Other          | None (stub)      | None (silent stub) |
 */
#ifndef ASTRO_LIB_H
#define ASTRO_LIB_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "AstroMath.h" // Custom math library (no cmath)
#if defined(ESP32)
#  include <Preferences.h>
#elif defined(__AVR__)
#  include <EEPROM.h>
#endif
#include "GameData.h"       // Include shared data definitions FIRST
#include "AudioEngine.h"    // Include the audio engine

/**
 * @class AstroStorage
 * @brief Cross-platform persistent key-value storage abstraction.
 *
 * Wraps platform-specific storage APIs so that the rest of AstroLib
 * can read/write integer values without knowing which backend is in use.
 *
 * | Platform | Backend          | Persistence |
 * |----------|------------------|-------------|
 * | ESP32    | Preferences/NVS  | Yes         |
 * | AVR      | EEPROM (addr 0)  | Yes         |
 * | Other    | No-op stub       | No          |
 *
 * @note On AVR, only a single integer (high score) is stored at address 0.
 *       If you add more persistent values, use different addresses or a
 *       proper serialisation strategy.
 */
class AstroStorage {
public:
#if defined(ESP32)
    Preferences preferences;
    void begin(const char* ns, bool ro) { preferences.begin(ns, ro); }
    int getInt(const char* key, int def) { return preferences.getInt(key, def); }
    void putInt(const char* key, int value) { preferences.putInt(key, value); }
    void end() { preferences.end(); }
#elif defined(__AVR__)
    void begin(const char*, bool) {}
    int getInt(const char*, int def) {
        int value = 0;
        EEPROM.get(0, value);
        return value == -1 ? def : value;
    }
    void putInt(const char*, int value) { EEPROM.put(0, value); }
    void end() {}
#else
    void begin(const char*, bool) {}
    int getInt(const char*, int def) { return def; }
    void putInt(const char*, int) {}
    void end() {}
#endif
};

/**
 * @class AstroLib
 * @brief Top-level Asteroids game engine.
 *
 * Owns all game state (ship, bullets, asteroids, score, lives) and drives
 * the full game loop. Rendering is delegated to an `Adafruit_SSD1306`
 * instance supplied by the user. Audio is handled internally by AudioEngine.
 *
 * ### Typical Usage (in a sketch)
 * 1. Construct with a reference to your display.
 * 2. Optionally call `attachFireButtonPin()` / `attachHyperspaceButtonPin()`.
 * 3. Call `begin(audioPin)` once in `setup()`.
 * 4. Call `update()` and `draw()` every frame inside `loop()`.
 */
class AstroLib { // Renamed class
public:
    /**
     * @brief Constructs the game engine.
     * @param display Reference to an already-constructed Adafruit_SSD1306
     *                display object. The display must be initialised by the
     *                caller (via `display.begin()`) before calling `begin()`.
     */
    AstroLib(Adafruit_SSD1306 &display); // Renamed constructor

    /** @brief Returns the current game state (START, GAME, or GAME_OVER). */
    GameState getCurrentState();
public:
    /// @name Configuration
    /// Call these **before** `begin()` if you want hardware button support.
    /// @{

    /**
     * @brief Registers a digital GPIO pin as the fire button.
     * @param pin GPIO pin number. The pin is configured as INPUT_PULLUP.
     *            The button should connect the pin to GND when pressed.
     *            Pass -1 to disable (fire via joystick button only).
     */
    void attachFireButtonPin(int pin);

    /**
     * @brief Registers a digital GPIO pin as the hyperspace button.
     * @param pin GPIO pin number. Configured as INPUT_PULLUP.
     *            Pass -1 to disable hyperspace via hardware button.
     */
    void attachHyperspaceButtonPin(int pin);
    /// @}

    /// @name Core Methods
    /// @{

    /**
     * @brief Initialises the game engine. Call once in `setup()`.
     *
     * Initialises storage, loads the high score, resets game state,
     * and starts the audio engine.
     *
     * @param audioPin GPIO pin connected to the passive buzzer.
     *                 Pass -1 to disable audio.
     */
    void begin(int audioPin);

    /**
     * @brief Advances the game by one frame. Call every iteration of `loop()`.
     *
     * Reads digital button states, processes joystick input, updates all
     * game objects, handles collisions, and manages state transitions.
     *
     * @param joyX       Raw ADC reading from the joystick X axis (0–4095 for 12-bit).
     * @param joyY       Raw ADC reading from the joystick Y axis (0–4095 for 12-bit).
     * @param joyButtonDown True if the joystick push-button is currently pressed.
     */
    void update(int joyX, int joyY, bool joyButtonDown);

    /**
     * @brief Renders the current frame to the display. Call after `update()`.
     *
     * Clears the display buffer, draws the appropriate screen for the current
     * game state, then flushes the buffer to the physical display.
     */
    void draw();

    /** @brief Returns the current in-game score. */
    int getScore();

    /** @brief Returns the all-time high score loaded from persistent storage. */
    int getHighScore();

    /** @brief Resets the high score to 0 and writes the change to storage. */
    void resetHighScore();
    /// @}

private:
    // Dependencies
    Adafruit_SSD1306 &display;
    AudioEngine audio;
    AstroStorage storage;

    // Hardware Pins
    int fireButtonPin;
    int hyperspaceButtonPin;

    // Game State
    GameState currentState;
    GameObject ship; // These use the definition from GameData.h
    GameObject bullets[MAX_BULLETS];
    GameObject asteroids[MAX_ASTEROIDS];
    int score;
    int lives;
    int highScore;

    // Input & Timing State
    bool fireButtonPressedLastFrame;
    bool hyperspaceButtonPressedLastFrame;
    unsigned long lastFireTime;
    unsigned long shipSpawnTime;
    unsigned long lastHyperspaceTime;
    bool isThrusting;
private:
    // --- Private Helper Methods ---
    // Core Logic
    void resetGame();
    // UPDATED DECLARATION TO MATCH DEFINITION
    void handleInput(int joyX, int joyY, bool anyFireButtonDown, bool digitalHyperspaceDown);
    void updateGameObjects();
    void handleCollisions();
    bool checkLevelClear();
    void spawnNewWave();
    void triggerHyperspace();

    // Object Management & Drawing
    void spawnAsteroid(int size, float x = -1, float y = -1, float initial_vx = 0, float initial_vy = 0);
    int findInactiveBulletSlot();
    int findInactiveAsteroidSlot();
    void wrapAround(GameObject &obj);
    void drawShip(bool invincible);
    void drawAsteroids();
    void drawBullets();
    void drawUI();
    void drawStartMenu();
    void drawGameOverScreen();

    // Utility
    void rotatePoint(float cx, float cy, float angle, float &x, float &y);

    // NVS Helpers
    void loadHighScore();
    void saveHighScore();

};

#endif // ASTRO_LIB_H