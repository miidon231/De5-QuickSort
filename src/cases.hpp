// ============================================================================
// cases.hpp — Danh mục trường hợp kiểm thử CÓ SẴN (không phải nhập tay)
// Muốn thêm một trường hợp: thêm một dòng vào danh sách tương ứng rồi chạy lại.
// ============================================================================
#pragma once

#include <climits>
#include <string>
#include <vector>
#include "trace.hpp"

struct SortCase { std::string id, name; std::vector<int> data; };
struct KthCase  { std::string id, name; std::vector<int> data; int k; };
struct PowCase  { std::string id, name; double x; int n; double expected; };

// Sinh mảng ngẫu nhiên với hạt giống cố định (máy nào cũng ra giống nhau)
inline std::vector<int> randomArray(int n, unsigned seed, int lo, int hi) {
    tr::XorShift g(seed);
    std::vector<int> v(n);
    for (int& x : v) x = lo + (int)(g.next() % (unsigned)(hi - lo + 1));
    return v;
}

inline std::vector<int> rangeArray(int from, int to) {   // from..to (tăng hoặc giảm)
    std::vector<int> v;
    int step = from <= to ? 1 : -1;
    for (int x = from; x != to + step; x += step) v.push_back(x);
    return v;
}

// ---- Dùng cho 7 giải thuật sắp xếp và LeetCode 912 --------------------------
inline std::vector<SortCase> sortCases() {
    return {
        {"de_bai",        "Bộ mẫu 10 phần tử",            {29, 10, 14, 37, 14, 3, 29, 18, 9, 14}},
        {"rong",          "Mảng rỗng",                    {}},
        {"mot",           "1 phần tử",                    {42}},
        {"hai_tang",      "2 phần tử đã đúng thứ tự",     {1, 2}},
        {"hai_giam",      "2 phần tử sai thứ tự",         {2, 1}},
        {"ba",            "3 phần tử",                    {3, 1, 2}},
        {"da_sap",        "Đã sắp xếp",                   rangeArray(1, 10)},
        {"sap_nguoc",     "Sắp xếp ngược",                rangeArray(10, 1)},
        {"toan_bang",     "Toàn bằng nhau",               {7, 7, 7, 7, 7, 7, 7, 7}},
        {"hai_gia_tri",   "Chỉ có 2 giá trị",             {1, 0, 1, 0, 1, 0, 1, 0}},
        {"nhieu_trung",   "Nhiều giá trị trùng",          {4, 2, 4, 1, 4, 3, 4}},
        {"so_am",         "Toàn số âm",                   {-5, -1, -9, -3, -7, -2}},
        {"am_duong",      "Số âm, số 0, số dương",        {3, -2, 0, -7, 5, 0, -1, 8}},
        {"bien_int",      "Giá trị biên của kiểu int",    {INT_MAX, INT_MIN, 0, -1, 1, INT_MAX, INT_MIN}},
        {"gan_sap",       "Gần như đã sắp xếp",           {1, 2, 3, 4, 10, 6, 7, 8, 9, 5}},
        {"hinh_nui",      "Tăng rồi giảm",                {1, 3, 5, 7, 9, 8, 6, 4, 2}},
        {"rang_cua",      "Răng cưa",                     {1, 5, 2, 6, 3, 7, 4, 8}},
        {"hoare_mau",     "Ví dụ Hoare trong báo cáo",    {8, 3, 5, 1, 9, 2, 7}},
        {"mau_4",         "Ví dụ MergeSort / HeapSort",   {5, 2, 4, 1}},
        {"ngau_nhien_1",  "Ngẫu nhiên, hạt giống 1",      randomArray(12, 1, 0, 99)},
        {"ngau_nhien_2",  "Ngẫu nhiên, hạt giống 2",      randomArray(12, 2, 0, 99)},
        {"ngau_nhien_3",  "Ngẫu nhiên, hạt giống 3",      randomArray(12, 3, -50, 50)},
        {"lon_ngau_nhien","Lớn: 1000 số ngẫu nhiên",      randomArray(1000, 4, 0, 999999)},
        {"lon_da_sap",    "Lớn: 5000 số đã sắp xếp",      rangeArray(1, 5000)},
        {"lon_sap_nguoc", "Lớn: 5000 số sắp ngược",       rangeArray(5000, 1)},
        {"lon_trung",     "Lớn: 5000 số, chỉ 10 giá trị", randomArray(5000, 5, 0, 9)},
    };
}

