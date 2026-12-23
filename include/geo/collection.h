/**
 * @file collection.h
 * @ingroup grp_containers
 * @brief Declarations of template classes and functions for managing shape collections.
 * @details Demonstrates a class template (`ShapeCollection`), template specialization (`PrecisionTraits`),
 * a function template (`clampValue`), and a C++17 variadic template fold expression (`sumAreas`).
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

/**
 * @defgroup grp_containers Containers — Shape Collection Templates
 * @brief Template class `ShapeCollection`, specialized traits `PrecisionTraits`,
 * and utility templates (`clampValue`, `sumAreas`).
 */

#pragma once

#include "geo/shapes/shape.h"

#include <cstddef>
#include <functional>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace geo {

/**
 * @namespace geo::containers
 * @brief Namespace containing generic data structures and algorithms (templates).
 */
namespace containers {

/**
 * @struct PrecisionTraits
 * @ingroup grp_containers
 * @brief Traits template providing default tolerance thresholds for floating-point types.
 * @tparam T Numeric type whose precision traits are queried.
 */
template <typename T>
struct PrecisionTraits {
    /**
     * @brief Gets the default tolerance threshold for the generic type `T`.
     * @return Tolerance value of type `T`.
     */
    static constexpr T epsilon() noexcept {
        return static_cast<T>(1e-6);
    }

    /**
     * @brief Descriptive label for the data type.
     * @return Type label string.
     */
    static constexpr const char* label() noexcept {
        return "generic";
    }
};

/**
 * @brief Full specialization of @ref PrecisionTraits for `float`.
 * @ingroup grp_containers
 */
template <>
struct PrecisionTraits<float> {
    /**
     * @brief Tolerance threshold suited for 32-bit `float`.
     * @return Value `1e-5f`.
     */
    static constexpr float epsilon() noexcept {
        return 1e-5f;
    }

    /**
     * @brief Type label for `float`.
     * @return String `"float (32-bit)"`.
     */
    static constexpr const char* label() noexcept {
        return "float (32-bit)";
    }
};

/**
 * @brief Full specialization of @ref PrecisionTraits for `double`.
 * @ingroup grp_containers
 */
template <>
struct PrecisionTraits<double> {
    /**
     * @brief Tolerance threshold suited for 64-bit `double`.
     * @return Value `1e-9`.
     */
    static constexpr double epsilon() noexcept {
        return 1e-9;
    }

    /**
     * @brief Type label for `double`.
     * @return String `"double (64-bit)"`.
     */
    static constexpr const char* label() noexcept {
        return "double (64-bit)";
    }
};

/**
 * @brief Type-safe function template clamping a value to the range `[minVal, maxVal]`.
 * @ingroup grp_containers
 * @tparam T Type supporting the `<` comparison operator.
 * @param[in] value Input value to clamp.
 * @param[in] minVal Lower bound.
 * @param[in] maxVal Upper bound.
 * @return Value clamped within `[minVal, maxVal]`.
 * @see GEO_CLAMP
 */
template <typename T>
constexpr T clampValue(T value, T minVal, T maxVal) noexcept {
    return (value < minVal) ? minVal : ((maxVal < value) ? maxVal : value);
}

/**
 * @brief Variadic function template summing the areas of an arbitrary number of shapes.
 * @ingroup grp_containers
 * @details Uses a C++17 fold expression: `(0.0 + ... + shapes.area())`.
 * @tparam Shapes Parameter pack of shape types providing an `.area()` method.
 * @param[in] shapes Pack of shape objects whose areas are summed.
 * @return Total area of all passed shapes.
 */
template <typename... Shapes>
Scalar sumAreas(const Shapes&... shapes) noexcept {
    return (Scalar{0.0} + ... + shapes.area());
}

/**
 * @class ShapeCollection
 * @ingroup grp_containers
 * @brief Template collection managing exclusive ownership (`std::unique_ptr`) of shapes.
 * @tparam ShapeT Stored shape element type (defaults to @ref geo::shapes::Shape).
 * @details Example usage of `ShapeCollection` extracted directly from `src/main.cpp`:
 * @snippet main.cpp collection_demo
 */
template <typename ShapeT = shapes::Shape>
class ShapeCollection {
public:
    /**
     * @brief Adds a shape to the collection and transfers ownership.
     * @param[in] item Smart pointer `std::unique_ptr<ShapeT>` pointing to a valid shape.
     * @throws std::invalid_argument If `item` is `nullptr`.
     */
    void add(std::unique_ptr<ShapeT> item) {
        if (!item) {
            throw std::invalid_argument("Không thể thêm con trỏ nullptr vào ShapeCollection.");
        }
        items_.push_back(std::move(item));
    }

