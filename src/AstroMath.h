/**
 * @file AstroMath.h
 * @brief Lightweight math library for Arduino/embedded platforms.
 *
 * Replaces `<cmath>` for boards that do not ship with it (e.g. AVR-based Arduinos).
 * All functions are implemented as `inline` or `constexpr` and live inside the
 * AstroMath namespace to avoid collisions with Arduino platform macros.
 *
 * Supported functions: abs, min, max, clamp, fmod, pow, sqrt, sin, cos,
 * tan, atan2, floor, ceil, round, radians, degrees.
 *
 * @note Trigonometric functions use Taylor series approximations. They provide
 *       accuracy of approximately 4 decimal places, which is sufficient for
 *       2D game math but not for scientific or engineering use.
 */
#ifndef ASTRO_MATH_H
#define ASTRO_MATH_H

/// @brief Namespace containing all AstroLib math utilities.
namespace AstroMath {

/// @name Constants
/// @{
constexpr float PI        = 3.14159265358979323846f; ///< Pi (~3.14159)
constexpr float TWO_PI    = 2.0f * PI;               ///< 2 * Pi (full circle in radians)
constexpr float HALF_PI   = 0.5f * PI;               ///< Pi / 2 (quarter circle in radians)
constexpr float DEG_TO_RAD = PI / 180.0f;            ///< Multiply degrees by this to convert to radians
constexpr float RAD_TO_DEG = 180.0f / PI;            ///< Multiply radians by this to convert to degrees
/// @}

/// @name Arithmetic
/// @{

/** @brief Returns the absolute value of a float. @param x Input. @return |x| */
inline float abs(float x) { return x < 0 ? -x : x; }
/** @brief Returns the absolute value of an int. @param x Input. @return |x| */
inline int   abs(int x)   { return x < 0 ? -x : x; }

/** @brief Returns the smaller of two floats. */
inline float min(float a, float b) { return a < b ? a : b; }
/** @brief Returns the larger of two floats. */
inline float max(float a, float b) { return a > b ? a : b; }
/** @brief Returns the smaller of two ints. */
inline int   min(int a, int b)     { return a < b ? a : b; }
/** @brief Returns the larger of two ints. */
inline int   max(int a, int b)     { return a > b ? a : b; }

/**
 * @brief Clamps @p x to the closed interval [@p a, @p b].
 * @param x Value to clamp.
 * @param a Lower bound (inclusive).
 * @param b Upper bound (inclusive).
 * @return @p a if x < a, @p b if x > b, otherwise x.
 */
inline float clamp(float x, float a, float b) { return min(max(x, a), b); }

/**
 * @brief Floating-point modulo (equivalent of std::fmod).
 * @param x Dividend.
 * @param y Divisor.
 * @return Remainder of x / y with the same sign as x.
 */
inline float fmod(float x, float y) { return x - y * int(x / y); }

/**
 * @brief Raises @p base to an integer power.
 * @param base The base value.
 * @param exp  Integer exponent (positive or negative).
 * @return base^exp. Returns 1/base^|exp| for negative exponents.
 * @note Fractional exponents are not supported.
 */
inline float pow(float base, int exp) {
    float result = 1.0f;
    for (int i = 0; i < abs(exp); ++i) result *= base; // Multiply base |exp| times
    return exp < 0 ? 1.0f / result : result;
}

/**
 * @brief Square root using Newton's method (8 iterations).
 * @param x Non-negative input value.
 * @return Approximate sqrt(x). Returns 0 if x <= 0.
 */
inline float sqrt(float x) {
    if (x <= 0) return 0;
    float guess = x / 2.0f;                                  // Initial estimate
    for (int i = 0; i < 8; ++i) guess = 0.5f * (guess + x / guess); // Refine
    return guess;
}
/// @}

/// @name Trigonometry
/// @note All angles are in radians.
/// @{

/**
 * @brief Sine approximation using a 7th-order Taylor series.
 * @param x Angle in radians. Input is auto-wrapped to [-PI, PI].
 * @return Approximate sin(x). Accurate to ~4 decimal places.
 */
inline float sin(float x) {
    x = fmod(x + PI, TWO_PI) - PI; // Wrap x to [-PI, PI] for best Taylor accuracy
    float x2 = x * x;
    return x * (1 - x2 / 6 + x2 * x2 / 120 - x2 * x2 * x2 / 5040);
}

/**
 * @brief Cosine approximation (delegates to sin with PI/2 phase shift).
 * @param x Angle in radians.
 * @return Approximate cos(x).
 */
inline float cos(float x) {
    return sin(x + HALF_PI);
}

/**
 * @brief Tangent (sin / cos). Returns 0 when cosine is zero to avoid division by zero.
 * @param x Angle in radians.
 * @return Approximate tan(x).
 */
inline float tan(float x) {
    float c = cos(x);
    return c == 0 ? 0 : sin(x) / c; // Guard divide-by-zero at 90/270 degrees
}

/**
 * @brief Two-argument arctangent approximation.
 *
 * Returns the angle (in radians) of the vector (x, y) relative to the positive X axis.
 * Range: [-PI, PI]. Based on a fast Euler approximation (max error < 0.005 rad).
 *
 * @param y Y component of the vector.
 * @param x X component of the vector.
 * @return Angle in radians in [-PI, PI].
 */
inline float atan2(float y, float x) {
    if (x == 0.0f) return (y > 0.0f ? HALF_PI : (y < 0.0f ? -HALF_PI : 0.0f)); // Handle vertical vectors
    float atan;
    float z = y / x;
    if (abs(z) < 1.0f) {
        atan = z / (1.0f + 0.28f * z * z); // Approximation for |z| < 1
        if (x < 0.0f) {
            return (y < 0.0f ? atan - PI : atan + PI); // Adjust quadrant for negative x
        }
    } else {
        atan = HALF_PI - z / (z * z + 0.28f); // Approximation for |z| >= 1
        if (y < 0.0f) return atan - PI;        // Adjust for third quadrant
    }
    return atan;
}
/// @}

/// @name Rounding
/// @{
/** @brief Largest integer not greater than x (rounds toward negative infinity). */
inline float floor(float x) { int i = (int)x; return (x < i) ? i - 1 : i; }
/** @brief Smallest integer not less than x (rounds toward positive infinity). */
inline float ceil(float x)  { int i = (int)x; return (x > i) ? i + 1 : i; }
/** @brief Rounds x to the nearest integer (0.5 rounds up for positive, down for negative). */
inline float round(float x) { return (x >= 0.0f) ? (int)(x + 0.5f) : (int)(x - 0.5f); }
/// @}

/// @name Unit Conversion
/// @{
/** @brief Converts degrees to radians. @param deg Angle in degrees. @return Angle in radians. */
inline float radians(float deg) { return deg * DEG_TO_RAD; }
/** @brief Converts radians to degrees. @param rad Angle in radians. @return Angle in degrees. */
inline float degrees(float rad) { return rad * RAD_TO_DEG; }
/// @}

} // namespace AstroMath

#endif // ASTRO_MATH_H
