/**
 * @file circle.h
 * @ingroup grp_shapes
 * @brief Definition of the circle class @ref geo::shapes::Circle.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#pragma once

#include "geo/shapes/shape.h"

namespace geo::shapes {

/**
 * @class Circle
 * @ingroup grp_shapes
 * @brief Represents a circle in the 2D plane with a center point and positive radius.
 * @details A circle is defined by its center \f$ O(x_0, y_0) \f$ and radius \f$ r > 0 \f$.
 *
 * Code snippet extracted directly from `src/main.cpp` via the `snippet` tag:
 * @snippet main.cpp circle_demo
 *
 * @see Rectangle, Triangle
 * @test Verify a circle of radius `5.0`: perimeter is approximately `31.4159`, area is approximately `78.5398`.
 */
class Circle final : public Shape {
public:
    /**
     * @brief Constructs a circle with a radius, center, and name.
     * @pre `radius > 0`
     * @post The object satisfies `area() > 0` and `perimeter() > 0`.
     * @param[in] radius Circle radius (must be greater than 0).
     * @param[in] center Center coordinates (defaults to the origin \f$ (0, 0) \f$).
     * @param[in] name Shape name (defaults to `"Circle"`).
     * @throws InvalidGeometryException If `radius` is non-finite or `<= 0`.
     */
    explicit Circle(Scalar radius, Point2D center = Point2D{}, std::string name = "Circle");

    /**
     * @brief Computes the area of the circle.
     * @details Formula: \f$ A = \pi r^2 \f$.
     * @return Circle area.
     */
    Scalar area() const noexcept override;

    /**
     * @brief Computes the circumference (perimeter) of the circle.
     * @details Formula: \f$ C = 2 \pi r \f$.
     * @return Circle circumference.
     */
    Scalar perimeter() const noexcept override;

    /**
     * @brief Computes the square bounding box circumscribing the circle.
     * @return Bounding box from \f$ (x_0 - r, y_0 - r) \f$ to \f$ (x_0 + r, y_0 + r) \f$.
     */
    BoundingBox boundingBox() const noexcept override;

    /**
     * @brief Returns @ref geo::ShapeType::Circle as the shape type.
     * @return `ShapeType::Circle`.
     */
    ShapeType type() const noexcept override;

    /**
     * @brief Creates an independent clone of the circle.
     * @return `std::unique_ptr<Shape>` owning the cloned `Circle`.
     */
    std::unique_ptr<Shape> clone() const override;

    /**
     * @brief Multiplies the current radius by `factor`.
     * @param[in] factor Positive scaling factor.
     * @throws InvalidGeometryException If `factor` is non-finite or `<= 0`.
     */
    void scale(Scalar factor) override;

    /**
     * @brief Formats a detailed string including radius, center, perimeter, and area.
     * @return Descriptive string for the circle.
     */
    std::string toString() const override;

    /**
     * @brief Gets the circle's radius.
     * @return Radius value \f$ r \f$.
     */
    Scalar radius() const noexcept;

    /**
     * @brief Computes the circle's diameter.
     * @return Diameter value \f$ d = 2r \f$.
     */
    Scalar diameter() const noexcept;

    /**
     * @brief Gets the center coordinates of the circle.
     * @return @ref geo::Point2D center point.
     */
    Point2D center() const noexcept;

    /**
     * @brief Updates the circle's radius.
     * @param[in] newRadius New radius value (must be greater than 0).
     * @throws InvalidGeometryException If `newRadius` is non-finite or `<= 0`.
     */
    void setRadius(Scalar newRadius);

private:
    Scalar radius_;  ///< Circle radius (\f$ r > 0 \f$).
    Point2D center_; ///< Circle center in the 2D plane.
};

} // namespace geo::shapes
