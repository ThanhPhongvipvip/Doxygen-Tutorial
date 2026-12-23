/**
 * @file core.h
 * @ingroup grp_core
 * @brief Core foundations of the GeoCalc library: macros, constants, geometry types, and exceptions.
 * @details Consolidates fundamental building blocks into a unified header file, demonstrating:
 * classic include guard (`#ifndef`), macros (`@def`), hidden documentation blocks
 * (<code>\@cond ... \@endcond</code>), deprecated functions (`[[deprecated]]`), nested `namespace`s,
 * `constexpr`, `extern`, `using`/`typedef`, `enum`/`enum class`, `struct`, `union`, bitfields,
 * and a custom exception class.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @since 1.0.0
 * @copyright MIT License
 */

/**
 * @defgroup grp_core Core — Foundations, Data Types & Exceptions
 * @brief Contains version macros, mathematical constants, base geometry types (`Point2D`, `BoundingBox`,
 * `ShapeStyle`, `RawMetricValue`), the `extern` global variable, and `InvalidGeometryException`.
 */

#ifndef GEO_CORE_H
/**
 * @def GEO_CORE_H
 * @ingroup grp_core
 * @brief Classic include guard preventing duplicate inclusion of `core.h`.
 * @note Other headers in this project use `#pragma once` for comparison.
 */
#define GEO_CORE_H

#include <iosfwd>
#include <stdexcept>
#include <string>

/**
 * @def GEO_VERSION_MAJOR
 * @ingroup grp_core
 * @brief Major version number of the GeoCalc library.
 */
#define GEO_VERSION_MAJOR 1

/**
 * @def GEO_VERSION_MINOR
 * @ingroup grp_core
 * @brief Minor version number of the GeoCalc library.
 */
#define GEO_VERSION_MINOR 0

/**
 * @def GEO_VERSION_PATCH
 * @ingroup grp_core
 * @brief Patch version number of the GeoCalc library.
 */
#define GEO_VERSION_PATCH 0

/**
 * @def GEO_VERSION_STRING
 * @ingroup grp_core
 * @brief Full semantic version string of the GeoCalc library.
 */
#define GEO_VERSION_STRING "1.0.0"

/**
 * @def GEO_CLAMP(val, lo, hi)
 * @ingroup grp_core
 * @brief Clamps a numeric value to the closed interval `[lo, hi]` at preprocessor level.
 * @param val Value to clamp.
 * @param lo Lower bound.
 * @param hi Upper bound.
 * @return Value clamped within `[lo, hi]`.
 * @warning Because this is a macro, arguments may be evaluated multiple times; prefer the template
 * @ref geo::containers::clampValue in modern C++ code.
 */
#define GEO_CLAMP(val, lo, hi) (((val) < (lo)) ? (lo) : (((val) > (hi)) ? (hi) : (val)))

/**
 * @def GEO_DEG_TO_RAD(deg)
 * @ingroup grp_core
 * @brief Converts an angle from degrees to radians.
 * @param deg Angle in degrees.
 * @return Angle in radians (\f$ \text{rad} = \text{deg} \times \frac{\pi}{180} \f$).
 */
#define GEO_DEG_TO_RAD(deg) ((deg) * 0.01745329251994329577)

/// @cond GEO_INTERNAL
/**
 * @def GEO_INTERNAL_EPSILON_FACTOR
 * @brief Internal factor hidden from Doxygen documentation via `@cond ... @endcond`.
 */
#define GEO_INTERNAL_EPSILON_FACTOR 1000.0
/// @endcond

/**
 * @namespace geo
 * @brief Root namespace for the entire GeoCalc geometry library.
 */
