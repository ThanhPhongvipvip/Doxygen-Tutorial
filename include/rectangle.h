/**
 * @file rectangle.h
 * @ingroup grp_shapes
 * @brief Definition of the @ref geo::Rectangle class.
 * @author GeoCalc Team
 * @version 1.0.0
 */

#pragma once

#include "shape.h"

namespace geo {

/**
 * @class Rectangle
 * @ingroup grp_shapes
 * @brief Represents a rectangle defined by positive width and height.
 * @details Usage example from `src/main.cpp`:
 * @snippet main.cpp rectangle_demo
 */
class Rectangle final : public Shape {
public:
    /**
     * @brief Constructs a rectangle with the given width and height.
     * @param[in] width Rectangle width (\f$ w > 0 \f$).
     * @param[in] height Rectangle height (\f$ h > 0 \f$).
     * @throws std::invalid_argument If `width` or `height` is non-finite or `<= 0`.
     */
    Rectangle(double width, double height);

    /**
     * @brief Computes the area of the rectangle (\f$ A = w \times h \f$).
     * @return Rectangle area.
     */
    double area() const noexcept override;

    /**
     * @brief Computes the perimeter of the rectangle (\f$ P = 2(w + h) \f$).
     * @return Rectangle perimeter.
     */
    double perimeter() const noexcept override;

    /**
     * @brief Returns `"Rectangle"`.
     * @return Shape name.
     */
    const char* name() const noexcept override;

    /**
     * @brief Gets the rectangle's width.
     * @return Width value \f$ w \f$.
     */
    double width() const noexcept;

    /**
     * @brief Gets the rectangle's height.
     * @return Height value \f$ h \f$.
     */
    double height() const noexcept;

private:
    double width_;  ///< Rectangle width (\f$ w > 0 \f$).
    double height_; ///< Rectangle height (\f$ h > 0 \f$).
};

} // namespace geo
