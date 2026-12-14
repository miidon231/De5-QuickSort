# Đề 5 — Giải thuật đệ quy và phân tích QuickSort

Học phần **Phân tích và Thiết kế Thuật toán** — Trường Đại học Mở TP. Hồ Chí Minh.
Thành viên: Bành Quốc Hiếu, Nguyễn Trịnh Long, Hoàng Ngọc Quân.

![Giao diện trình bày thuật toán](charts/ui/ui1.png)

## Có gì trong dự án
- 7 thuật toán sắp xếp bằng C++17: QuickSort (chốt cố định, ngẫu nhiên, median-of-three; phân hoạch Lomuto, Hoare, 3 nhánh), MergeSort, HeapSort.
- LeetCode 912, 215, 75, 50.
- Đệ quy có nhớ và quy hoạch động: Fibonacci (3 cách), lũy thừa (2 cách).
- **288 trường hợp kiểm thử có sẵn**, chạy một lệnh, không nhập từ bàn phím.
- **Không dùng hàm có sẵn**: đổi chỗ, sinh số ngẫu nhiên (xorshift), đáp án kiểm thử đều tự viết.
- **Giao diện web**: mã C++ bên trái, từng bước chạy bên phải (mảng, con trỏ, ngăn xếp, bộ đếm, lời giải thích), có chế độ luyện dò tay.
- Đo thực nghiệm trên 32 bộ dữ liệu (4 loại × 8 kích thước) và 7 đồ thị.

## Chạy (Windows)
Cần g++ (ví dụ [WinLibs](https://winlibs.com)).

| Lệnh | Tác dụng |
|---|---|
| `build.bat` | Biên dịch, đọc `input/*.txt`, chạy mọi trường hợp → ghi `output/*.txt` và dữ liệu web |
| `build.bat hoare da_sap` | In từng bước một trường hợp |
| `build\run_all.exe --list` | Liệt kê mã thuật toán và trường hợp |
| `bench.bat` | Đo lại và vẽ đồ thị (cần Python + matplotlib) |

Linux/macOS: `make` và `make bench`.

**Visual Studio 2022:** *File → Open → Folder…* chọn thư mục dự án (có `CMakeLists.txt`), đợi CMake cấu hình xong, chọn mục khởi chạy **run_all.exe** rồi bấm ▶. Chương trình tự tìm thư mục `input/` nên chạy từ đâu cũng được.
Mở giao diện: nhấp đúp `web/index.html` (chạy được khi không có mạng).

## Cấu trúc
| Thư mục | Nội dung |
|---|---|
| `input/` | **Các trường hợp có sẵn** (mỗi dòng một trường hợp) — chương trình đọc từ đây |
| `src/` | `sorts.hpp`, `leetcode.hpp`, `memo.hpp`, `cases.hpp` (đọc input), `trace.hpp`, `run_all.cpp`, `bench.cpp` |
| `output/` | Kết quả từng trường hợp (.txt), `00_TONG_HOP.txt` |
| `web/` | Giao diện trình bày (triển khai Vercel: Root Directory = `web`) |
| `tests/` | 32 bộ dữ liệu, `gen_data.cpp`, `MANIFEST.sha256` |
| `results/`, `charts/` | Số đo, cấu hình máy, đồ thị |

Báo cáo và slide nộp riêng cho giảng viên, không đưa lên repo công khai.

## Quy ước đếm
Thời gian là trung vị 5 lượt. `So sánh`: so sánh khóa (3 nhánh: phần tử bằng chốt tốn 2). `Ghi mảng`: mỗi lần ghi, một phép đổi chỗ tính 2. `Lời gọi`: tăng ngay đầu hàm đệ quy. QuickSort chốt cố định trên dữ liệu đã sắp/ngược chỉ đo đến n = 50.000.

## Đưa giao diện lên Vercel
vercel.com → đăng nhập bằng GitHub → **Add New → Project** → Import repo này → **Root Directory: `web`** → **Deploy**. Sau đó dán link vào mục *About → Website* của repo.