namespace geo {

/**
 * @namespace geo::math
 * @brief Nested namespace containing standard mathematical constants.
 */
namespace math {

/**
 * @brief Mathematical constant Pi (\f$ \pi \f$) with `double` precision.
 * @ingroup grp_core
 */
inline constexpr double PI = 3.14159265358979323846;

/**
 * @brief Default floating-point tolerance threshold for real-number comparisons.
 * @ingroup grp_core
 */
inline constexpr double EPSILON = 1e-9;

} // namespace math

/**
 * @brief Returns the constant Pi using the legacy API (deprecated).
 * @ingroup grp_core
 * @return Approximate value of \f$ \pi \f$.
 * @deprecated Since version 1.0.0; use the compile-time constant @ref geo::math::PI instead.
 * @see geo::math::PI
 */
[[deprecated("Sử dụng geo::math::PI thay thế")]]
inline double legacyGetPi() noexcept {
    return 3.14159265358979323846;
}

/**
 * @brief Default number of decimal places used when formatting results.
 * @ingroup grp_core
 * @note Declared `extern` in `core.h` and defined in `src/core.cpp`.
 */
extern int g_defaultPrecision;

/**
 * @brief Standard floating-point type alias (`using`) used throughout for dimensions and coordinates.
 * @ingroup grp_core
 */
using Scalar = double;

/**
 * @brief Shape identifier type alias (traditional `typedef`).
 * @ingroup grp_core
 */
typedef unsigned int ShapeId;

/**
 * @brief Geometry error codes defined as an unscoped `enum`.
 * @ingroup grp_core
 */
enum ShapeError {
    GEO_OK = 0,                      ///< No error; geometry data is valid.
    GEO_ERR_INVALID_DIMENSION = 1,   ///< Non-positive or invalid dimension (radius, side, scale factor).
    GEO_ERR_TRIANGLE_INEQUALITY = 2  ///< Three sides or three vertices violate the triangle inequality.
};

/**
 * @brief Classification of supported 2D geometry shapes (`enum class`).
 * @ingroup grp_core
 */
enum class ShapeType {
    Circle,     ///< Circle shape.
    Rectangle,  ///< Rectangle shape.
    Square,     ///< Square shape (derived from Rectangle).
    Triangle    ///< Triangle shape.
};

/**
 * @brief Length and area measurement units supported for conversion (`enum class`).
 * @ingroup grp_core
 */
enum class Unit {
    Millimeter, ///< Millimeter (mm / mm²).
    Centimeter, ///< Centimeter (cm / cm²).
    Meter       ///< Meter (m / m²).
};

/**
 * @brief Two-dimensional point in the Cartesian plane \f$ (x, y) \f$.
 * @ingroup grp_core
 */
struct Point2D {
    Scalar x = 0.0; ///< X-coordinate (abscissa).
    Scalar y = 0.0; ///< Y-coordinate (ordinate).

    /**
     * @brief Constructs a point at the origin \f$ (0, 0) \f$.
     */
    constexpr Point2D() noexcept = default;

    /**
     * @brief Constructs a point at the given coordinates.
     * @param[in] px X-coordinate value.
     * @param[in] py Y-coordinate value.
     */
    constexpr Point2D(Scalar px, Scalar py) noexcept : x(px), y(py) {}

    /**
     * @brief Computes the Euclidean distance to another point.
     * @details Formula: \f$ d = \sqrt{(x_2 - x_1)^2 + (y_2 - y_1)^2} \f$.
     * @param[in] other Target point to measure distance to.
     * @return Euclidean distance between the two points.
     */
    Scalar distanceTo(const Point2D& other) const noexcept;

    /**
     * @brief Compares two points for equality within @ref geo::math::EPSILON.
     * @param[in] other Point to compare against.
     * @retval true If both coordinates differ by at most @ref geo::math::EPSILON.
     * @retval false If the two points differ.
     */
    bool operator==(const Point2D& other) const noexcept;

    /**
     * @brief Adds the coordinates of two points (vector translation).
     * @param[in] other Point/vector to add.
     * @return New point with component-wise summed coordinates.
     */
    Point2D operator+(const Point2D& other) const noexcept;

