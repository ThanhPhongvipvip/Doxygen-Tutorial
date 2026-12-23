/**
 * @file circle.h
 * @ingroup grp_shapes
 * @brief Definition of the @ref geo::Circle class.
 * @author GeoCalc Team
 * @version 1.0.0
 */

#pragma once

#include "shape.h"

namespace geo {

/**
 * @class Circle
 * @ingroup grp_shapes
 * @brief Represents a circle defined by a positive radius.
 * @details Usage example from `src/main.cpp`:
 * @snippet main.cpp circle_demo
 */
class Circle final : public Shape {
public:
    /**
     * @brief Constructs a circle with the given radius.
     * @param[in] radius Radius of the circle (\f$ r > 0 \f$).
     * @throws std::invalid_argument If `radius` is non-finite or `<= 0`.
     */
    explicit Circle(double radius);

    /**
     * @brief Computes the area of the circle (\f$ A = \pi r^2 \f$).
     * @return Circle area.
     */
    double area() const noexcept override;

    /**
     * @brief Computes the circumference of the circle (\f$ P = 2\pi r \f$).
     * @return Circle perimeter.
     */
    double perimeter() const noexcept override;

    /**
     * @brief Returns `"Circle"`.
     * @return Shape name.
     */
    const char* name() const noexcept override;

    /**
     * @brief Gets the circle's radius.
     * @return Radius value \f$ r \f$.
     */
    double radius() const noexcept;

private:
    double radius_; ///< Circle radius (\f$ r > 0 \f$).
};

} // namespace geo
