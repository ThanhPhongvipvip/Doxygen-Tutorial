/**
 * @file triangle.h
 * @ingroup grp_shapes
 * @brief Definition of the @ref geo::Triangle class.
 * @author GeoCalc Team
 * @version 1.0.0
 */

#pragma once

#include "shape.h"

namespace geo {

/**
 * @class Triangle
 * @ingroup grp_shapes
 * @brief Represents a triangle defined by three side lengths.
 * @details Computes area using Heron's formula:
 * \f[
 *   s = \frac{a + b + c}{2}, \qquad A = \sqrt{s(s - a)(s - b)(s - c)}
 * \f]
 *
 * Usage example from `src/main.cpp`:
 * @snippet main.cpp triangle_demo
 */
class Triangle final : public Shape {
public:
    /**
     * @brief Constructs a triangle from three side lengths.
     * @param[in] a Length of the first side.
     * @param[in] b Length of the second side.
     * @param[in] c Length of the third side.
     * @throws std::invalid_argument If any side is non-finite, `<= 0`, or violates the triangle inequality.
     */
    Triangle(double a, double b, double c);

    /**
     * @brief Computes the area of the triangle using Heron's formula.
     * @return Triangle area.
     */
    double area() const noexcept override;

    /**
     * @brief Computes the perimeter of the triangle (\f$ P = a + b + c \f$).
     * @return Triangle perimeter.
     */
    double perimeter() const noexcept override;

    /**
     * @brief Returns `"Triangle"`.
     * @return Shape name.
     */
    const char* name() const noexcept override;

    /**
     * @brief Gets the length of side `a`.
     * @return Side `a`.
     */
    double sideA() const noexcept;

    /**
     * @brief Gets the length of side `b`.
     * @return Side `b`.
     */
    double sideB() const noexcept;

    /**
     * @brief Gets the length of side `c`.
     * @return Side `c`.
     */
    double sideC() const noexcept;

private:
    double a_; ///< Length of the first side.
    double b_; ///< Length of the second side.
    double c_; ///< Length of the third side.
};

} // namespace geo
