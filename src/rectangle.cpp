/**
 * @file rectangle.cpp
 * @ingroup grp_shapes
 * @brief Implementation of @ref geo::Rectangle.
 */

#include "rectangle.h"

namespace geo {

Rectangle::Rectangle(double width, double height) : width_(width), height_(height) {
    validatePositive(width_, "Rectangle width must be greater than 0.");
    validatePositive(height_, "Rectangle height must be greater than 0.");
}

double Rectangle::area() const noexcept {
    return width_ * height_;
}

double Rectangle::perimeter() const noexcept {
    return 2.0 * (width_ + height_);
}

const char* Rectangle::name() const noexcept {
    return "Rectangle";
}

double Rectangle::width() const noexcept {
    return width_;
}

double Rectangle::height() const noexcept {
    return height_;
}

} // namespace geo
