# Hướng dẫn cài đặt, sử dụng Doxygen 


## 1. Doxygen 

**Doxygen** là công cụ sinh tài liệu kỹ thuật tự động trực tiếp từ mã nguồn (C++, C, Java, Python...). 


## 2. Cài đặt Doxygen và Graphviz

Nên cài kèm **Graphviz** (cung cấp lệnh `dot`) để Doxygen vẽ tự động biểu đồ kế thừa lớp, biểu đồ cộng tác, biểu đồ `#include` và biểu đồ lời gọi hàm.

### Ubuntu / Debian

~~~bash
sudo apt update
sudo apt install doxygen graphviz
~~~

## 3. Cách sử dụng Doxygen

### Bước 1: Tạo tệp cấu hình `Doxyfile`

Với một dự án mới chưa có cấu hình, tạo tệp mẫu bằng lệnh:

~~~bash
doxygen -g          # Tạo tệp tên mặc định là Doxyfile
doxygen -g MyConfig # Hoặc đặt tên tùy ý
~~~

### Bước 2: Các tùy chọn quan trọng nhất trong `Doxyfile`

| Tham số trong `Doxyfile` | Tác dụng |
| :--- | :--- |
| `PROJECT_NAME`, `PROJECT_NUMBER` | Tên và phiên bản hiển thị trên tiêu đề tài liệu. |
| `OUTPUT_DIRECTORY = docs` | Thư mục chứa tài liệu đầu ra (`docs/html/`). |
| `INPUT = README.md include src` | Danh sách tệp và thư mục mã nguồn cần quét. |
| `RECURSIVE = YES` | Quét đệ quy vào toàn bộ thư mục con trong `INPUT`. |
| `USE_MDFILE_AS_MAINPAGE = README.md` | Biến nội dung tệp Markdown chỉ định thành trang chủ `index.html`. |
| `EXAMPLE_PATH = src` | Thư mục chứa tệp mẫu dùng cho thẻ <code>\@snippet</code> hoặc <code>\@example</code>. |
| `EXTRACT_ALL = YES` | Trích xuất cả những thành phần chưa viết comment. |
| `EXTRACT_PRIVATE = YES` | Hiển thị cả thuộc tính/hàm `private` trong lớp. |
| `EXTRACT_STATIC = YES` | Hiển thị cả biến/hàm `static` nội bộ tệp. |
| `EXTRACT_ANON_NSPACES = YES` | Trích xuất cả không gian tên ẩn danh (`namespace { ... }`). |
| `GENERATE_TREEVIEW = YES` | Bật cây thư mục điều hướng ở cạnh trái giao diện HTML. |
| `SEARCHENGINE = YES` | Bật ô tìm kiếm trực tiếp trên trình duyệt (không cần server). |
| `USE_MATHJAX = YES` | Hiển thị công thức toán LaTeX mà không cần cài TeX cục bộ. |
| `HAVE_DOT = YES`, `INTERACTIVE_SVG = YES` | Dùng Graphviz vẽ sơ đồ dạng SVG phóng to/thu nhỏ và nhấp chuột được. |
| `CLASS_GRAPH`, `COLLABORATION_GRAPH` | Tự vẽ sơ đồ kế thừa và sơ đồ quan hệ giữa các lớp. |
| `CALL_GRAPH`, `CALLER_GRAPH` | Tự vẽ sơ đồ hàm gọi đi đâu và được gọi từ đâu. |
| `INCLUDE_GRAPH`, `INCLUDED_BY_GRAPH` | Tự vẽ sơ đồ phụ thuộc `#include` giữa các tệp `.h`/`.cpp`. |
| `WARN_IF_UNDOCUMENTED`, `WARN_NO_PARAMDOC` | Bật cảnh báo khi quên viết comment hoặc thiếu mô tả tham số hàm. |

### Bước 3: Chạy sinh tài liệu và xem kết quả

Chạy ngay trong thư mục chứa `Doxyfile`:

~~~bash
doxygen Doxyfile
~~~

Sau khi chạy xong, mở tệp `docs/html/index.html` bằng trình duyệt. Nếu dự án dùng CMake có target `docs`, bạn cũng có thể chạy:

