/**
 * @file utils.h
 * @ingroup grp_utils
 * @brief Utility functions for unit conversion, string formatting, callbacks, and internal inspection.
 * @details Demonstrates a namespace alias (`namespace gs = geo::shapes`), function pointer,
 * `std::function`, function overloading, default arguments, `@param[in,out]`, and `friend class`.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

/**
 * @defgroup grp_utils Utilities — Conversions, Formatting & Inspection
 * @brief Length/area unit conversion functions, string formatters, callback-based filters/visitors,
 * and the `GeometryInspector` friend class.
 */

#pragma once

#include "geo/shapes/shape.h"
#include "geo/shapes/triangle.h"

#include <functional>
#include <string>
#include <vector>

namespace geo {

/**
 * @namespace geo::utils
 * @brief Namespace containing helper utilities, formatting, unit conversions, and inspection tools.
 */
namespace utils {

// Shortened namespace alias for geo::shapes (non-Doxygen comment so it does not attach to AreaPredicate).
namespace gs = geo::shapes;

/**
 * @brief Function pointer type used as a predicate filter over a shape.
 * @ingroup grp_utils
 * @param shape Const reference to the shape being tested.
 * @return `true` if the shape satisfies the predicate, otherwise `false`.
 */
using AreaPredicate = bool (*)(const gs::Shape& shape);

/**
 * @brief Callable wrapper type (`std::function`) for visiting shapes via a lambda or functor.
 * @ingroup grp_utils
 */
using ShapeVisitor = std::function<void(const gs::Shape&)>;

/**
 * @brief Converts a length (or perimeter) value between measurement units.
 * @ingroup grp_utils
 * @param[in] value Original length value.
 * @param[in] from Source unit.
 * @param[in] to Target unit.
 * @return Converted length in the target unit `to`.
 */
Scalar convertLength(Scalar value, Unit from, Unit to) noexcept;

/**
 * @brief Converts an area value between squared measurement units.
 * @ingroup grp_utils
 * @param[in] value Original area value.
 * @param[in] from Source unit (e.g., `Unit::Centimeter` corresponds to cm²).
 * @param[in] to Target unit (e.g., `Unit::Meter` corresponds to m²).
 * @return Converted area in squared `to` units.
 */
Scalar convertArea(Scalar value, Unit from, Unit to) noexcept;

/**
 * @brief Formats a floating-point value as a string with the specified decimal precision.
 * @ingroup grp_utils
 * @param[in] value Numeric value to format.
 * @param[in] precision Number of fractional digits (defaults to @ref geo::g_defaultPrecision).
 * @return Rounded and formatted numeric string.
 */
std::string formatMetric(Scalar value, int precision = g_defaultPrecision);

/**
 * @brief Formats a floating-point value along with a length or area unit symbol.
 * @ingroup grp_utils
 *
 * @overload
 * @param[in] value Numeric value to format.
 * @param[in] unit Measurement unit to append.
 * @param[in] isArea Pass `true` for area units (`m^2`), `false` for length units (`m`).
 * @param[in] precision Number of fractional digits (defaults to @ref geo::g_defaultPrecision).
 * @return Formatted string combining the number and unit symbol.
 */
std::string formatMetric(Scalar value,
                         Unit unit,
                         bool isArea = false,
                         int precision = g_defaultPrecision);

/**
 * @brief Normalizes a floating-point variable in place into the interval `[minVal, maxVal]`.
 * @ingroup grp_utils
 * @param[in,out] value Reference to the variable to clamp (reads old value and overwrites with clamped value).
 * @param[in] minVal Lower bound.
 * @param[in] maxVal Upper bound.
 */
void normalizeScalar(Scalar& value, Scalar minVal, Scalar maxVal) noexcept;

/**
 * @brief Iterates over a list of shapes and invokes `visitor` on each non-null shape.
 * @ingroup grp_utils
 * @param[in] shapes List of pointers to shapes to visit.
 * @param[in] visitor Callback function of type @ref ShapeVisitor.
 */
void visitShapes(const std::vector<const gs::Shape*>& shapes, const ShapeVisitor& visitor);

/**
 * @brief Filters a list of shapes using an @ref AreaPredicate function pointer.
 * @ingroup grp_utils
 * @param[in] shapes List of pointers to source shapes.
 * @param[in] predicate Function pointer testing whether a shape should be kept.
 * @return List of shape pointers satisfying `predicate`.
 */
std::vector<const gs::Shape*> filterShapes(const std::vector<const gs::Shape*>& shapes,
                                           AreaPredicate predicate);

/**
 * @brief Converts a @ref geo::ShapeType value into a Vietnamese descriptive string.
 * @ingroup grp_utils
 * @param[in] type Shape type.
 * @return Shape type name string (e.g., `"Hình tròn"`).
 */
std::string shapeTypeToString(ShapeType type);

/**
 * @brief Converts a @ref geo::shapes::TriangleKind value into a Vietnamese descriptive string.
 * @ingroup grp_utils
 * @param[in] kind Triangle classification.
 * @return Triangle kind name string (e.g., `"Tam giác đều"`).
 */
std::string triangleKindToString(gs::TriangleKind kind);

/**
 * @brief Returns the short symbol for a measurement unit.
 * @ingroup grp_utils
 * @param[in] unit Measurement unit from @ref geo::Unit.
 * @param[in] isArea If `true`, returns the area symbol (`mm^2`, `cm^2`, `m^2`).
 * @return Unit symbol string.
 */
std::string unitToSymbol(Unit unit, bool isArea = false);

/**
 * @class GeometryInspector
 * @ingroup grp_utils
 * @brief Inspector class (`friend class` of @ref geo::shapes::Shape) for extracting internal metadata.
 * @details Demonstrates a `friend` relationship across two different namespaces in collaboration graphs.
 */
class GeometryInspector {
public:
    /**
     * @brief Reads the protected `metadata_` field of `Shape` directly to build a detailed report.
     * @param[in] shape Const reference to the shape to inspect.
     * @return Report string containing internal ID, name, style bitfields, perimeter, and area.
     */
    static std::string inspect(const gs::Shape& shape);
};

} // namespace utils
} // namespace geo
