/**
 * @file rectangle.h
 * @ingroup grp_shapes
 * @brief Definitions of the rectangle class @ref geo::shapes::Rectangle and square class @ref geo::shapes::Square.
 * @details Demonstrates multi-level inheritance (`IPrintable -> Shape -> Rectangle -> Square`),
 * method overloading (`@overload`), and a static factory method (`createSquare`).
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#pragma once

#include "geo/shapes/shape.h"

namespace geo::shapes {

/**
 * @class Rectangle
 * @ingroup grp_shapes
 * @brief Represents an axis-aligned rectangle in the 2D plane.
 * @details Defined by its bottom-left corner `origin`, width `width` (\f$ w > 0 \f$),
 * and height `height` (\f$ h > 0 \f$).
 */
class Rectangle : public Shape {
public:
    /**
     * @brief Constructs a rectangle with width, height, and origin point.
     * @pre `width > 0` and `height > 0`
     * @param[in] width Rectangle width.
     * @param[in] height Rectangle height.
     * @param[in] origin Bottom-left corner coordinates (defaults to \f$ (0, 0) \f$).
     * @param[in] name Shape name (defaults to `"Rectangle"`).
     * @throws InvalidGeometryException If `width` or `height` is non-finite or `<= 0`.
     */
    Rectangle(Scalar width,
              Scalar height,
              Point2D origin = Point2D{},
              std::string name = "Rectangle");

    /**
     * @brief Computes the area of the rectangle.
     * @details Formula: \f$ A = w \times h \f$.
     * @return Rectangle area.
     */
    Scalar area() const noexcept override;

    /**
     * @brief Computes the perimeter of the rectangle.
     * @details Formula: \f$ P = 2(w + h) \f$.
     * @return Rectangle perimeter.
     */
    Scalar perimeter() const noexcept override;

    /**
     * @brief Computes the axis-aligned bounding box of the rectangle.
     * @return Bounding box from `origin` to `(origin.x + w, origin.y + h)`.
     */
    BoundingBox boundingBox() const noexcept override;

    /**
     * @brief Returns @ref geo::ShapeType::Rectangle as the shape type.
     * @return `ShapeType::Rectangle`.
     */
    ShapeType type() const noexcept override;

    /**
     * @brief Creates an independent clone of the rectangle.
     * @return `std::unique_ptr<Shape>` owning the cloned `Rectangle`.
     */
    std::unique_ptr<Shape> clone() const override;

    /**
     * @brief Uniformly scales both width and height by `factor`.
     * @param[in] factor Positive scaling factor applied to both axes.
     * @throws InvalidGeometryException If `factor` is non-finite or `<= 0`.
     */
    void scale(Scalar factor) override;

    /**
     * @brief Independently scales along the X and Y axes.
     *
     * @overload
     * @param[in] factorX Positive scaling factor along the width (X-axis).
     * @param[in] factorY Positive scaling factor along the height (Y-axis).
     * @throws InvalidGeometryException If `factorX` or `factorY` is non-finite or `<= 0`.
     */
    virtual void scale(Scalar factorX, Scalar factorY);

    /**
     * @brief Formats a detailed string including width, height, perimeter, and area.
     * @return Descriptive string for the rectangle.
     */
    std::string toString() const override;

    /**
     * @brief Gets the width of the rectangle.
     * @return `width` value.
     */
    Scalar width() const noexcept;

    /**
     * @brief Gets the height of the rectangle.
     * @return `height` value.
     */
    Scalar height() const noexcept;

    /**
     * @brief Gets the bottom-left corner coordinates of the rectangle.
     * @return @ref geo::Point2D coordinates of the bottom-left corner.
     */
    Point2D origin() const noexcept;

    /**
     * @brief Computes the diagonal length of the rectangle.
     * @details Formula: \f$ d = \sqrt{w^2 + h^2} \f$.
     * @return Diagonal length.
     */
    Scalar diagonal() const noexcept;

    /**
     * @brief Checks whether this rectangle has equal sides (is a square).
     * @retval true If \f$ |w - h| \le \varepsilon \f$.
     * @retval false If width and height differ.
     */
    bool isSquare() const noexcept;

    /**
     * @brief Static factory method creating a rectangle with equal width and height.
     * @param[in] side Side length of the square (must be positive).
     * @param[in] origin Bottom-left corner coordinates.
     * @return `Rectangle` object with `width == height == side`.
     * @throws InvalidGeometryException If `side` is non-finite or `<= 0`.
     */
    static Rectangle createSquare(Scalar side, Point2D origin = Point2D{});

protected:
    Scalar width_;   ///< Rectangle width (\f$ w > 0 \f$).
    Scalar height_;  ///< Rectangle height (\f$ h > 0 \f$).
    Point2D origin_; ///< Bottom-left corner coordinates.
};

/**
 * @class Square
 * @ingroup grp_shapes
 * @brief Specialized square class derived from @ref Rectangle (3rd inheritance level).
 * @details Demonstrates the `final` specifier and preserving the equal-side invariant under scaling.
 */
class Square final : public Rectangle {
public:
    /**
     * @brief Constructs a square with a positive side length.
     * @param[in] side Length of each side.
     * @param[in] origin Bottom-left corner coordinates (defaults to \f$ (0, 0) \f$).
     * @param[in] name Shape name (defaults to `"Square"`).
     * @throws InvalidGeometryException If `side` is non-finite or `<= 0`.
     */
    explicit Square(Scalar side, Point2D origin = Point2D{}, std::string name = "Square");

    /**
     * @brief Gets the side length of the square.
     * @return Side length (`width()`).
     */
    Scalar side() const noexcept;

    /**
     * @brief Returns @ref geo::ShapeType::Square as the shape type.
     * @return `ShapeType::Square`.
     */
    ShapeType type() const noexcept override;

    /**
     * @brief Creates an independent clone of the square.
     * @return `std::unique_ptr<Shape>` owning the cloned `Square`.
     */
    std::unique_ptr<Shape> clone() const override;

    using Rectangle::scale;

    /**
     * @brief Overrides two-axis scaling to preserve the square invariant.
     * @param[in] factorX Scaling factor along the X-axis.
     * @param[in] factorY Scaling factor along the Y-axis (must equal `factorX`).
     * @throws InvalidGeometryException If `factorX != factorY` or either factor is non-finite or `<= 0`.
     */
    void scale(Scalar factorX, Scalar factorY) override;
};

} // namespace geo::shapes
