/**
 * @file circle.cpp
 * @ingroup grp_shapes
 * @brief Implementation of the circle class @ref geo::shapes::Circle.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#include "geo/shapes/circle.h"

#include <iomanip>
#include <sstream>
#include <utility>

namespace geo::shapes {

Circle::Circle(Scalar radius, Point2D center, std::string name)
    : Shape(std::move(name)), radius_(radius), center_(center) {
    validatePositive(radius_, "Bán kính hình tròn phải lớn hơn 0.");
}

Scalar Circle::area() const noexcept {
    return math::PI * radius_ * radius_;
}

Scalar Circle::perimeter() const noexcept {
    return 2.0 * math::PI * radius_;
}

BoundingBox Circle::boundingBox() const noexcept {
    return BoundingBox{
        Point2D{center_.x - radius_, center_.y - radius_},
        Point2D{center_.x + radius_, center_.y + radius_}
    };
}

ShapeType Circle::type() const noexcept {
    return ShapeType::Circle;
}

std::unique_ptr<Shape> Circle::clone() const {
    return std::make_unique<Circle>(*this);
}

void Circle::scale(Scalar factor) {
    validatePositive(factor, "Hệ số co giãn hình tròn phải lớn hơn 0.");
    radius_ *= factor;
}

std::string Circle::toString() const {
    std::ostringstream detail;
    detail << std::fixed << std::setprecision(safePrecision())
           << "(Hình tròn: r=" << radius_
           << ", tâm=" << center_ << ")";
    return formatSummary(detail.str());
}

Scalar Circle::radius() const noexcept {
    return radius_;
}

Scalar Circle::diameter() const noexcept {
    return 2.0 * radius_;
}

Point2D Circle::center() const noexcept {
    return center_;
}

void Circle::setRadius(Scalar newRadius) {
    validatePositive(newRadius, "Bán kính mới phải lớn hơn 0.");
    radius_ = newRadius;
}

} // namespace geo::shapes
