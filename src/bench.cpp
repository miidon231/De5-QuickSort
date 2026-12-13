// ============================================================================
// bench.cpp — Đo thời gian và đếm phép toán cho 7 giải thuật sắp xếp
//
// Dữ liệu đọc từ đúng 32 file trong tests/ (4 loại × 8 kích thước) nên ai chạy
// lại cũng nhận cùng một bộ test. Mỗi cấu hình chạy 5 lượt.
//
// Biên dịch hai bản riêng (bộ đếm không làm sai thời gian đo):
//   g++ -O2 -std=c++17 -DMODE_TIME  bench.cpp -o bench_time
//   g++ -O2 -std=c++17 -DMODE_COUNT bench.cpp -o bench_count
// Cần ngăn xếp lớn cho trường hợp suy biến: thêm -Wl,--stack,536870912 (Windows)
// hoặc "ulimit -s unlimited" (Linux). bench.bat làm sẵn tất cả.
//
// Giới hạn duy nhất: QuickSort chốt cố định trên dữ liệu đã sắp xếp / sắp ngược
// chỉ chạy đến n = 50.000 (chạy lớn hơn mất nhiều phút vì độ phức tạp n^2).
// ============================================================================
#if !defined(MODE_TIME) && !defined(MODE_COUNT)
#error "Bien dich voi -DMODE_TIME hoac -DMODE_COUNT"
#endif

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

#include "sorts.hpp"

using std::vector;

static const char* DATA[] = {"random", "sorted", "reversed", "duplicates"};
static const int SIZES[] = {1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000};
static const int RUNS = 5;
static const int FIXED_LIMIT = 50000;

struct Algo { const char* name; void (*fn)(int*, int); };

static void fixedRun(int* a, int n)  { quickSortFixed(a, 0, n - 1); }
static void randomRun(int* a, int n) { quickSortRandom(a, 0, n - 1); }
static void med3Run(int* a, int n)   { quickSortMedian3(a, 0, n - 1); }
static void hoareRun(int* a, int n)  { quickSortHoare(a, 0, n - 1); }
static void way3Run(int* a, int n)   { quickSort3Way(a, 0, n - 1); }
static void mergeRun(int* a, int n)  { mergeSortRec(a, 0, n); }
static void heapRun(int* a, int n)   { heapSort(a, n); }

static const Algo ALGOS[] = {
    {"QS_co_dinh_Lomuto", fixedRun}, {"QS_ngau_nhien", randomRun},
    {"QS_median_of_3", med3Run},     {"QS_Hoare", hoareRun},
    {"QS_3_nhanh", way3Run},         {"MergeSort", mergeRun},
    {"HeapSort", heapRun},
};

// Kiểm tra kết quả mà không dùng hàm sắp xếp có sẵn:
//   (1) mảng ra không giảm;
//   (2) mảng ra là hoán vị của mảng vào: cùng số phần tử, cùng tổng, cùng tổng
//       bình phương và cùng tổng "giá trị băm" của từng phần tử.
static unsigned long long bam(int v) {
    unsigned long long z = (unsigned long long)(long long)v + 0x9E3779B97F4A7C15ULL;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}
struct DauVan { unsigned long long tong = 0, tongBinhPhuong = 0, tongBam = 0; };
static DauVan dauVan(const vector<int>& v) {
    DauVan d;
    for (int x : v) {
        unsigned long long u = (unsigned long long)(long long)x;
        d.tong += u;
        d.tongBinhPhuong += u * u;
        d.tongBam += bam(x);
    }
    return d;
}
static bool dungKetQua(const vector<int>& out, const DauVan& vao) {
    for (size_t i = 1; i < out.size(); ++i)
        if (out[i - 1] > out[i]) return false;
    DauVan ra = dauVan(out);
    return ra.tong == vao.tong && ra.tongBinhPhuong == vao.tongBinhPhuong && ra.tongBam == vao.tongBam;
}

static int docSo(const std::string& s) {             // đọc số nguyên (tự viết)
    size_t i = 0;
    bool am = false;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) am = s[i++] == '-';
    long long v = 0;
    for (; i < s.size() && s[i] >= '0' && s[i] <= '9'; ++i) v = v * 10 + (s[i] - '0');
    return (int)(am ? -v : v);
}

static vector<int> load(const std::string& path, int n) {
    std::ifstream f(path);
    if (!f) { std::fprintf(stderr, "Khong mo duoc %s\n", path.c_str()); std::exit(2); }
    vector<int> v;
    v.reserve(n);
    for (std::string line; std::getline(f, line);)
        if (!line.empty() && line[0] != '#') v.push_back(docSo(line));
    if ((int)v.size() != n) {
        std::fprintf(stderr, "%s co %zu so, can %d\n", path.c_str(), v.size(), n);
        std::exit(2);
    }
    return v;
}

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "tests";
    std::printf("algo,data,n,run,time_us,cmp,wr,calls,max_depth\n");
    for (int dt = 0; dt < 4; dt++) {
        for (int n : SIZES) {
            const vector<int> input =
                load(dir + "/" + DATA[dt] + "_n" + std::to_string(n) + ".txt", n);
            const DauVan vao = dauVan(input);
            for (const Algo& al : ALGOS) {
                bool quadratic = al.fn == fixedRun && (dt == 1 || dt == 2);
                if (quadratic && n > FIXED_LIMIT) continue;
                for (int run = 1; run <= RUNS; run++) {
                    vector<int> a = input;
                    g_aux.assign(n, 0);                    // cấp phát ngoài vùng đo
                    tr::resetCounters(202605u + run);      // chốt ngẫu nhiên khác nhau mỗi lượt
                    auto t0 = std::chrono::steady_clock::now();
                    al.fn(a.data(), n);
                    auto t1 = std::chrono::steady_clock::now();
                    if (!dungKetQua(a, vao)) {            // kiểm tra ngoài vùng đo
                        std::fprintf(stderr, "SAI: %s %s n=%d\n", al.name, DATA[dt], n);
                        return 1;
                    }
                    long long us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
                    std::printf("%s,%s,%d,%d,%lld,%lld,%lld,%lld,%d\n", al.name, DATA[dt], n, run,
                                us, tr::cmp, tr::wr, tr::calls, tr::maxDepth);
                    std::fflush(stdout);
                }
            }
            std::fprintf(stderr, "xong %-10s n=%d\n", DATA[dt], n);
        }
    }
    return 0;
}
