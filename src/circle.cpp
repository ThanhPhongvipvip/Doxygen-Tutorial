/**
 * @file circle.cpp
 * @ingroup grp_shapes
 * @brief Implementation of @ref geo::Circle.
 */

#include "circle.h"

namespace geo {

Circle::Circle(double radius) : radius_(radius) {
    validatePositive(radius_, "Circle radius must be greater than 0.");
}

double Circle::area() const noexcept {
    return PI * radius_ * radius_;
}

double Circle::perimeter() const noexcept {
    return 2.0 * PI * radius_;
}

const char* Circle::name() const noexcept {
    return "Circle";
}

double Circle::radius() const noexcept {
    return radius_;
}

} // namespace geo
