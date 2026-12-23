/**
 * @file main.cpp
 * @brief Main application (`geo_app`) demonstrating all features of the GeoCalc library.
 * @details Creates circles, rectangles, squares, and triangles; computes perimeters, areas,
 * and bounding boxes; converts units; inspects internal metadata via `GeometryInspector`;
 * uses the `ShapeCollection` class template, the `sumAreas` variadic template, function-pointer
 * filtering, and geometry exception handling. Also provides `//! [snippet]` blocks for Doxygen `@snippet`.
 * @author GeoCalc Team
 * @date 2026-12-23
 * @version 1.0.0
 * @copyright MIT License
 */

#include "geo/collection.h"
#include "geo/core.h"
#include "geo/shapes/circle.h"
#include "geo/shapes/rectangle.h"
#include "geo/shapes/triangle.h"
#include "geo/utils.h"

#include <iostream>
#include <memory>
#include <vector>

/**
 * @brief Free-function predicate (used as a @ref geo::utils::AreaPredicate function pointer) filtering shapes with area >= 22.
 * @param[in] shape Const reference to the shape to test.
 * @retval true If the shape's area is >= 22.0.
 * @retval false If the shape's area is less than 22.0.
 */
static bool isLargeShape(const geo::shapes::Shape& shape) {
    return shape.area() >= 22.0;
}

/**
 * @brief Prints perimeter, area, and bounding box details for a list of shapes.
 * @param[in] shapes List of shape pointers to display.
 */
static void printShapeList(const std::vector<const geo::shapes::Shape*>& shapes) {
    using namespace geo;
    using namespace geo::shapes;
    using namespace geo::utils;

    std::cout << "[1] Danh sách hình & kết quả tính toán:\n";
    visitShapes(shapes, [](const Shape& s) {
        const BoundingBox box = s.boundingBox();
        std::cout << "  - " << s << '\n'
                  << "      Hộp bao: min=" << box.minPoint
                  << ", max=" << box.maxPoint
                  << ", S_box=" << formatMetric(box.area(), Unit::Centimeter, true) << '\n';
    });
}

/**
 * @brief Prints shape-specific measurements (diameter, diagonal, and triangle altitudes).
 * @param[in] circle Sample circle.
 * @param[in] rect Sample rectangle.
 * @param[in] triSides Sample triangle.
 */
static void printSpecificMetrics(const geo::shapes::Circle& circle,
                                 const geo::shapes::Rectangle& rect,
                                 const geo::shapes::Triangle& triSides) {
    using namespace geo;
    using namespace geo::utils;

    Scalar ha = 0.0;
    Scalar hb = 0.0;
    Scalar hc = 0.0;
    triSides.computeHeights(ha, hb, hc);
    std::cout << "\n[2] Thông số đặc thù:\n"
              << "  - Đường kính hình tròn: " << formatMetric(circle.diameter()) << '\n'
              << "  - Đường chéo HCN 4x6:   " << formatMetric(rect.diagonal()) << '\n'
              << "  - 3 đường cao TG 3-4-5: ha=" << formatMetric(ha)
              << ", hb=" << formatMetric(hb)
              << ", hc=" << formatMetric(hc) << '\n';
}

/**
 * @brief Demonstrates unit conversion, union usage, preprocessor macros, and template traits.
 * @param[in] areaCm2 Sample rectangle area in square centimeters.
 */
static void printUnitsAndTraits(geo::Scalar areaCm2) {
    using namespace geo;
    using namespace geo::containers;
    using namespace geo::utils;

    const Scalar areaM2 = convertArea(areaCm2, Unit::Centimeter, Unit::Meter);
    RawMetricValue rawMetric{};
    rawMetric.asDouble = areaCm2;

    Scalar clamped = 150.0;
    normalizeScalar(clamped, 0.0, 100.0);

    std::cout << "\n[3] Quy đổi đơn vị, Macro, Union & Template Traits:\n"
              << "  - Diện tích HCN: " << formatMetric(areaCm2, Unit::Centimeter, true)
              << " = " << formatMetric(areaM2, Unit::Meter, true, 6) << '\n'
              << "  - Union RawMetricValue.asDouble = " << rawMetric.asDouble << '\n'
              << "  - Macro GEO_DEG_TO_RAD(180)     = " << formatMetric(GEO_DEG_TO_RAD(180.0)) << '\n'
              << "  - Macro GEO_CLAMP(15, 0, 10)    = " << GEO_CLAMP(15, 0, 10) << '\n'
              << "  - normalizeScalar(150->[0,100]) = " << clamped << '\n'
              << "  - PrecisionTraits<double>:      " << PrecisionTraits<double>::label()
              << " (eps=" << std::scientific << PrecisionTraits<double>::epsilon()
              << std::fixed << ")\n";
}