~~~bash
cmake -S . -B build
cmake --build build
cmake --build build --target docs
~~~

### Bước 4: Cách đọc trang HTML do Doxygen tạo ra

- **Topics / Modules**: Xem mã nguồn phân nhóm theo chức năng (nhờ <code>\@defgroup</code> và <code>\@ingroup</code>).
- **Namespaces**: Tra cứu các không gian tên, hằng số, `enum`, `typedef`/`using`, hàm tự do.
- **Classes**: Xem danh sách lớp/struct/union, cây kế thừa (`Class Hierarchy`), và chi tiết từng phương thức.
- **Files**: Duyệt từng tệp `.h`/`.cpp`, xem biểu đồ `#include`, macro và bấm **Go to the source code** để đọc mã nguồn có liên kết chéo.
- **Related Pages**: Các danh sách tổng hợp tự động từ thẻ <code>\@todo</code>, <code>\@bug</code>, <code>\@deprecated</code>, <code>\@test</code>.

## 4. Cách đọc và viết comment Doxygen trong C++

### Phân biệt comment thường và comment Doxygen

Doxygen **bỏ qua** comment thông thường (`// ...` hoặc `/* ... */`) và **chỉ đọc** các khối comment có ký hiệu đặc biệt:

| Cú pháp | Tên gọi | Khi nào dùng |
| :--- | :--- | :--- |
| `/** ... */` | Kiểu JavaDoc | Khối nhiều dòng cho tệp, lớp, hàm (phổ biến nhất). |
| `/*! ... */` | Kiểu Qt | Tương đương `/** ... */`. |
| `/// ...` | Ba dấu gạch chéo | Mô tả ngắn 1 dòng hoặc nhiều dòng liên tiếp. |
| `///< ...` hoặc `/**< ... */` | Comment hậu tố (sau thành viên) | Ghi chú ngay bên phải biến thành viên, giá trị `enum`, trường `struct`/`union`/bitfield. |

Ví dụ comment hậu tố:

~~~cpp
enum class Unit {
    Millimeter, ///< Doxygen gắn mô tả này cho Millimeter (không phải cho dòng tiếp theo)
    Centimeter, ///< Gắn cho Centimeter
    Meter       ///< Gắn cho Meter
};
~~~

### Ký hiệu thẻ lệnh: `@` hay `\`?

Mọi thẻ Doxygen đều có thể viết bằng `@` hoặc `\` với ý nghĩa hoàn toàn giống nhau (ví dụ `@brief` tương đương `\brief`, `@param` tương đương `\param`). Dự án này thống nhất dùng `@` (trừ công thức toán dùng `\f$ ... \f$`).

### Bảng hướng dẫn đọc các thẻ lệnh Doxygen

#### Nhóm 1: Mô tả tệp, lớp và phân nhóm

| Thẻ lệnh | Cách đọc / Ý nghĩa |
| :--- | :--- |
| <code>\@file</code> | Đánh dấu đầu tệp `.h`/`.cpp`. **Bắt buộc có** để Doxygen hiển thị hàm tự do, biến toàn cục, macro và `typedef` trong tệp đó. |
| <code>\@brief</code> | Câu tóm tắt 1 dòng, xuất hiện trong bảng danh sách tổng quan. |
| <code>\@details</code> | Phần giải thích chi tiết (công thức, thuật toán, ví dụ) hiển thị khi bấm vào xem sâu. |
| <code>\@author</code>, <code>\@date</code>, <code>\@version</code>, <code>\@since</code>, <code>\@copyright</code> | Siêu dữ liệu về tác giả, ngày tạo, phiên bản và bản quyền. |
| <code>\@defgroup</code>, <code>\@ingroup</code> | Tạo một Module chức năng và gán tệp/lớp/hàm vào Module đó. |
| <code>\@name</code> cùng <code>\@{ ... \@}</code> | Gom các hàm trong cùng một `class` thành từng tiểu mục (Constructors, Modifiers, Static Members...). |
| <code>\@def</code> | Tài liệu hóa một `#define` macro ở mức tiền xử lý. |
| <code>\@cond</code> ... <code>\@endcond</code> | Ẩn khối mã nội bộ khỏi tài liệu sinh ra (chỉ hiện khi bật tên điều kiện trong `ENABLED_SECTIONS`). |

