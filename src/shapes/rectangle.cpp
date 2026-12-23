/**
 * @file rectangle.cpp
 * @ingroup grp_shapes
 * @brief Implementation of the rectangle class @ref geo::shapes::Rectangle and square class @ref geo::shapes::Square.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#include "geo/shapes/rectangle.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

namespace geo::shapes {

Rectangle::Rectangle(Scalar width, Scalar height, Point2D origin, std::string name)
    : Shape(std::move(name)), width_(width), height_(height), origin_(origin) {
    validatePositive(width_, "Chiều rộng và chiều cao hình chữ nhật phải lớn hơn 0.");
    validatePositive(height_, "Chiều rộng và chiều cao hình chữ nhật phải lớn hơn 0.");
}

Scalar Rectangle::area() const noexcept {
    return width_ * height_;
}

Scalar Rectangle::perimeter() const noexcept {
    return 2.0 * (width_ + height_);
}

BoundingBox Rectangle::boundingBox() const noexcept {
    return BoundingBox{
        origin_,
        Point2D{origin_.x + width_, origin_.y + height_}
    };
}

ShapeType Rectangle::type() const noexcept {
    return ShapeType::Rectangle;
}

std::unique_ptr<Shape> Rectangle::clone() const {
    return std::make_unique<Rectangle>(*this);
}

void Rectangle::scale(Scalar factor) {
    scale(factor, factor);
}

void Rectangle::scale(Scalar factorX, Scalar factorY) {
    validatePositive(factorX, "Hệ số co giãn theo hai trục phải lớn hơn 0.");
    validatePositive(factorY, "Hệ số co giãn theo hai trục phải lớn hơn 0.");
    width_ *= factorX;
    height_ *= factorY;
}

std::string Rectangle::toString() const {
    std::ostringstream detail;
    detail << std::fixed << std::setprecision(safePrecision())
           << "(" << (type() == ShapeType::Square ? "Hình vuông" : "Hình chữ nhật")
           << ": w=" << width_ << ", h=" << height_ << ")";
    return formatSummary(detail.str());
}

Scalar Rectangle::width() const noexcept {
    return width_;
}

Scalar Rectangle::height() const noexcept {
    return height_;
}

Point2D Rectangle::origin() const noexcept {
    return origin_;
}

Scalar Rectangle::diagonal() const noexcept {
    return std::hypot(width_, height_);
}

bool Rectangle::isSquare() const noexcept {
    return std::abs(width_ - height_) <= math::EPSILON;
}

Rectangle Rectangle::createSquare(Scalar side, Point2D origin) {
    return Rectangle(side, side, origin, "SquareRect");
}

Square::Square(Scalar side, Point2D origin, std::string name)
    : Rectangle(side, side, origin, std::move(name)) {}

Scalar Square::side() const noexcept {
    return width_;
}

ShapeType Square::type() const noexcept {
    return ShapeType::Square;
}

std::unique_ptr<Shape> Square::clone() const {
    return std::make_unique<Square>(*this);
}

void Square::scale(Scalar factorX, Scalar factorY) {
    validatePositive(factorX, "Hệ số co giãn hình vuông phải lớn hơn 0.");
    validatePositive(factorY, "Hệ số co giãn hình vuông phải lớn hơn 0.");
    if (std::abs(factorX - factorY) > math::EPSILON) {
        throw InvalidGeometryException(
            GEO_ERR_INVALID_DIMENSION,
            "Hình vuông yêu cầu hệ số co giãn theo trục X và Y phải bằng nhau.");
    }
    Rectangle::scale(factorX, factorX);
}

} // namespace geo::shapes
