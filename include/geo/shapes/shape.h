/**
 * @file shape.h
 * @ingroup grp_shapes
 * @brief Definitions of the @ref geo::shapes::IPrintable interface and the abstract base class @ref geo::shapes::Shape.
 * @details Demonstrates a pure virtual interface, abstract base class, nested struct, member groups (`@name`),
 * `static` members, `friend class`, `friend operator<<`, copy/move semantics, `@invariant`, `@todo`,
 * and an embedded Graphviz DOT architecture diagram.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

/**
 * @defgroup grp_shapes Shapes — 2D Geometry Class Hierarchy
 * @brief Interface `IPrintable`, abstract class `Shape`, and concrete shape classes:
 * `Circle`, `Rectangle`, `Square`, `Triangle`.
 * @details Inheritance and collaboration hierarchy of the Shapes module (rendered via Graphviz DOT):
 * @dot
 * digraph ShapeHierarchy {
 *     rankdir=TB;
 *     node [shape=box, style="rounded,filled", fontname="Helvetica", fontsize=10];
 *     edge [fontname="Helvetica", fontsize=9];
 *
 *     IPrintable [label="geo::shapes::IPrintable\n(Interface)", fillcolor="#E8F4FD", color="#2B6CB0"];
 *     Shape      [label="geo::shapes::Shape\n(Abstract Base)", fillcolor="#DBEAFE", color="#1E40AF"];
 *     Circle     [label="Circle (final)", fillcolor="#DCFCE7", color="#166534"];
 *     Rectangle  [label="Rectangle", fillcolor="#DCFCE7", color="#166534"];
 *     Square     [label="Square (final)", fillcolor="#BBF7D0", color="#15803D"];
 *     Triangle   [label="Triangle (final)", fillcolor="#DCFCE7", color="#166534"];
 *
 *     IPrintable -> Shape [dir=back, arrowtail=empty];
 *     Shape -> Circle     [dir=back, arrowtail=empty];
 *     Shape -> Rectangle  [dir=back, arrowtail=empty];
 *     Rectangle -> Square [dir=back, arrowtail=empty];
 *     Shape -> Triangle   [dir=back, arrowtail=empty];
 * }
 * @enddot
 */

#pragma once

#include "geo/core.h"

#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

namespace geo::utils {
class GeometryInspector;
} // namespace geo::utils

namespace geo {

/**
 * @namespace geo::shapes
 * @brief Namespace containing the printable interface, abstract base class, and concrete 2D shapes.
 */
namespace shapes {

/**
 * @interface IPrintable
 * @ingroup grp_shapes
 * @brief Pure virtual interface for any object that can be formatted as a string.
 */
class IPrintable {
public:
    /**
     * @brief Virtual default destructor ensuring safe polymorphic destruction.
     */
    virtual ~IPrintable() = default;

    /**
     * @brief Converts object information into a human-readable string.
     * @return String describing the object's state and key properties.
     */
    virtual std::string toString() const = 0;
};

/**
 * @class Shape
 * @ingroup grp_shapes
 * @brief Abstract base class representing a 2D geometric shape with perimeter and area.
 * @details Manages a unique identifier, display name, rendering style (`ShapeStyle`), and
 * live instance counter. All concrete shapes (`Circle`, `Rectangle`, `Square`, `Triangle`)
 * inherit from this class.
 *
 * @invariant Every `Shape` instance always has positive geometric dimensions, and
 * `activeInstanceCount()` accurately reflects the number of live instances.
 * @note Grants @ref geo::utils::GeometryInspector direct access to `metadata_` via `friend class`.
 * @todo Add a `rotate(Scalar radians)` method in a future release.
 */
class Shape : public IPrintable {
public:
    /**
     * @struct Metadata
     * @brief Nested struct storing identification and rendering metadata for a shape.
     */
    struct Metadata {
        ShapeId id = 0;     ///< Automatically assigned unique identifier for the shape.
        std::string name;   ///< Descriptive name of the shape.
        ShapeStyle style{}; ///< Graphical rendering attributes (color, stroke).
    };

    /// @name Constructors & Destructor
    /// @{

    /**
     * @brief Virtual destructor that updates the live instance counter on destruction.
     */
    ~Shape() noexcept override;

    /**
     * @brief Copy constructor assigning a new ID and incrementing the live instance counter.
     * @param[in] other Source object to copy from.
     */
    Shape(const Shape& other);

    /**
     * @brief Move constructor preserving consistency of the live instance counter.
     * @param[in,out] other Source object whose resources are moved.
     */
    Shape(Shape&& other) noexcept;

    /**
     * @brief Copy assignment operator (keeps current ID, copies name and style).
     * @param[in] other Source object.
     * @return Reference to `*this`.
     */
    Shape& operator=(const Shape& other);

