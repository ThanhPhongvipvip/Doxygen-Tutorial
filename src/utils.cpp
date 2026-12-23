/**
 * @file utils.cpp
 * @ingroup grp_utils
 * @brief Implementations of unit conversion utilities, string formatters, and @ref geo::utils::GeometryInspector.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#include "geo/utils.h"
#include "geo/collection.h"

#include <iomanip>
#include <sstream>

namespace geo::utils {

/**
 * @brief Anonymous namespace containing internal unit-to-meter conversion factors.
 */
namespace {

/**
 * @brief Returns the multiplicative factor to convert from `unit` to meters (`m`).
 * @param[in] unit Input measurement unit.
 * @return Conversion factor to meters.
 */
Scalar factorToMeters(Unit unit) noexcept {
    switch (unit) {
        case Unit::Millimeter:
            return 0.001;
        case Unit::Centimeter:
            return 0.01;
        case Unit::Meter:
        default:
            return 1.0;
    }
}

} // namespace

Scalar convertLength(Scalar value, Unit from, Unit to) noexcept {
    if (from == to) {
        return value;
    }
    const Scalar inMeters = value * factorToMeters(from);
    return inMeters / factorToMeters(to);
}

Scalar convertArea(Scalar value, Unit from, Unit to) noexcept {
    if (from == to) {
        return value;
    }
    const Scalar ratio = factorToMeters(from) / factorToMeters(to);
    return value * ratio * ratio;
}

std::string formatMetric(Scalar value, int precision) {
    const int safePrecision = containers::clampValue(precision, 0, 12);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(safePrecision) << value;
    return oss.str();
}

std::string formatMetric(Scalar value, Unit unit, bool isArea, int precision) {
    return formatMetric(value, precision) + " " + unitToSymbol(unit, isArea);
}

void normalizeScalar(Scalar& value, Scalar minVal, Scalar maxVal) noexcept {
    value = containers::clampValue(value, minVal, maxVal);
}

void visitShapes(const std::vector<const gs::Shape*>& shapes, const ShapeVisitor& visitor) {
    if (!visitor) {
        return;
    }
    for (const gs::Shape* shape : shapes) {
        if (shape != nullptr) {
            visitor(*shape);
        }
    }
}

std::vector<const gs::Shape*> filterShapes(const std::vector<const gs::Shape*>& shapes,
                                           AreaPredicate predicate) {
    std::vector<const gs::Shape*> result;
    if (predicate == nullptr) {
        return result;
    }
    for (const gs::Shape* shape : shapes) {
        if (shape != nullptr && predicate(*shape)) {
            result.push_back(shape);
        }
    }
    return result;
}

std::string shapeTypeToString(ShapeType type) {
    switch (type) {
        case ShapeType::Circle:
            return "Hình tròn";
        case ShapeType::Rectangle:
            return "Hình chữ nhật";
        case ShapeType::Square:
            return "Hình vuông";
        case ShapeType::Triangle:
            return "Hình tam giác";
        default:
            return "Không xác định";
    }
}

std::string triangleKindToString(gs::TriangleKind kind) {
    switch (kind) {
        case gs::TriangleKind::Equilateral:
            return "Tam giác đều";
        case gs::TriangleKind::Isosceles:
            return "Tam giác cân";
        case gs::TriangleKind::Scalene:
            return "Tam giác thường";
        default:
            return "Tam giác";
    }
}

std::string unitToSymbol(Unit unit, bool isArea) {
    switch (unit) {
        case Unit::Millimeter:
            return isArea ? "mm^2" : "mm";
        case Unit::Centimeter:
            return isArea ? "cm^2" : "cm";
        case Unit::Meter:
        default:
            return isArea ? "m^2" : "m";
    }
}

std::string GeometryInspector::inspect(const gs::Shape& shape) {
    // Direct access to `shape.metadata_` granted by `friend class GeometryInspector;`
    const gs::Shape::Metadata& meta = shape.metadata_;
    const int precision = containers::clampValue(g_defaultPrecision, 0, 12);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision);
    oss << "Inspector{"
        << "id=" << meta.id
        << ", tên=\"" << meta.name << "\""
        << ", loại=" << shapeTypeToString(shape.type())
        << ", màu=\"" << meta.style.color << "\""
        << ", nét=" << meta.style.strokeWidth << "px"
        << ", tô=" << (meta.style.filled ? "có" : "không")
        << ", đứt=" << (meta.style.dashed ? "có" : "không")
        << ", hiện=" << (meta.style.visible ? "có" : "không")
        << ", P=" << shape.perimeter()
        << ", A=" << shape.area()
        << "}";
    return oss.str();
}

} // namespace geo::utils
