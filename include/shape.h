/**
 * @file shape.h
 * @ingroup grp_shapes
 * @brief Abstract base class @ref geo::Shape and mathematical constants.
 * @author GeoCalc Team
 * @version 1.0.0
 */

/**
 * @defgroup grp_shapes 2D Shapes
 * @brief Abstract base class `Shape` and concrete 2D shapes: `Circle`, `Rectangle`, and `Triangle`.
 */

#pragma once

#include <cmath>
#include <stdexcept>

/**
 * @namespace geo
 * @brief Root namespace of the GeoCalc 2D geometry library.
 */
namespace geo {

/**
 * @brief Mathematical constant Pi (\f$ \pi \f$).
 * @ingroup grp_shapes
 */
inline constexpr double PI = 3.14159265358979323846;

/**
 * @brief Floating-point tolerance used for geometric validation.
 * @ingroup grp_shapes
 */
inline constexpr double EPSILON = 1e-9;

/**
 * @class Shape
 * @ingroup grp_shapes
 * @brief Abstract base class representing a 2D geometric shape.
 */
class Shape {
public:
    /**
     * @brief Virtual destructor for safe polymorphic cleanup.
     */
    virtual ~Shape() = default;

    /**
     * @brief Computes the area of the shape.
     * @return Area (always positive).
     */
    virtual double area() const noexcept = 0;

    /**
     * @brief Computes the perimeter of the shape.
     * @return Perimeter (always positive).
     */
    virtual double perimeter() const noexcept = 0;

    /**
     * @brief Returns the display name of the shape type.
     * @return Null-terminated shape name string.
     */
    virtual const char* name() const noexcept = 0;

protected:
    /**
     * @brief Validates that a geometric dimension is finite and strictly positive.
     * @param[in] value Dimension value to check.
     * @param[in] message Error message if validation fails.
     * @throws std::invalid_argument If `value` is non-finite or `<= 0`.
     */
    static void validatePositive(double value, const char* message) {
        if (!std::isfinite(value) || value <= 0.0) {
            throw std::invalid_argument(message);
        }
    }
};

} // namespace geo