#### Nhóm 2: Hàm, tham số, template và ngoại lệ

| Thẻ lệnh | Cách đọc / Ý nghĩa |
| :--- | :--- |
| <code>\@param[in]</code> | Tham số **đầu vào** (hàm chỉ đọc). |
| <code>\@param[out]</code> | Tham số **đầu ra** (hàm ghi kết quả ra qua tham chiếu/con trỏ). |
| <code>\@param[in,out]</code> | Tham số **vừa đọc vừa sửa** giá trị tại chỗ. |
| <code>\@tparam</code> | Mô tả tham số kiểu của `template` (ví dụ `T`, `ShapeT`, `Shapes...`). |
| <code>\@return</code> | Mô tả chung giá trị trả về của hàm. |
| <code>\@retval</code> | Mô tả từng giá trị trả về cụ thể (rất rõ ràng với hàm trả về `bool` hoặc mã lỗi). |
| <code>\@throws</code> | Liệt kê ngoại lệ (`exception`) mà hàm có thể ném ra và điều kiện phát sinh. |
| <code>\@overload</code> | Đánh dấu đây là phiên bản nạp chồng của hàm cùng tên ngay phía trên. |

#### Nhóm 3: Điều kiện hợp đồng, cảnh báo và theo dõi

| Thẻ lệnh | Cách đọc / Ý nghĩa |
| :--- | :--- |
| <code>\@pre</code> / <code>\@post</code> | Tiền điều kiện (phải đúng trước khi gọi) và hậu điều kiện (đảm bảo sau khi hàm chạy xong). |
| <code>\@invariant</code> | Bất biến luôn đúng trong suốt vòng đời đối tượng. |
| <code>\@note</code>, <code>\@warning</code>, <code>\@attention</code>, <code>\@remark</code> | Các hộp chú ý / cảnh báo nổi bật trong HTML. |
| <code>\@todo</code>, <code>\@bug</code>, <code>\@deprecated</code>, <code>\@test</code> | Tự động gom tất cả ghi chú rải rác trong mã nguồn thành 4 trang danh sách riêng biệt. |

#### Nhóm 4: Liên kết chéo, công thức toán, đoạn mã và biểu đồ

| Thẻ lệnh | Cách đọc / Ý nghĩa |
| :--- | :--- |
| <code>\@ref</code>, <code>\@see</code> | Tạo liên kết bấm trực tiếp tới tệp, lớp, hàm hoặc nhóm khác. |
| <code>\@copydoc</code> | Sao chép nguyên văn mô tả từ một hàm/lớp khác để tránh viết lặp. |
| `\f$ ... \f$` và `\f[ ... \f]` | Chèn công thức toán học LaTeX cùng dòng (inline) hoặc tách khối (block), hiển thị qua MathJax. |
| <code>\@code{.cpp}</code> ... <code>\@endcode</code> | Chèn khối mã nguồn có tô màu cú pháp ngay trong comment. |
| <code>\@snippet</code> | Trích dẫn tự động một đoạn mã thực tế được bọc giữa hai dấu `//! [ten_doan]` trong tệp `.cpp` (đảm bảo ví dụ luôn biên dịch được). |
| <code>\@example</code> | Đưa cả một tệp ví dụ hoàn chỉnh vào mục **Examples** của tài liệu. |
| <code>\@dot</code> ... <code>\@enddot</code> | Nhúng trực tiếp mã ngôn ngữ Graphviz DOT trong comment để vẽ biểu đồ tùy biến. |

### Mẫu comment hoàn chỉnh cho một hàm C++

~~~cpp
/**
 * @brief Tính diện tích hình tròn.
 * @details Sử dụng công thức \f$ A = \pi r^2 \f$ với hằng số @ref geo::math::PI.
 * @pre `radius > 0`
 * @param[in] radius Bán kính hình tròn.
 * @return Diện tích hình tròn (luôn dương).
 * @throws InvalidGeometryException Nếu `radius <= 0`.
 * @see perimeter()
 */
double circleArea(double radius);
~~~