// ---- LeetCode 215: phần tử lớn thứ k ----------------------------------------
inline std::vector<KthCase> kthCases() {
    return {
        {"mau_1",      "Ví dụ 1 của LeetCode",     {3, 2, 1, 5, 6, 4}, 2},
        {"mau_2",      "Ví dụ 2 của LeetCode",     {3, 2, 3, 1, 2, 4, 5, 5, 6}, 4},
        {"mot",        "1 phần tử",                {1}, 1},
        {"toan_bang",  "Toàn bằng nhau",           {7, 7, 7, 7}, 2},
        {"so_am",      "Toàn số âm",               {-1, -5, -3}, 1},
        {"k_bang_n",   "k = n (phần tử nhỏ nhất)", rangeArray(9, 1), 9},
        {"k_bang_1",   "k = 1 (phần tử lớn nhất)", rangeArray(1, 10), 1},
        {"de_bai",     "Bộ mẫu 10 phần tử, k = 3", {29, 10, 14, 37, 14, 3, 29, 18, 9, 14}, 3},
        {"lon",        "Lớn: 10000 số ngẫu nhiên", randomArray(10000, 6, -100000, 100000), 500},
        {"lon_bang",   "Lớn: 10000 số toàn bằng",  std::vector<int>(10000, 5), 5000},
    };
}

// ---- LeetCode 75: chỉ gồm 0, 1, 2 -------------------------------------------
inline std::vector<SortCase> colorCases() {
    return {
        {"mau_1",   "Ví dụ 1 của LeetCode", {2, 0, 2, 1, 1, 0}},
        {"mau_2",   "Ví dụ 2 của LeetCode", {2, 0, 1}},
        {"mot_0",   "Chỉ một số 0",         {0}},
        {"mot_1",   "Chỉ một số 1",         {1}},
        {"mot_2",   "Chỉ một số 2",         {2}},
        {"toan_0",  "Toàn số 0",            {0, 0, 0}},
        {"toan_1",  "Toàn số 1",            {1, 1, 1}},
        {"toan_2",  "Toàn số 2",            {2, 2, 2}},
        {"nguoc",   "Sắp ngược",            {2, 1, 0}},
        {"da_sap",  "Đã sắp xếp",           {0, 1, 2}},
        {"hon_hop", "Trộn lẫn",             {2, 2, 0, 0, 1, 1, 2, 0}},
        {"lon",     "Lớn: 10000 phần tử",   randomArray(10000, 7, 0, 2)},
    };
}

// ---- LeetCode 50: tính x^n (đáp án tính sẵn, không dùng hàm pow) ------------
inline std::vector<PowCase> powCases() {
    return {
        {"mau_1",      "Ví dụ 1 của LeetCode",      2.0, 10, 1024.0},
        {"mau_2",      "Ví dụ 2 của LeetCode",      2.1, 3, 9.261000000000001},
        {"mau_3",      "Số mũ âm",                  2.0, -2, 0.25},
        {"mu_0",       "Số mũ bằng 0",              5.0, 0, 1.0},
        {"co_so_0",    "Cơ số bằng 0",              0.0, 5, 0.0},
        {"mot_min",    "x = 1, n = INT_MIN",        1.0, INT_MIN, 1.0},
        {"am1_min",    "x = -1, n = INT_MIN",       -1.0, INT_MIN, 1.0},
        {"am1_max",    "x = -1, n = INT_MAX",       -1.0, INT_MAX, -1.0},
        {"hai_min",    "x = 2, n = INT_MIN",        2.0, INT_MIN, 0.0},
        {"phan_so",    "Cơ số nhỏ hơn 1",           0.5, 4, 0.0625},
        {"am_le",      "Cơ số âm, mũ lẻ",           -2.0, 3, -8.0},
        {"am_chan",    "Cơ số âm, mũ chẵn",         -2.0, 4, 16.0},
        {"mu_lon",     "Số mũ lớn",                 1.00001, 123456, 3.4368447520907104},
    };
}

// ---- Đệ quy có nhớ / quy hoạch động ----------------------------------------
struct FibCase { std::string id, name; int n; int expected; };
struct PowNCase { std::string id, name; double x; int n; double expected; };

inline std::vector<FibCase> fibCases() {          // giá trị F(n) theo định nghĩa
    return {
        {"f0",  "F(0)",  0,  0},          {"f1",  "F(1)",  1,  1},
        {"f2",  "F(2)",  2,  1},          {"f5",  "F(5)",  5,  5},
        {"f6",  "F(6)",  6,  8},          {"f10", "F(10)", 10, 55},
        {"f20", "F(20)", 20, 6765},       {"f25", "F(25)", 25, 75025},
        {"f30", "F(30)", 30, 832040},     {"f40", "F(40)", 40, 102334155},
        {"f45", "F(45)", 45, 1134903170},
    };
}

inline std::vector<PowNCase> powNCases() {
    return {
        {"mu_0",   "x = 2, n = 0",        2.0, 0,    1.0},
        {"mu_1",   "x = 7, n = 1",        7.0, 1,    7.0},
        {"mu_5",   "x = 3, n = 5",        3.0, 5,    243.0},
        {"mu_10",  "x = 2, n = 10",       2.0, 10,   1024.0},
        {"mu_13",  "x = 1,5, n = 13",     1.5, 13,   194.6195068359375},
        {"mu_20",  "x = 2, n = 20",       2.0, 20,   1048576.0},
        {"mu_1000","x = 1,0001, n = 1000",1.0001, 1000, 1.1051653926032206},
    };
}
