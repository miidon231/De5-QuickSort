// ============================================================================
// cases.hpp — Đọc các trường hợp kiểm thử CÓ SẴN từ thư mục input/
//
//   input/sap_xep.txt    7 thuật toán sắp xếp và LeetCode 912
//   input/lc215.txt      LeetCode 215 (phần tử lớn thứ k)
//   input/lc75.txt       LeetCode 75  (sắp xếp ba màu)
//   input/lc50.txt       LeetCode 50  (x mũ n)
//   input/fibonacci.txt  Fibonacci: đệ quy thuần, có nhớ, quy hoạch động
//   input/luy_thua.txt   Lũy thừa: gọi bài con 2 lần và nhớ bài con
//
// Mỗi dòng là một trường hợp, các cột cách nhau bằng dấu |
// Dòng trống hoặc bắt đầu bằng # được bỏ qua.
// Thêm trường hợp: thêm một dòng vào file rồi chạy lại build.bat
// (không cần sửa code, không phải nhập gì khi chương trình chạy).
// ============================================================================
#pragma once

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

struct SortCase { std::string id, name; std::vector<int> data; };
struct KthCase  { std::string id, name; std::vector<int> data; int k; };
struct PowCase  { std::string id, name; double x; int n; double expected; };
struct FibCase  { std::string id, name; int n; int expected; };
struct PowNCase { std::string id, name; double x; int n; double expected; };

namespace input {

inline std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) --b;
    return s.substr(a, b - a);
}

[[noreturn]] inline void fail(const std::string& file, int line, const std::string& why) {
    std::fprintf(stderr, "Lỗi ở %s dòng %d: %s\n", file.c_str(), line, why.c_str());
    std::exit(2);
}

// Đọc file, trả về các dòng đã tách theo dấu |, kèm số dòng để báo lỗi
struct Row { int line; std::vector<std::string> cols; };
inline std::vector<Row> readRows(const std::string& file, size_t columns) {
    std::ifstream f(file);
    if (!f) fail(file, 0, "không mở được file (hãy chạy từ thư mục gốc dự án)");
    std::vector<Row> rows;
    std::string text;
    for (int no = 1; std::getline(f, text); ++no) {
        if (no == 1 && text.rfind("\xEF\xBB\xBF", 0) == 0) text = text.substr(3);   // bỏ BOM
        std::string t = trim(text);
        if (t.empty() || t[0] == '#') continue;
        Row r{no, {}};
        size_t from = 0;                       // n dấu | chia dòng thành n + 1 cột
        for (size_t bar; (bar = text.find('|', from)) != std::string::npos; from = bar + 1)
            r.cols.push_back(trim(text.substr(from, bar - from)));
        r.cols.push_back(trim(text.substr(from)));
        if (r.cols.size() != columns)
            fail(file, no, "cần " + std::to_string(columns) + " cột, đang có " + std::to_string(r.cols.size()));
        rows.push_back(r);
    }
    return rows;
}

inline std::vector<int> numbers(const std::string& s, const std::string& file, int line) {
    std::vector<int> v;
    std::istringstream ss(s);
    long long x;
    while (ss >> x) {
        if (x < -2147483648LL || x > 2147483647LL) fail(file, line, "số vượt quá kiểu int");
        v.push_back((int)x);
    }
    if (!ss.eof()) fail(file, line, "có ký tự không phải số: " + s);
    return v;
}

inline int integer(const std::string& s, const std::string& file, int line) {
    std::vector<int> v = numbers(s, file, line);
    if (v.size() != 1) fail(file, line, "cần đúng một số nguyên: " + s);
    return v[0];
}

inline double real(const std::string& s, const std::string& file, int line) {
    std::istringstream ss(s);
    double x;
    if (!(ss >> x) || !(ss >> std::ws).eof()) fail(file, line, "cần một số thực: " + s);
    return x;
}

}  // namespace input

// ---- Dùng cho 7 giải thuật sắp xếp và LeetCode 912 --------------------------
inline std::vector<SortCase> sortCases(const std::string& file = "input/sap_xep.txt") {
    std::vector<SortCase> v;
    for (const auto& r : input::readRows(file, 3))
        v.push_back({r.cols[0], r.cols[1], input::numbers(r.cols[2], file, r.line)});
    return v;
}

// ---- LeetCode 215: phần tử lớn thứ k ----------------------------------------
inline std::vector<KthCase> kthCases(const std::string& file = "input/lc215.txt") {
    std::vector<KthCase> v;
    for (const auto& r : input::readRows(file, 4)) {
        KthCase c{r.cols[0], r.cols[1], input::numbers(r.cols[3], file, r.line),
                  input::integer(r.cols[2], file, r.line)};
        if (c.k < 1 || c.k > (int)c.data.size()) input::fail(file, r.line, "k phải nằm trong 1..n");
        v.push_back(c);
    }
    return v;
}

// ---- LeetCode 75: chỉ gồm 0, 1, 2 -------------------------------------------
inline std::vector<SortCase> colorCases(const std::string& file = "input/lc75.txt") {
    std::vector<SortCase> v;
    for (const auto& r : input::readRows(file, 3)) {
        SortCase c{r.cols[0], r.cols[1], input::numbers(r.cols[2], file, r.line)};
        for (int x : c.data)
            if (x < 0 || x > 2) input::fail(file, r.line, "LeetCode 75 chỉ nhận số 0, 1, 2");
        v.push_back(c);
    }
    return v;
}

// ---- LeetCode 50: tính x^n --------------------------------------------------
inline std::vector<PowCase> powCases(const std::string& file = "input/lc50.txt") {
    std::vector<PowCase> v;
    for (const auto& r : input::readRows(file, 5))
        v.push_back({r.cols[0], r.cols[1], input::real(r.cols[2], file, r.line),
                     input::integer(r.cols[3], file, r.line), input::real(r.cols[4], file, r.line)});
    return v;
}

// ---- Fibonacci ----------------------------------------------------------------
inline std::vector<FibCase> fibCases(const std::string& file = "input/fibonacci.txt") {
    std::vector<FibCase> v;
    for (const auto& r : input::readRows(file, 4)) {
        FibCase c{r.cols[0], r.cols[1], input::integer(r.cols[2], file, r.line),
                  input::integer(r.cols[3], file, r.line)};
        if (c.n < 0 || c.n > 46) input::fail(file, r.line, "n phải nằm trong 0..46 (F(47) vượt kiểu int)");
        v.push_back(c);
    }
    return v;
}

// ---- Lũy thừa x^n với n >= 0 ------------------------------------------------
inline std::vector<PowNCase> powNCases(const std::string& file = "input/luy_thua.txt") {
    std::vector<PowNCase> v;
    for (const auto& r : input::readRows(file, 5)) {
        PowNCase c{r.cols[0], r.cols[1], input::real(r.cols[2], file, r.line),
                   input::integer(r.cols[3], file, r.line), input::real(r.cols[4], file, r.line)};
        if (c.n < 0) input::fail(file, r.line, "n phải >= 0");
        v.push_back(c);
    }
    return v;
}
