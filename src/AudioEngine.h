/**
 * @file AudioEngine.h
 * @brief Cross-platform audio engine for AstroLib.
 *
 * Manages all game sound effects using Arduino's `tone()`/`noTone()` API.
 * On platforms that do not support `tone()` (i.e. not ESP32 or AVR), all
 * audio calls compile to no-ops via the @ref ASTRO_TONE_SUPPORTED macro,
 * so the rest of the library will compile and run silently on those boards.
 *
 * Supported sounds:
 * - **One-shot:** shoot, explosion, hyperspace
 * - **Continuous:** variable-pitch thrust tone
 */
#ifndef AUDIO_ENGINE_H
#define AUDIO_ENGINE_H

#include <Arduino.h>
#include "GameData.h"

/**
 * @def ASTRO_TONE_SUPPORTED
 * @brief 1 if the target board supports Arduino `tone()`/`noTone()`, 0 otherwise.
 *
 * Boards with confirmed support: ESP32, AVR (Uno, Nano, Mega, etc.).
 * On unsupported boards all `playTone()`/`stopTone()` calls are compiled out.
 */
#if defined(ESP32) || defined(__AVR__)
#  define ASTRO_TONE_SUPPORTED 1
#else
#  define ASTRO_TONE_SUPPORTED 0
#endif

/**
 * @class AudioEngine
 * @brief Manages all game audio output through a single passive buzzer pin.
 *
 * ### Usage
 * 1. Call `begin(pin)` once in `setup()` with the buzzer GPIO pin number.
 *    Pass `-1` to disable audio entirely.
 * 2. Call `update()` every game frame so that timed sounds expire correctly
 *    and the thrust tone is seamlessly resumed after one-shot sounds finish.
 * 3. Call the relevant play/start/stop methods in response to game events.
 */
class AudioEngine {
public:
    /** @brief Default constructor. Audio is inactive until `begin()` is called. */
    AudioEngine();

    /**
     * @brief Initialises the audio engine.
     * @param pin GPIO pin number connected to the passive buzzer.
     *            Pass -1 (or 255) to disable audio without errors.
     */
    void begin(uint8_t pin);

    /**
     * @brief Must be called every game frame to manage timed sound durations.
     *
     * Detects when a one-shot sound has expired and, if thrust is still active,
     * resumes the continuous thrust tone automatically.
     */
    void update();

    /** @brief Plays a short shoot sound, interrupting thrust audio temporarily. */
    void playShootSound();

    /** @brief Plays a short explosion sound and cancels any active thrust tone. */
    void playExplosionSound();

    /** @brief Plays the hyperspace jump sound and cancels any active thrust tone. */
    void playHyperspaceSound();

    /**
     * @brief Starts the continuous variable-pitch thrust sound.
     * @param intensity Throttle level in [0.0, 1.0].
     *                  0.0 = lowest pitch (SND_THRUST_FREQ_LOW),
     *                  1.0 = highest pitch (SND_THRUST_FREQ_HIGH).
     *                  Defaults to 1.0.
     * @note Has no effect if the thrust sound is already playing.
     */
    void startThrustSound(float intensity = 1.0f);

    /** @brief Stops the continuous thrust sound if it is currently active. */
    void stopThrustSound();

    /** @brief Immediately stops all audio output and resets all sound state. */
    void stopAllSounds();

private:
    uint8_t       buzzerPin;             ///< GPIO pin number of the buzzer
    bool          initialized;           ///< True after `begin()` has been called with a valid pin
    bool          thrustSoundActive;     ///< True while the thrust tone should be sustained
    uint16_t      currentContinuousFreq; ///< Frequency of the current continuous tone; 0 = none playing
    unsigned long soundEndTime;          ///< `millis()` value at which current one-shot sound expires (0 = no deadline)

    /**
     * @brief Internal: plays a tone on the buzzer via `tone()`.
     * @param freq     Frequency in Hz. Pass 0 to call `stopTone()` instead.
     * @param duration Duration in ms. Pass 0 for a sustained (continuous) tone.
     */
    void playTone(uint16_t freq, uint32_t duration = 0);

    /** @brief Internal: silences the buzzer and clears tone-tracking state. */
    void stopTone();
};

#endif // AUDIO_ENGINE_H