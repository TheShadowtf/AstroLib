/**
 * @file GameData.h
 * @brief Shared game data types and tuning constants for AstroLib.
 *
 * Defines the core types used throughout the library:
 * - Screen dimension macros
 * - @ref GameState enum for the game state machine
 * - @ref Vector2D and @ref GameObject structures
 * - Joystick calibration constants
 * - Game tuning constants (ship, bullets, asteroids)
 * - Audio frequency and duration constants
 *
 * All numeric constants are `const` (not `#define`) to provide type safety
 * and IDE autocompletion support.
 */

// GameData.h
#ifndef GAME_DATA_H
#define GAME_DATA_H

#include <Arduino.h>

/// @name Screen Dimensions
/// Pixel dimensions of the connected OLED display.
/// @{
#define SCREEN_WIDTH  128 ///< Display width in pixels
#define SCREEN_HEIGHT 64  ///< Display height in pixels
/// @}

/**
 * @brief Top-level game state machine states.
 *
 * The game cycles through these states in response to player input.
 */
enum GameState {
    START,     ///< Title/start screen — waiting for the player to press fire
    GAME,      ///< Active gameplay
    GAME_OVER  ///< Game over screen — displays final score and high score
};

/**
 * @brief A 2D floating-point vector.
 *
 * Used for both world-space position and per-frame velocity of game objects.
 */
struct Vector2D {
    float x; ///< Horizontal component (pixels, left = 0)
    float y; ///< Vertical component   (pixels, top  = 0)
};

/**
 * @brief Represents any active game entity (ship, bullet, or asteroid).
 *
 * All entities share this structure to keep the codebase simple.
 * Fields that are irrelevant to a given entity type are set to 0 or ignored.
 */
struct GameObject {
    Vector2D pos;    ///< World-space position (pixels)
    Vector2D vel;    ///< Velocity applied each frame (pixels/frame)
    float    angle;  ///< Orientation in radians (0 = right, increases clockwise)
    float    radius; ///< Collision radius in pixels (circle collider)
    bool     active; ///< Whether this object slot is currently in use
    int      lifetime; ///< Remaining lifetime: frames for bullets, ms for ship invincibility
    int      size;   ///< Asteroid size category (LARGE/MEDIUM/SMALL). 0 for ship/bullets.
};

/// @name Joystick Calibration
/// ADC calibration values for a 12-bit analog joystick (0–4095 range).
/// @note Adjust JOYSTICK_CENTER if your board's joystick rests at a different ADC value.
/// @{
const int JOYSTICK_CENTER    = 2048; ///< Expected ADC reading when the joystick is at rest
const int JOYSTICK_DEAD_ZONE = 400;  ///< Inputs within ±this distance of center are ignored
const int JOYSTICK_MAX_THROW = 2047; ///< Maximum deviation from center (4095 - 2048)
/// @}

/// @name Ship Tuning
/// @{
const float SHIP_TURN_SPEED = 0.12f; ///< Maximum rotation per frame in radians
const float SHIP_THRUST     = 0.20f; ///< Maximum thrust acceleration per frame (pixels/frame²)
const float SHIP_FRICTION   = 0.97f; ///< Velocity damping factor applied each frame (<1 = drag)
/// @}

/// @name Bullet Tuning
/// @{
const float BULLET_SPEED    = 3.5f; ///< Bullet travel speed in pixels per frame
const int   BULLET_LIFETIME = 40;   ///< Number of frames before a bullet deactivates
const int   MAX_BULLETS     = 5;    ///< Maximum number of simultaneously active bullets
/// @}

/// @name Asteroid Tuning
/// @{
const float ASTEROID_SPEED_MIN      = 0.5f; ///< Minimum asteroid speed (pixels/frame)
const float ASTEROID_SPEED_MAX      = 1.5f; ///< Maximum asteroid speed (pixels/frame)
const int   MAX_ASTEROIDS           = 10;   ///< Total asteroid pool size (active + dormant)
const int   STARTING_ASTEROIDS      = 3;    ///< Number of large asteroids spawned per wave
const float SHIP_COLLISION_RADIUS   = 4.0f; ///< Ship hitbox radius in pixels
const float BULLET_COLLISION_RADIUS = 1.0f; ///< Bullet hitbox radius in pixels
const int   ASTEROID_SIZE_LARGE     = 10;   ///< Large asteroid radius value
const int   ASTEROID_SIZE_MEDIUM    = 6;    ///< Medium asteroid radius value
const int   ASTEROID_SIZE_SMALL     = 3;    ///< Small asteroid radius value
/// @}

/// @name Timing
/// @{
const unsigned long INVINCIBILITY_DURATION   = 2000; ///< Ship invincibility after spawn/respawn (ms)
const unsigned long FIRE_DEBOUNCE_DELAY      = 150;  ///< Minimum delay between consecutive shots (ms)
const unsigned long HYPERSPACE_COOLDOWN      = 5000; ///< Minimum delay between hyperspace jumps (ms)
const unsigned long HYPERSPACE_INVINCIBILITY = 750;  ///< Invincibility granted after a hyperspace jump (ms)
/// @}

/// @name Audio — Frequencies (Hz) and Durations (ms)
/// @{
const uint16_t SND_SHOOT_FREQ          = 2500; ///< Shoot sound frequency (Hz)
const uint16_t SND_EXPLODE_FREQ        = 300;  ///< Explosion sound frequency (Hz)
const uint16_t SND_THRUST_FREQ_LOW     = 100;  ///< Thrust tone lower bound — min throttle pitch (Hz)
const uint16_t SND_THRUST_FREQ_HIGH    = 250;  ///< Thrust tone upper bound — max throttle pitch (Hz)
const uint16_t SND_HYPERSPACE_FREQ     = 4000; ///< Hyperspace jump sound frequency (Hz)
const uint32_t SND_SHORT_DURATION      = 50;   ///< Duration for short one-shot sounds (ms)
const uint32_t SND_HYPERSPACE_DURATION = 300;  ///< Duration for the hyperspace sound (ms)
/// @}

#endif // GAME_DATA_H