    /**
     * @brief Move assignment operator (keeps current ID, moves name and style).
     * @param[in,out] other Source object.
     * @return Reference to `*this`.
     */
    Shape& operator=(Shape&& other) noexcept;

    /// @}

    /// @name Pure Virtual Geometry API
    /// @{

    /**
     * @brief Computes the area of the 2D shape.
     * @return Area (always positive).
     */
    virtual Scalar area() const noexcept = 0;

    /**
     * @brief Computes the perimeter of the 2D shape.
     * @return Perimeter (always positive).
     */
    virtual Scalar perimeter() const noexcept = 0;

    /**
     * @brief Computes the minimal axis-aligned bounding box (AABB) enclosing the shape.
     * @return Corresponding @ref geo::BoundingBox structure.
     */
    virtual BoundingBox boundingBox() const noexcept = 0;

    /**
     * @brief Returns the concrete shape type.
     * @return Value from @ref geo::ShapeType.
     */
    virtual ShapeType type() const noexcept = 0;

    /**
     * @brief Polymorphically creates an independent heap-allocated copy.
     * @return Smart pointer `std::unique_ptr<Shape>` owning the cloned object.
     */
    virtual std::unique_ptr<Shape> clone() const = 0;

    /**
     * @brief Uniformly scales the shape by `factor`.
     * @param[in] factor Positive scaling factor (\f$ k > 0 \f$).
     * @throws InvalidGeometryException If `factor` is non-finite or `<= 0`.
     */
    virtual void scale(Scalar factor) = 0;

    /// @}

    /// @name Modifiers & Accessors
    /// @{

    /**
     * @brief Default implementation formatting ID, name, perimeter, and area.
     * @return Formatted information string for the shape.
     */
    std::string toString() const override;

    /**
     * @brief Gets the unique identifier of the shape.
     * @return @ref geo::ShapeId value.
     */
    ShapeId id() const noexcept;

    /**
     * @brief Gets the current name of the shape.
     * @return Const reference to the name string.
     */
    const std::string& name() const noexcept;

    /**
     * @brief Sets a new display name for the shape.
     * @param[in] newName New name to assign.
     */
    void setName(std::string newName);

    /**
     * @brief Gets the current rendering style configuration.
     * @return Const reference to @ref geo::ShapeStyle.
     */
    const ShapeStyle& style() const noexcept;

    /**
     * @brief Updates the shape's rendering style.
     * @param[in] newStyle New style to apply.
     */
    void setStyle(const ShapeStyle& newStyle);

    /// @}

    /// @name Static Members
    /// @{

    /**
     * @brief Returns the number of live `Shape` instances (including subclasses) in memory.
     * @return Active instance count.
     */
    static int activeInstanceCount() noexcept;

    /**
     * @brief Peeks at the next ID value to be assigned.
     * @return Next @ref geo::ShapeId value.
     */
    static ShapeId nextId() noexcept;

    /// @}

    /// @name Operators & Friends
    /// @{

    /**
     * @brief Friend class granted direct access to the protected `metadata_` member.
     */
    friend class geo::utils::GeometryInspector;

    /**
     * @brief Overloads stream insertion `<<` using `shape.toString()`.
     * @param[in,out] os Output stream.
     * @param[in] shape Shape to output.
     * @return Reference to `os`.
     */
    friend std::ostream& operator<<(std::ostream& os, const Shape& shape);

    /// @}

protected:
    /**
     * @brief Validates that a geometric value is finite and strictly positive.
     * @param[in] value Dimension or scaling factor to validate.
     * @param[in] message Descriptive error message if validation fails.
     * @throws InvalidGeometryException With @ref GEO_ERR_INVALID_DIMENSION if `value` is non-finite or `<= 0`.
     */
    static void validatePositive(Scalar value, const char* message);

    /**
     * @brief Returns @ref geo::g_defaultPrecision clamped to the safe range `[0, 12]`.
     * @return Safe number of fractional digits for stream formatting.
     */
    static int safePrecision() noexcept;

    /**
     * @brief Formats a standardized shape summary string with optional shape-specific details.
     * @param[in] details Optional detail segment inserted after the shape name.
     * @return Formatted string `[#id] name [details] | Chu vi = ... | Diện tích = ...`.
     */
    std::string formatSummary(std::string_view details = {}) const;

    /**
     * @brief Protected constructor callable only by derived classes.
     * @param[in] name Initial name of the shape.
     * @param[in] style Initial rendering style.
     */
    explicit Shape(std::string name, ShapeStyle style = ShapeStyle{});

    Metadata metadata_; ///< Shape metadata (ID, name, style).

private:
    static int s_instanceCount_; ///< Global counter of live `Shape` instances.
    static ShapeId s_nextId_;    ///< Monotonically increasing ID generator starting at 1.
};

} // namespace shapes
} // namespace geo
