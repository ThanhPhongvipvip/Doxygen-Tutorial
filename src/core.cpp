/**
 * @file core.cpp
 * @ingroup grp_core
 * @brief Implementations of basic data types, the `extern` global variable, and anonymous-namespace helpers.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#include "geo/core.h"

#include <cmath>
#include <ostream>
#include <utility>

namespace geo {

int g_defaultPrecision = 4;

/**
 * @brief Anonymous namespace containing internal helper functions for `core.cpp`.
 * @details Extracted into documentation when `EXTRACT_ANON_NSPACES = YES` is enabled in `Doxyfile`.
 */
namespace {

/**
 * @brief Clamps stroke width to fit within the 4-bit bitfield (`0..15`).
 * @param[in] widthPx Requested stroke width in pixels.
 * @return Valid stroke width clamped to the range `[0, 15]`.
 */
unsigned int clampStrokeWidth(unsigned int widthPx) noexcept {
    return (widthPx > 15U) ? 15U : widthPx;
}

} // namespace

Scalar Point2D::distanceTo(const Point2D& other) const noexcept {
    const Scalar dx = other.x - x;
    const Scalar dy = other.y - y;
    return std::hypot(dx, dy);
}

bool Point2D::operator==(const Point2D& other) const noexcept {
    return std::abs(x - other.x) <= math::EPSILON &&
           std::abs(y - other.y) <= math::EPSILON;
}

Point2D Point2D::operator+(const Point2D& other) const noexcept {
    return Point2D{x + other.x, y + other.y};
}

Point2D Point2D::operator-(const Point2D& other) const noexcept {
    return Point2D{x - other.x, y - other.y};
}

std::ostream& operator<<(std::ostream& os, const Point2D& pt) {
    os << "(" << pt.x << ", " << pt.y << ")";
    return os;
}

Scalar BoundingBox::width() const noexcept {
    const Scalar diff = maxPoint.x - minPoint.x;
    return (diff > 0.0) ? diff : 0.0;
}

Scalar BoundingBox::height() const noexcept {
    const Scalar diff = maxPoint.y - minPoint.y;
    return (diff > 0.0) ? diff : 0.0;
}

Scalar BoundingBox::area() const noexcept {
    return width() * height();
}

ShapeStyle::ShapeStyle()
    : filled(1U),
      dashed(0U),
      visible(1U),
      strokeWidth(2U),
      color("black") {}

ShapeStyle::ShapeStyle(bool isFilled,
                       bool isDashed,
                       bool isVisible,
                       unsigned int widthPx,
                       std::string strokeColor)
    : filled(isFilled ? 1U : 0U),
      dashed(isDashed ? 1U : 0U),
      visible(isVisible ? 1U : 0U),
      strokeWidth(clampStrokeWidth(widthPx) & 0x0FU),
      color(std::move(strokeColor)) {}

} // namespace geo
