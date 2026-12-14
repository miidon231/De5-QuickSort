// ============================================================================
// gen_data.cpp — Sinh bộ test theo kích thước và loại dữ liệu cho Đề 5
// Tiểu luận: Giải thuật đệ quy và phân tích QuickSort
//
// Mục đích (theo yêu cầu "Bộ test" của học phần):
//   * mỗi tệp test ghi rõ kích thước và loại dữ liệu ngay trong TÊN tệp;
//   * sinh bằng script có SEED CỐ ĐỊNH nên chạy lại ở máy nào cũng cho ra
//     đúng bộ test như nhau (tái lập 100%);
//
// Biên dịch và chạy:
//   g++ -O2 -std=c++17 gen_data.cpp -o gen_data
//   ./gen_data <thư_mục_đích>        (mặc định: .)
//
// Kết quả: với mỗi loại dữ liệu × 8 kích thước, sinh 1 tệp văn bản
//   <loại>_n<kích_thước>.txt
// dòng đầu là chú thích bắt đầu bằng '#', các dòng sau là n số nguyên,
// mỗi số một dòng.
//
// Ghi chú tái lập:
//   * bộ sinh số ngẫu nhiên tự viết (xorshift 32 bit), đặt lại hạt giống
//     202605 TRƯỚC MỖI TỆP nên từng tệp tái lập độc lập;
//   * ghi ở chế độ nhị phân (xuống dòng LF) để Windows và Linux ra tệp giống hệt,
//     kiểm chứng bằng: cd tests && sha256sum -c MANIFEST.sha256
//   * src/bench.cpp đọc trực tiếp 32 tệp này để đo.
// ============================================================================

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

// ---- tham số bộ test -------------------------------------
static const unsigned long long SEED = 202605ULL;   // seed cố định
static const int SIZES[] = {1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000};
static const int NSIZE = 8;

enum DataType { RANDOM = 0, SORTED = 1, REVERSED = 2, DUPLICATES = 3 };
static const char* DATA_NAME[] = {"random", "sorted", "reversed", "duplicates"};
static const char* DATA_DESC[] = {
    "so nguyen nhien ngau nhien trong [0, 1e9)",
    "day tang dan 0,1,...,n-1",
    "day giam dan n,n-1,...,1",
    "chi 100 gia tri phan biet 0..99 (nhieu phan tu trung)"
};

// ---- công thức sinh từng loại dữ liệu -----------------------------
// Sinh số giả ngẫu nhiên tự viết (xorshift 32 bit), giống ngauNhien trong src/sap_xep.hpp
struct XorShift {
    unsigned x;
    explicit XorShift(unsigned seed) : x(seed ? seed : 1) {}
    unsigned next() {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        return x;
    }
};

static void genData(DataType t, int n, std::vector<int>& a, XorShift& rng) {
    a.resize(n);
    switch (t) {
        case RANDOM:
            for (int i = 0; i < n; i++) a[i] = (int)(rng.next() % 1000000000u);
            break;
        case SORTED:
            for (int i = 0; i < n; i++) a[i] = i;
            break;
        case REVERSED:
            for (int i = 0; i < n; i++) a[i] = n - i;
            break;
        case DUPLICATES:                     // chỉ 100 giá trị phân biệt 0..99
            for (int i = 0; i < n; i++) a[i] = (int)(rng.next() % 100u);
            break;
    }
}

int main(int argc, char** argv) {
    const char* outDir = (argc > 1) ? argv[1] : ".";
    std::error_code ec;
    fs::create_directories(outDir, ec);
    if (ec) { std::fprintf(stderr, "Khong tao duoc thu muc %s\n", outDir); return 1; }

    std::vector<int> a;
    for (int dt = 0; dt < 4; dt++) {
        for (int si = 0; si < NSIZE; si++) {
            int n = SIZES[si];
            // re-seed TRƯỚC MỖI TỆP -> tệp nào cũng tái lập được độc lập
            XorShift rng((unsigned)SEED);
            genData((DataType)dt, n, a, rng);

            char path[512];
            std::snprintf(path, sizeof(path), "%s/%s_n%d.txt", outDir, DATA_NAME[dt], n);
            std::ofstream f(path, std::ios::binary);   // LF trên mọi hệ điều hành
            if (!f) { std::fprintf(stderr, "Khong ghi duoc %s\n", path); return 1; }
            f << "# bo test De5 | loai=" << DATA_NAME[dt] << " | n=" << n
              << " | seed=" << SEED << " | generator=gen_data.cpp (xorshift32, C++17)\n";
            f << "# mo ta: " << DATA_DESC[dt] << "\n";
            for (int i = 0; i < n; i++) f << a[i] << "\n";
            std::printf("Da sinh %s (%d so nguyen)\n", path, n);
        }
    }
    std::printf("Hoan thanh: 4 loai du lieu x 8 kich thuoc = 32 tep, seed = %llu\n", SEED);
    return 0;
}
