/**
 * @file triangle.h
 * @ingroup grp_shapes
 * @brief Definitions of the triangle class @ref geo::shapes::Triangle and classification @ref geo::shapes::TriangleKind.
 * @details Demonstrates constructor overloading, block MathJax Heron's formula, output parameters `@param[out]`,
 * `std::optional`, and `@bug`, `@warning`, and `@snippet` tags.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#pragma once

#include "geo/shapes/shape.h"

#include <optional>

namespace geo::shapes {

/**
 * @brief Classification of a triangle by the lengths of its three sides (`enum class`).
 * @ingroup grp_shapes
 */
enum class TriangleKind {
    Equilateral, ///< Equilateral triangle (all three sides equal).
    Isosceles,   ///< Isosceles triangle (two sides equal).
    Scalene      ///< Scalene triangle (all three sides distinct).
};

/**
 * @class Triangle
 * @ingroup grp_shapes
 * @brief Represents a triangle in the 2D plane defined by 3 side lengths or 3 vertices.
 * @details Supports computing perimeter, area (via Heron's formula), triangle classification,
 * right-angle checking, and all three altitudes.
 *
 * Heron's formula used to compute area:
 * \f[
 *   s = \frac{a + b + c}{2}, \qquad A = \sqrt{s(s - a)(s - b)(s - c)}
 * \f]
 *
 * Triangle construction example extracted from `src/main.cpp`:
 * @snippet main.cpp triangle_demo
 *
 * @warning When constructed solely from three side lengths without vertex coordinates,
 * `boundingBox()` places side `a` along the X-axis starting at the origin `(0, 0)`.
 * @bug For extremely thin needle triangles (side ratio around \f$ 10^8 : 1 \f$), classic Heron's
 * formula can suffer catastrophic cancellation due to subtracting nearly equal floating-point numbers.
 */
class Triangle final : public Shape {
public:
    /**
     * @struct Vertices
     * @brief Trio of vertex coordinates \f$ (P_1, P_2, P_3) \f$ defining a triangle in the plane.
     */
    struct Vertices {
        Point2D p1; ///< First vertex.
        Point2D p2; ///< Second vertex.
        Point2D p3; ///< Third vertex.
    };

    /**
     * @brief Constructs a triangle from three side lengths.
     * @pre `a > 0`, `b > 0`, `c > 0`, satisfying the triangle inequality:
     * \f$ a + b > c \f$, \f$ a + c > b \f$, \f$ b + c > a \f$.
     * @param[in] a Length of the first side.
     * @param[in] b Length of the second side.
     * @param[in] c Length of the third side.
     * @param[in] name Name of the triangle (defaults to `"Triangle"`).
     * @throws InvalidGeometryException If any side is non-finite, non-positive, or violates the triangle inequality.
     */
    Triangle(Scalar a, Scalar b, Scalar c, std::string name = "Triangle");

    /**
     * @brief Constructs a triangle from three 2D vertex coordinates.
     *
     * @overload
     * @param[in] vertices @ref Vertices struct containing three non-collinear vertex points.
     * @param[in] name Name of the triangle (defaults to `"Triangle"`).
     * @throws InvalidGeometryException If two vertices coincide or all three are collinear.
     */
    explicit Triangle(const Vertices& vertices, std::string name = "Triangle");

    /**
     * @brief Computes the area of the triangle using Heron's formula.
     * @return Triangle area.
     */
    Scalar area() const noexcept override;

    /**
     * @brief Computes the perimeter of the triangle.
     * @details Formula: \f$ P = a + b + c \f$.
     * @return Triangle perimeter.
     */
    Scalar perimeter() const noexcept override;

    /**
     * @brief Computes the axis-aligned bounding box of the triangle.
     * @return Bounding box from the 3 vertices (if available) or the X-axis-normalized triangle.
     */
    BoundingBox boundingBox() const noexcept override;

    /**
     * @brief Returns @ref geo::ShapeType::Triangle as the shape type.
     * @return `ShapeType::Triangle`.
     */
    ShapeType type() const noexcept override;

    /**
     * @brief Creates an independent clone of the triangle.
     * @return `std::unique_ptr<Shape>` owning the cloned `Triangle`.
     */
    std::unique_ptr<Shape> clone() const override;

    /**
     * @brief Uniformly scales the triangle by `factor`.
     * @param[in] factor Positive scaling factor.
     * @throws InvalidGeometryException If `factor` is non-finite or `<= 0`.
     */
    void scale(Scalar factor) override;

    /**
     * @brief Formats a detailed string including the 3 sides, triangle kind, perimeter, and area.
     * @return Descriptive string for the triangle.
     */
    std::string toString() const override;

    /**
     * @brief Gets the length of side `a`.
     * @return Length of the first side.
     */
    Scalar sideA() const noexcept;

    /**
     * @brief Gets the length of side `b`.
     * @return Length of the second side.
     */
    Scalar sideB() const noexcept;

    /**
     * @brief Gets the length of side `c`.
     * @return Length of the third side.
     */
    Scalar sideC() const noexcept;

    /**
     * @brief Computes the semi-perimeter \f$ s = \frac{a + b + c}{2} \f$.
     * @return Semi-perimeter value.
     */
    Scalar semiPerimeter() const noexcept;

    /**
     * @brief Classifies the triangle as equilateral, isosceles, or scalene.
     * @return Value from @ref TriangleKind.
     */
    TriangleKind kind() const noexcept;

    /**
     * @brief Checks whether the triangle is right-angled according to the Pythagorean theorem.
     * @retval true If the square of the longest side equals the sum of squares of the other two sides.
     * @retval false If the triangle is not right-angled.
     */
    bool isRightAngled() const noexcept;

    /**
     * @brief Returns the three vertex coordinates if constructed from vertices.
     * @return `std::optional<Vertices>` with 3 vertices, or `std::nullopt` if constructed from sides.
     */
    const std::optional<Vertices>& vertices() const noexcept;

    /**
     * @brief Computes all three altitudes corresponding to sides `a`, `b`, and `c`.
     * @details Formulas: \f$ h_a = \frac{2A}{a}, \; h_b = \frac{2A}{b}, \; h_c = \frac{2A}{c} \f$.
     * @param[out] ha Altitude to side `a`.
     * @param[out] hb Altitude to side `b`.
     * @param[out] hc Altitude to side `c`.
     */
    void computeHeights(Scalar& ha, Scalar& hb, Scalar& hc) const noexcept;

private:
    /**
     * @brief Validates that three side lengths satisfy positivity and the triangle inequality.
     * @param[in] a Length of the first side.
     * @param[in] b Length of the second side.
     * @param[in] c Length of the third side.
     * @throws InvalidGeometryException If any side is non-finite, non-positive, or violates the triangle inequality.
     */
    static void validateSides(Scalar a, Scalar b, Scalar c);

    Scalar a_;                         ///< Length of the first side.
    Scalar b_;                         ///< Length of the second side.
    Scalar c_;                         ///< Length of the third side.
    std::optional<Vertices> vertices_; ///< Coordinates of the 3 vertices (if constructed from coordinates).
};

} // namespace geo::shapes
