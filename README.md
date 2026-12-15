# Đề 5 — Giải thuật đệ quy và phân tích QuickSort

## 👉 [BẤM VÀO ĐÂY ĐỂ MỞ WEB CHẠY TỪNG BƯỚC](https://miidon231.github.io/De5-QuickSort/)

Học phần **Phân tích và Thiết kế Thuật toán** — Trường Đại học Mở TP. Hồ Chí Minh.
Nhóm 17 — Lớp TH118-CS2501 — Giảng viên hướng dẫn: ThS. Dương Thái Bảo.
Thành viên: Bành Quốc Hiếu, Nguyễn Trịnh Long, Hoàng Ngọc Quân.

| | |
|---|---|
| 🌐 **Web chạy từng bước** | [https://miidon231.github.io/De5-QuickSort/](https://miidon231.github.io/De5-QuickSort/) |
| 📄 **Báo cáo** | [docs/BaoCao-De5.pdf](docs/BaoCao-De5.pdf) (bản Word: [docs/BaoCao-De5.docx](docs/BaoCao-De5.docx)) |
| 🎞️ **Slide thuyết trình** | [docs/Slide-De5-Nhom17.pdf](docs/Slide-De5-Nhom17.pdf) |
| 💾 **Tải mã nguồn** | Nút **Code → Download ZIP** ở trên, giải nén rồi nhấp đúp `build.bat` |

[![Bấm vào ảnh để mở web](charts/ui/ui1.png)](https://miidon231.github.io/De5-QuickSort/)

## Có gì trong dự án
- 7 thuật toán sắp xếp viết bằng **C++ thuần** (`using namespace std;`, `vector`, hàm `hoanVi` dùng biến tạm): QuickSort (chốt cố định, ngẫu nhiên, median-of-three; phân hoạch Lomuto, Hoare, 3 nhánh), MergeSort, HeapSort.
- LeetCode 912, 215, 75, 50, viết đúng khung `class Solution` của LeetCode.
- Đệ quy có nhớ và quy hoạch động: Fibonacci (3 cách), lũy thừa (2 cách).
- **288 trường hợp kiểm thử có sẵn**, chạy một lệnh, không nhập từ bàn phím.
- **Không dùng hàm có sẵn**: đổi chỗ, sinh số ngẫu nhiên (xorshift), đáp án kiểm thử đều tự viết.
- **Giao diện web**: mã C++ bên trái, từng bước chạy bên phải (mảng, con trỏ, ngăn xếp, bộ đếm, lời giải thích), có chế độ luyện dò tay.
- Đo thực nghiệm trên 32 bộ dữ liệu (4 loại × 8 kích thước) và 7 đồ thị.

## Chạy (Windows)
Cần g++ (ví dụ [WinLibs](https://winlibs.com)).

| Lệnh | Tác dụng |
|---|---|
| `De5-QuickSort.sln` | Mở bằng Visual Studio 2022, bấm Ctrl+F5 để chạy `src/main.cpp` |
| `build.bat` | Biên dịch `src/main.cpp`, đọc `input/*.txt`, chạy mọi trường hợp → ghi `output/*.txt` (và cập nhật dữ liệu web) |
| `build.bat hoare da_sap` | In từng bước một trường hợp (có số phép so sánh, ghi mảng, lời gọi) |
| `build\ghi_buoc.exe --list` | Liệt kê mã thuật toán và trường hợp |
| `bench.bat` | Đo lại và vẽ đồ thị (cần Python + matplotlib) |

Linux/macOS: `make` và `make bench`.

**Visual Studio 2022:** nhấp đúp **`De5-QuickSort.sln`**. Trong *Solution Explorer* (cột bên phải) mở thư mục **Source Files** để xem `main.cpp`, thư mục **Header Files** để xem `sap_xep.hpp`, `leetcode.hpp`, `de_quy_co_nho.hpp`. Bấm **Ctrl+F5** (hoặc nút ▶ *Local Windows Debugger*) để chạy; không dùng nút *Attach*. Chương trình tự tìm thư mục `input/` nên chạy từ đâu cũng được; kết quả ghi vào `output/`.
(Cách khác: *File → Open → Folder…* chọn thư mục dự án, dùng `CMakeLists.txt`, chọn mục khởi chạy **main.exe**.)
Mở giao diện: vào link GitHub Pages ở đầu trang, hoặc nhấp đúp `web/index.html` (chạy được khi không có mạng).

## Cấu trúc
| Thư mục | Nội dung |
|---|---|
| `input/` | **Các trường hợp có sẵn** (mỗi dòng một trường hợp) — chương trình đọc từ đây |
| `src/` | **Code C++ thuần**: `main.cpp` (chương trình chính), `sap_xep.hpp` (7 thuật toán), `leetcode.hpp`, `de_quy_co_nho.hpp`; `bench.cpp` (đo thời gian) |
| `src/ghi_buoc/` | Công cụ phụ làm dữ liệu cho web: bản ghi bước giống code thuần **từng dòng**, chỉ gắn thêm lệnh ghi lại từng bước (`kiem_tra_khop.py` kiểm tra hai bản khớp nhau) |
| `output/` | Kết quả từng trường hợp (.txt), `00_TONG_HOP.txt`; `output/tung_buoc/`: số phép toán và từng bước |
| `web/` | Giao diện trình bày (tự đưa lên GitHub Pages mỗi lần cập nhật) |
| `docs/` | Báo cáo (PDF, Word) và slide thuyết trình (PDF) |
| `tests/` | 32 bộ dữ liệu, `gen_data.cpp`, `MANIFEST.sha256` |
| `results/`, `charts/` | Số đo, cấu hình máy, đồ thị |

## Quy ước đếm
Thời gian là trung vị 5 lượt. `So sánh`: so sánh khóa (3 nhánh: phần tử bằng chốt tốn 2). `Ghi mảng`: mỗi lần ghi, một phép đổi chỗ tính 2. `Lời gọi`: tăng ngay đầu hàm đệ quy. QuickSort chốt cố định trên dữ liệu đã sắp/ngược chỉ đo đến n = 50.000.
