/**
 * @file triangle.cpp
 * @ingroup grp_shapes
 * @brief Implementation of @ref geo::Triangle.
 */

#include "triangle.h"

#include <cmath>
#include <stdexcept>

namespace geo {

Triangle::Triangle(double a, double b, double c) : a_(a), b_(b), c_(c) {
    validatePositive(a_, "Triangle side 'a' must be greater than 0.");
    validatePositive(b_, "Triangle side 'b' must be greater than 0.");
    validatePositive(c_, "Triangle side 'c' must be greater than 0.");
    if ((a_ + b_ <= c_ + EPSILON) ||
        (a_ + c_ <= b_ + EPSILON) ||
        (b_ + c_ <= a_ + EPSILON)) {
        throw std::invalid_argument("Triangle sides violate the triangle inequality.");
    }
}

double Triangle::area() const noexcept {
    const double s = 0.5 * perimeter();
    const double radicand = s * (s - a_) * (s - b_) * (s - c_);
    return (radicand > 0.0) ? std::sqrt(radicand) : 0.0;
}

double Triangle::perimeter() const noexcept {
    return a_ + b_ + c_;
}

const char* Triangle::name() const noexcept {
    return "Triangle";
}

double Triangle::sideA() const noexcept {
    return a_;
}

double Triangle::sideB() const noexcept {
    return b_;
}

double Triangle::sideC() const noexcept {
    return c_;
}

} // namespace geo