    /**
     * @brief Subtracts the coordinates of another point.
     * @param[in] other Point to subtract.
     * @return Resulting difference point/vector.
     */
    Point2D operator-(const Point2D& other) const noexcept;

    /**
     * @brief Overloads the stream insertion operator to print a point as `(x, y)`.
     * @param[in,out] os Output stream.
     * @param[in] pt Point to output.
     * @return Reference to `os`.
     */
    friend std::ostream& operator<<(std::ostream& os, const Point2D& pt);
};

/**
 * @brief Axis-Aligned Bounding Box (AABB) of a 2D shape.
 * @ingroup grp_core
 */
struct BoundingBox {
    Point2D minPoint{}; ///< Bottom-left corner with minimum coordinates.
    Point2D maxPoint{}; ///< Top-right corner with maximum coordinates.

    /**
     * @brief Gets the width of the bounding box.
     * @return Horizontal span \f$ x_{\max} - x_{\min} \f$.
     */
    Scalar width() const noexcept;

    /**
     * @brief Gets the height of the bounding box.
     * @return Vertical span \f$ y_{\max} - y_{\min} \f$.
     */
    Scalar height() const noexcept;

    /**
     * @brief Computes the area of the bounding rectangle.
     * @return Product `width() * height()`.
     */
    Scalar area() const noexcept;
};

/**
 * @brief Demonstrates a `union` storing the same raw measurement across multiple memory representations.
 * @ingroup grp_core
 * @warning Only read the member that was most recently written to avoid Undefined Behavior.
 */
union RawMetricValue {
    double asDouble;       ///< Double-precision floating-point value (64-bit).
    float asFloat;         ///< Single-precision floating-point value (32-bit).
    long long asScaledInt; ///< Scaled integer representation.
};

/**
 * @brief Graphical rendering attributes of a shape, demonstrating C++ bitfields.
 * @ingroup grp_core
 */
struct ShapeStyle {
    unsigned int filled : 1;      ///< Fill flag (`1`: filled, `0`: outline only).
    unsigned int dashed : 1;      ///< Dashed stroke flag (`1`: dashed, `0`: solid).
    unsigned int visible : 1;     ///< Visibility flag (`1`: visible, `0`: hidden).
    unsigned int strokeWidth : 4; ///< Stroke width from `0` to `15` pixels (4 bits).
    std::string color;            ///< Color name or HEX color code (defaults to `"black"`).

    /**
     * @brief Constructs the default style (filled, solid, visible, 2px stroke, black).
     */
    ShapeStyle();

    /**
     * @brief Constructs a custom rendering style.
     * @param[in] isFilled Whether the interior is filled.
     * @param[in] isDashed Whether the outline is dashed.
     * @param[in] isVisible Whether the shape is visible.
     * @param[in] widthPx Stroke width in pixels (clamped to a maximum of 15).
     * @param[in] strokeColor Name or code of the stroke color.
     */
    ShapeStyle(bool isFilled,
               bool isDashed,
               bool isVisible,
               unsigned int widthPx,
               std::string strokeColor);
};

/**
 * @class InvalidGeometryException
 * @ingroup grp_core
 * @brief Exception thrown when shape construction or transformation parameters are invalid.
 * @details Inherits from `std::invalid_argument` and attaches a @ref ShapeError code.
 */
class InvalidGeometryException : public std::invalid_argument {
public:
    /**
     * @brief Constructs the exception with an error code and descriptive message.
     * @param[in] code Geometry error code from @ref ShapeError.
     * @param[in] message Descriptive error message.
     */
    explicit InvalidGeometryException(ShapeError code, const std::string& message)
        : std::invalid_argument(message), code_(code) {}

    /**
     * @brief Retrieves the error code associated with this exception.
     * @return Corresponding @ref ShapeError code.
     */
    ShapeError errorCode() const noexcept {
        return code_;
    }

private:
    ShapeError code_; ///< Detailed geometry error code.
};

} // namespace geo

#endif // GEO_CORE_H
