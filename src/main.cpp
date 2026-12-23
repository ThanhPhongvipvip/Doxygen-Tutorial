/**
 * @file main.cpp
 * @brief Entry point demonstrating perimeter and area calculation for Circle, Rectangle, and Triangle.
 */

#include "circle.h"
#include "rectangle.h"
#include "triangle.h"

#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

/**
 * @brief Runs the 2D shape perimeter and area demonstration.
 * @return `0` on normal exit.
 */
int main() {
    using namespace geo;

    //! [circle_demo]
    auto circle = std::make_unique<Circle>(5.0);
    //! [circle_demo]

    //! [rectangle_demo]
    auto rectangle = std::make_unique<Rectangle>(4.0, 6.0);
    //! [rectangle_demo]

    //! [triangle_demo]
    auto triangle = std::make_unique<Triangle>(3.0, 4.0, 5.0);
    //! [triangle_demo]

    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::move(circle));
    shapes.push_back(std::move(rectangle));
    shapes.push_back(std::move(triangle));

    double totalPerimeter = 0.0;
    double totalArea = 0.0;

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "=== GeoCalc — Perimeter & Area ===\n";
    for (const auto& shape : shapes) {
        const double p = shape->perimeter();
        const double a = shape->area();
        totalPerimeter += p;
        totalArea += a;
        std::cout << "- " << shape->name()
                  << " | Perimeter = " << p
                  << " | Area = " << a << '\n';
    }
    std::cout << "Total | Perimeter = " << totalPerimeter
              << " | Area = " << totalArea << '\n';

    try {
        Triangle invalid(1.0, 2.0, 10.0);
        (void)invalid;
    } catch (const std::invalid_argument& ex) {
        std::cout << "Validation check: " << ex.what() << '\n';
    }

    return 0;
}