/**
 * @brief Demonstrates `friend class GeometryInspector` and function-pointer shape filtering.
 * @param[in] shapes Full list of shapes to filter.
 * @param[in] circle Sample circle to inspect.
 * @param[in] rect Sample rectangle to inspect.
 */
static void printInspectionAndFilter(const std::vector<const geo::shapes::Shape*>& shapes,
                                     const geo::shapes::Circle& circle,
                                     const geo::shapes::Rectangle& rect) {
    using namespace geo::utils;

    std::cout << "\n[4] Kiểm tra nội bộ qua friend class GeometryInspector:\n"
              << "  - " << GeometryInspector::inspect(circle) << '\n'
              << "  - " << GeometryInspector::inspect(rect) << '\n';

    const auto largeShapes = filterShapes(shapes, &isLargeShape);
    std::cout << "  - Số hình có diện tích >= 22: " << largeShapes.size() << '\n';
}

/**
 * @brief Prints aggregate statistics and live instance counts for a `ShapeCollection`.
 * @param[in] collection Populated shape collection.
 */
static void printCollectionSummary(const geo::containers::ShapeCollection<geo::shapes::Shape>& collection) {
    using namespace geo::shapes;
    using namespace geo::utils;

    const Shape* largest = collection.largestByArea();
    std::cout << "  - ShapeCollection size=" << collection.size()
              << ", tổng chu vi=" << formatMetric(collection.totalPerimeter())
              << ", tổng diện tích=" << formatMetric(collection.totalArea()) << '\n';
    if (largest != nullptr) {
        std::cout << "  - Hình lớn nhất: " << largest->name()
                  << " (A=" << formatMetric(largest->area()) << ")\n";
    }
    std::cout << "  - Số đối tượng Shape đang sống (gồm collection): "
              << Shape::activeInstanceCount() << '\n';
}

/**
 * @brief Demonstrates catching `InvalidGeometryException` on invalid triangle dimensions.
 */
static void printExceptionDemo() {
    using namespace geo;
    using namespace geo::shapes;

    std::cout << "\n[6] Kiểm thử xử lý ngoại lệ:\n";
    try {
        Triangle invalidTri(1.0, 2.0, 10.0, "Tam giác lỗi");
    } catch (const InvalidGeometryException& ex) {
        std::cout << "  - Bắt được InvalidGeometryException (mã=" << ex.errorCode()
                  << "): " << ex.what() << '\n';
    }
}

/**
 * @brief Main entry point of the `geo_app` application.
 * @return `0` on normal program completion.
 */
int main() {
    using namespace geo;
    using namespace geo::shapes;
    using namespace geo::containers;
    using namespace geo::utils;

    std::cout << "=== GeoCalc v" << GEO_VERSION_STRING
              << " — Minh họa C++17 & Doxygen ===\n\n";

    // 1. Construct basic geometric shapes
    //! [circle_demo]
    Circle circle(5.0, Point2D{2.0, 3.0}, "Hình tròn tâm (2,3)");
    circle.setStyle(ShapeStyle{true, false, true, 3U, "blue"});
    //! [circle_demo]

    Rectangle rect(4.0, 6.0, Point2D{0.0, 0.0}, "Hình chữ nhật 4x6");
    rect.setStyle(ShapeStyle{false, true, true, 4U, "green"});

    Square square(5.0, Point2D{1.0, 1.0}, "Hình vuông cạnh 5");

    //! [triangle_demo]
    Triangle triSides(3.0, 4.0, 5.0, "Tam giác 3-4-5");
    Triangle triVerts(
        Triangle::Vertices{Point2D{0.0, 0.0}, Point2D{6.0, 0.0}, Point2D{3.0, 4.0}},
        "Tam giác cân từ 3 đỉnh");
    //! [triangle_demo]

    // 2-5. Display shape metrics, conversions, inspection, and filtering
    const std::vector<const Shape*> rawList{&circle, &rect, &square, &triSides, &triVerts};
    printShapeList(rawList);
    printSpecificMetrics(circle, rect, triSides);
    printUnitsAndTraits(rect.area());
    printInspectionAndFilter(rawList, circle, rect);

    // 6. Variadic template & ShapeCollection
    const Scalar fastSum = sumAreas(circle, rect, square, triSides);
    std::cout << "\n[5] Variadic template sumAreas(circle, rect, square, triSides) = "
              << formatMetric(fastSum) << '\n';

    {
        //! [collection_demo]
        ShapeCollection<Shape> collection;
        collection.add(circle.clone());
        collection.add(rect.clone());
        collection.add(square.clone());
        collection.add(triSides.clone());
        collection.add(triVerts.clone());
        //! [collection_demo]

        printCollectionSummary(collection);
    }

    std::cout << "  - Số đối tượng Shape đang sống (sau khi hủy collection): "
              << Shape::activeInstanceCount() << '\n';

    // 7. Demonstrate catching InvalidGeometryException
    printExceptionDemo();
    return 0;
}
