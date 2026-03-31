/**
 * @file AudioEngine.cpp
 * @brief Implementation of the cross-platform AudioEngine.
 *
 * Audio output is routed through Arduino's `tone()`/`noTone()` API.
 * When ASTRO_TONE_SUPPORTED is 0 (unsupported board), all tone calls
 * are compiled out, leaving the rest of the engine functional but silent.
 */
#include "AudioEngine.h"
#include <Arduino.h>

AudioEngine::AudioEngine() :
    buzzerPin(-1), initialized(false), thrustSoundActive(false),
    currentContinuousFreq(0), soundEndTime(0)
{}

void AudioEngine::begin(uint8_t pin) {
    buzzerPin = pin;
    stopTone(); // Ensure silence initially
    initialized = true;
    Serial.print("Audio Engine initialized on pin: ");
    Serial.println(pin);
    Serial.println("Using Arduino tone()/noTone()");
}

void AudioEngine::playTone(uint16_t freq, uint32_t duration) {
    if (!initialized) return;
    if (freq > 0) {
        if (duration > 0) {
            tone(buzzerPin, freq, duration);
            soundEndTime = millis() + duration + 5; // Add small buffer
            currentContinuousFreq = 0;
        } else {
            tone(buzzerPin, freq);
            soundEndTime = 0;
            currentContinuousFreq = freq;
        }
    } else {
        stopTone();
    }
}

void AudioEngine::stopTone() {
    if (!initialized) return;
    noTone(buzzerPin);
    currentContinuousFreq = 0;
    soundEndTime = 0;
}

void AudioEngine::playShootSound() {
    if (!initialized) return;
    // Stop continuous thrust if it's playing
    if (currentContinuousFreq >= SND_THRUST_FREQ_LOW && currentContinuousFreq <= SND_THRUST_FREQ_HIGH) {
         stopTone();
    }
    playTone(SND_SHOOT_FREQ, SND_SHORT_DURATION);
}

void AudioEngine::playExplosionSound() {
    if (!initialized) return;
    thrustSoundActive = false; // Stop thrust state
    // Stop continuous thrust if it's playing
    if (currentContinuousFreq >= SND_THRUST_FREQ_LOW && currentContinuousFreq <= SND_THRUST_FREQ_HIGH) {
        stopTone();
    }
    playTone(SND_EXPLODE_FREQ, SND_SHORT_DURATION * 2);
}

void AudioEngine::playHyperspaceSound() {
    if (!initialized) return;
    thrustSoundActive = false; // Stop thrust state
    // Stop continuous thrust if it's playing
    if (currentContinuousFreq >= SND_THRUST_FREQ_LOW && currentContinuousFreq <= SND_THRUST_FREQ_HIGH) {
        stopTone();
    }
    playTone(SND_HYPERSPACE_FREQ, SND_HYPERSPACE_DURATION);
}

void AudioEngine::startThrustSound(float intensity) {
    if (!initialized || thrustSoundActive) return; // Already playing — don't restart
    thrustSoundActive = true;

    // Clamp intensity to [0, 1] and map it to the thrust frequency range
    intensity = max(0.0f, min(1.0f, intensity));
    uint16_t thrustFreq = SND_THRUST_FREQ_LOW +
        (uint16_t)((SND_THRUST_FREQ_HIGH - SND_THRUST_FREQ_LOW) * intensity);

    // Only start the tone if no other sound is currently playing
    unsigned long currentTime = millis();
    if (soundEndTime == 0 || currentTime >= soundEndTime ) {
        playTone(thrustFreq, 0); // 0 duration = continuous
    }
}

void AudioEngine::stopThrustSound() {
    if (!initialized || !thrustSoundActive) return;
    thrustSoundActive = false;
    // Only stop if the current continuous tone is within the thrust range
    if (currentContinuousFreq >= SND_THRUST_FREQ_LOW && currentContinuousFreq <= SND_THRUST_FREQ_HIGH) {
        stopTone();
    }
}

void AudioEngine::stopAllSounds() {
     thrustSoundActive = false;
     stopTone();
}


void AudioEngine::update() {
    if (!initialized) return;
    unsigned long currentTime = millis();

    // Check if the current one-shot sound's duration has elapsed
    if (soundEndTime > 0 && currentTime >= soundEndTime) {
        currentContinuousFreq = 0; // Mark: no continuous tone is playing
        soundEndTime = 0;          // Clear the deadline

        // If thrust was ongoing while the one-shot sound played, resume it now
        if (thrustSoundActive) {
             startThrustSound(1.0f);
        }
    }
    // Failsafe: if thrust should be active but nothing is playing, restart it
    else if (thrustSoundActive && currentContinuousFreq == 0 && soundEndTime == 0) {
        startThrustSound(1.0f);
    }
}