    /**
     * @brief Gets the number of shapes currently in the collection.
     * @return Current element count.
     */
    std::size_t size() const noexcept {
        return items_.size();
    }

    /**
     * @brief Checks whether the collection is empty.
     * @retval true If the collection contains no shapes.
     * @retval false If at least one shape is stored.
     */
    bool empty() const noexcept {
        return items_.empty();
    }

    /**
     * @brief Removes all shapes from the collection and frees their memory.
     */
    void clear() noexcept {
        items_.clear();
    }

    /**
     * @brief Returns a const reference to the shape at `index`.
     * @param[in] index Zero-based element index.
     * @return Const reference to the `ShapeT` object.
     * @throws std::out_of_range If `index >= size()`.
     */
    const ShapeT& at(std::size_t index) const {
        if (index >= items_.size()) {
            throw std::out_of_range("Chỉ số ShapeCollection vượt quá giới hạn.");
        }
        return *items_[index];
    }

    /**
     * @brief Computes the total area of all shapes in the collection.
     * @return Sum of areas (`0.0` if empty).
     */
    Scalar totalArea() const noexcept {
        Scalar sum = 0.0;
        for (const auto& item : items_) {
            sum += item->area();
        }
        return sum;
    }

    /**
     * @brief Computes the total perimeter of all shapes in the collection.
     * @return Sum of perimeters (`0.0` if empty).
     */
    Scalar totalPerimeter() const noexcept {
        Scalar sum = 0.0;
        for (const auto& item : items_) {
            sum += item->perimeter();
        }
        return sum;
    }

    /**
     * @brief Finds the shape with the largest area in the collection.
     * @return Const pointer to the largest shape by area, or `nullptr` if empty.
     */
    const ShapeT* largestByArea() const noexcept {
        if (items_.empty()) {
            return nullptr;
        }
        const ShapeT* best = items_.front().get();
        Scalar bestArea = best->area();
        for (std::size_t i = 1; i < items_.size(); ++i) {
            const Scalar candidateArea = items_[i]->area();
            if (candidateArea > bestArea) {
                bestArea = candidateArea;
                best = items_[i].get();
            }
        }
        return best;
    }

    /**
     * @brief Counts how many shapes satisfy the given `predicate`.
     * @param[in] predicate Function or lambda taking `const ShapeT&` and returning `bool`.
     * @return Number of matching shapes.
     */
    std::size_t countMatching(const std::function<bool(const ShapeT&)>& predicate) const {
        if (!predicate) {
            return 0;
        }
        std::size_t count = 0;
        for (const auto& item : items_) {
            if (predicate(*item)) {
                ++count;
            }
        }
        return count;
    }

    /**
     * @brief Returns a const iterator to the beginning for range-based `for` loops.
     * @return Iterator pointing to the first element.
     */
    typename std::vector<std::unique_ptr<ShapeT>>::const_iterator begin() const noexcept {
        return items_.cbegin();
    }

    /**
     * @brief Returns a const iterator to the end for range-based `for` loops.
     * @return Iterator pointing past the last element.
     */
    typename std::vector<std::unique_ptr<ShapeT>>::const_iterator end() const noexcept {
        return items_.cend();
    }

private:
    std::vector<std::unique_ptr<ShapeT>> items_; ///< List of owning pointers to shapes.
};

} // namespace containers
} // namespace geo
