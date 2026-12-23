/**
 * @file shape.cpp
 * @ingroup grp_shapes
 * @brief Implementation of the abstract base class @ref geo::shapes::Shape and its static members.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#include "geo/shapes/shape.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <ostream>
#include <sstream>
#include <utility>

namespace geo::shapes {

int Shape::s_instanceCount_ = 0;
ShapeId Shape::s_nextId_ = 1U;

void Shape::validatePositive(Scalar value, const char* message) {
    if (!std::isfinite(value) || value <= 0.0) {
        throw InvalidGeometryException(GEO_ERR_INVALID_DIMENSION, message);
    }
}

Shape::Shape(std::string name, ShapeStyle style)
    : metadata_{s_nextId_++, std::move(name), std::move(style)} {
    ++s_instanceCount_;
}

Shape::Shape(const Shape& other)
    : metadata_{s_nextId_++, other.metadata_.name, other.metadata_.style} {
    ++s_instanceCount_;
}

Shape::Shape(Shape&& other) noexcept
    : metadata_{other.metadata_.id,
                std::move(other.metadata_.name),
                std::move(other.metadata_.style)} {
    other.metadata_.id = 0U;
    ++s_instanceCount_;
}

Shape& Shape::operator=(const Shape& other) {
    if (this != &other) {
        metadata_.name = other.metadata_.name;
        metadata_.style = other.metadata_.style;
    }
    return *this;
}

Shape& Shape::operator=(Shape&& other) noexcept {
    if (this != &other) {
        metadata_.name = std::move(other.metadata_.name);
        metadata_.style = std::move(other.metadata_.style);
    }
    return *this;
}

Shape::~Shape() noexcept {
    --s_instanceCount_;
}

int Shape::safePrecision() noexcept {
    return std::clamp(g_defaultPrecision, 0, 12);
}

std::string Shape::formatSummary(std::string_view details) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(safePrecision());
    oss << "[#" << metadata_.id << "] " << metadata_.name;
    if (!details.empty()) {
        oss << ' ' << details;
    }
    oss << " | Chu vi = " << perimeter()
        << " | Diện tích = " << area();
    return oss.str();
}

std::string Shape::toString() const {
    return formatSummary();
}

ShapeId Shape::id() const noexcept {
    return metadata_.id;
}

const std::string& Shape::name() const noexcept {
    return metadata_.name;
}

void Shape::setName(std::string newName) {
    metadata_.name = std::move(newName);
}

const ShapeStyle& Shape::style() const noexcept {
    return metadata_.style;
}

void Shape::setStyle(const ShapeStyle& newStyle) {
    metadata_.style = newStyle;
}

int Shape::activeInstanceCount() noexcept {
    return s_instanceCount_;
}

ShapeId Shape::nextId() noexcept {
    return s_nextId_;
}

std::ostream& operator<<(std::ostream& os, const Shape& shape) {
    os << shape.toString();
    return os;
}

} // namespace geo::shapes
