/**
 * @file triangle.cpp
 * @ingroup grp_shapes
 * @brief Implementation of the triangle class @ref geo::shapes::Triangle.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#include "geo/shapes/triangle.h"
#include "geo/utils.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

namespace geo::shapes {

void Triangle::validateSides(Scalar a, Scalar b, Scalar c) {
    validatePositive(a, "Độ dài ba cạnh tam giác phải lớn hơn 0.");
    validatePositive(b, "Độ dài ba cạnh tam giác phải lớn hơn 0.");
    validatePositive(c, "Độ dài ba cạnh tam giác phải lớn hơn 0.");
    if ((a + b <= c + math::EPSILON) ||
        (a + c <= b + math::EPSILON) ||
        (b + c <= a + math::EPSILON)) {
        throw InvalidGeometryException(
            GEO_ERR_TRIANGLE_INEQUALITY,
            "Ba cạnh không thỏa mãn bất đẳng thức tam giác.");
    }
}

Triangle::Triangle(Scalar a, Scalar b, Scalar c, std::string name)
    : Shape(std::move(name)), a_(a), b_(b), c_(c), vertices_(std::nullopt) {
    validateSides(a_, b_, c_);
}

Triangle::Triangle(const Vertices& vertices, std::string name)
    : Shape(std::move(name)),
      a_(vertices.p1.distanceTo(vertices.p2)),
      b_(vertices.p2.distanceTo(vertices.p3)),
      c_(vertices.p3.distanceTo(vertices.p1)),
      vertices_(vertices) {
    const Scalar cross = (vertices.p2.x - vertices.p1.x) * (vertices.p3.y - vertices.p1.y) -
                         (vertices.p2.y - vertices.p1.y) * (vertices.p3.x - vertices.p1.x);
    if (!std::isfinite(cross) || std::abs(cross) <= math::EPSILON) {
        throw InvalidGeometryException(
            GEO_ERR_TRIANGLE_INEQUALITY,
            "Ba đỉnh tam giác bị trùng hoặc thẳng hàng.");
    }
    validateSides(a_, b_, c_);
}

Scalar Triangle::area() const noexcept {
    const Scalar s = semiPerimeter();
    const Scalar radicand = s * (s - a_) * (s - b_) * (s - c_);
    return (radicand > 0.0) ? std::sqrt(radicand) : 0.0;
}

Scalar Triangle::perimeter() const noexcept {
    return a_ + b_ + c_;
}

BoundingBox Triangle::boundingBox() const noexcept {
    if (vertices_.has_value()) {
        const auto& v = *vertices_;
        const Scalar minX = std::min({v.p1.x, v.p2.x, v.p3.x});
        const Scalar minY = std::min({v.p1.y, v.p2.y, v.p3.y});
        const Scalar maxX = std::max({v.p1.x, v.p2.x, v.p3.x});
        const Scalar maxY = std::max({v.p1.y, v.p2.y, v.p3.y});
        return BoundingBox{Point2D{minX, minY}, Point2D{maxX, maxY}};
    }

    // Construct normalized coordinates when only 3 sides are provided: P1=(0,0), P2=(a,0), compute P3 via law of cosines
    const Scalar x3 = (a_ * a_ + c_ * c_ - b_ * b_) / (2.0 * a_);
    const Scalar y3Sq = std::max(0.0, c_ * c_ - x3 * x3);
    const Scalar y3 = std::sqrt(y3Sq);

    const Scalar minX = std::min({0.0, a_, x3});
    const Scalar maxX = std::max({0.0, a_, x3});
    return BoundingBox{Point2D{minX, 0.0}, Point2D{maxX, y3}};
}

ShapeType Triangle::type() const noexcept {
    return ShapeType::Triangle;
}

std::unique_ptr<Shape> Triangle::clone() const {
    return std::make_unique<Triangle>(*this);
}

void Triangle::scale(Scalar factor) {
    validatePositive(factor, "Hệ số co giãn tam giác phải lớn hơn 0.");
    a_ *= factor;
    b_ *= factor;
    c_ *= factor;
    if (vertices_.has_value()) {
        const Point2D anchor = vertices_->p1;
        vertices_->p2 = anchor + Point2D{(vertices_->p2.x - anchor.x) * factor,
                                         (vertices_->p2.y - anchor.y) * factor};
        vertices_->p3 = anchor + Point2D{(vertices_->p3.x - anchor.x) * factor,
                                         (vertices_->p3.y - anchor.y) * factor};
    }
}

std::string Triangle::toString() const {
    std::ostringstream detail;
    detail << std::fixed << std::setprecision(safePrecision())
           << "(" << utils::triangleKindToString(kind())
           << (isRightAngled() ? ", vuông" : "")
           << ": a=" << a_ << ", b=" << b_ << ", c=" << c_ << ")";
    return formatSummary(detail.str());
}

Scalar Triangle::sideA() const noexcept {
    return a_;
}

Scalar Triangle::sideB() const noexcept {
    return b_;
}

Scalar Triangle::sideC() const noexcept {
    return c_;
}

Scalar Triangle::semiPerimeter() const noexcept {
    return 0.5 * (a_ + b_ + c_);
}

TriangleKind Triangle::kind() const noexcept {
    const bool ab = std::abs(a_ - b_) <= math::EPSILON;
    const bool bc = std::abs(b_ - c_) <= math::EPSILON;
    const bool ac = std::abs(a_ - c_) <= math::EPSILON;
    if (ab && bc && ac) {
        return TriangleKind::Equilateral;
    }
    if (ab || bc || ac) {
        return TriangleKind::Isosceles;
    }
    return TriangleKind::Scalene;
}

bool Triangle::isRightAngled() const noexcept {
    std::array<Scalar, 3> sides{a_, b_, c_};
    std::sort(sides.begin(), sides.end());
    const Scalar lhs = sides[0] * sides[0] + sides[1] * sides[1];
    const Scalar rhs = sides[2] * sides[2];
    return std::abs(lhs - rhs) <= math::EPSILON * std::max(1.0, rhs);
}

const std::optional<Triangle::Vertices>& Triangle::vertices() const noexcept {
    return vertices_;
}

void Triangle::computeHeights(Scalar& ha, Scalar& hb, Scalar& hc) const noexcept {
    const Scalar twoArea = 2.0 * area();
    ha = twoArea / a_;
    hb = twoArea / b_;
    hc = twoArea / c_;
}

} // namespace geo::shapes
