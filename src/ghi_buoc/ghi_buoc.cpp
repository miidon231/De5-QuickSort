// ============================================================================
// ghi_buoc.cpp — Công cụ phụ: làm dữ liệu cho giao diện web (không cần học).
// Chương trình chính của đề là src/main.cpp.
//
//   ghi_buoc                      chạy hết, ghi output/tung_buoc/*.txt và web/data/*.js
//   ghi_buoc <thuat_toan> <ca>    in từng bước một trường hợp ra màn hình
//   ghi_buoc --list               liệt kê mã thuật toán và mã trường hợp
//
// Mỗi trường hợp chạy 2 lần:
//   1) code thuần src/*.hpp            -> kết quả và kết luận ĐÚNG/SAI
//   2) bản ghi bước src/ghi_buoc/*.hpp -> số phép toán và từng bước cho web
// ============================================================================
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <sstream>
#include <string>
#include <vector>

#include "cases.hpp"
#include "trace.hpp"

namespace thuan {                  // code thuần: dùng để chạy và chấm ĐÚNG/SAI
#include "../sap_xep.hpp"
#include "../leetcode.hpp"
#include "../de_quy_co_nho.hpp"
}
namespace ghi {                    // bản ghi bước: cùng code, ghi lại từng bước
#include "sap_xep.hpp"
#include "leetcode.hpp"
#include "de_quy_co_nho.hpp"
}

#ifdef _WIN32
extern "C" __declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int);
#endif

namespace fs = std::filesystem;
using std::string;
using std::vector;

static const int TRACE_LIMIT = 16;   // chỉ ghi từng bước khi mảng <= 16 phần tử

struct Case {
    string id, name, input, expected;
    vector<int> data;                                  // mảng mà thuật toán thao tác
    bool traced;
    std::function<bool(vector<int>&, string&, bool)> body;   // chạy (true: bản ghi bước), trả về ĐÚNG/SAI
};
struct Algo {
    string id, file, title, source;                    // source: sap_xep, leetcode, de_quy_co_nho
    vector<string> funcs;
    vector<Case> cases;
    string arrayName = "a";                            // tên mảng hiện trên giao diện
    bool noArray = false;                              // thuật toán không dùng mảng
};
struct Result {
    string output;
    bool pass;
    bool sameAsTrace;                                  // code thuần và bản ghi bước ra cùng kết quả
    long long cmp, wr, calls;
    int depth;
    vector<tr::Event> events;
};

// ------------------------------------------------------------ tiện ích chuỗi
static string join(const vector<int>& v, size_t maxShow = 20) {
    if (v.empty()) return "(rỗng)";
    string s;
    for (size_t i = 0; i < v.size(); ++i) {
        if (v.size() > maxShow && i == maxShow / 2) {
            s += "... ";
            i = v.size() - maxShow / 2;
        }
        s += std::to_string(v[i]) + " ";
    }
    s.pop_back();
    if (v.size() > maxShow) s += "   (n = " + std::to_string(v.size()) + ")";
    return s;
}

// Đáp án tham chiếu: sắp xếp chèn — đơn giản, hiển nhiên đúng, độc lập với
// các thuật toán cần kiểm tra (không dùng hàm sắp xếp có sẵn).
static vector<int> sapXepChen(vector<int> v) {
    for (size_t i = 1; i < v.size(); ++i) {
        int x = v[i];
        size_t j = i;
        while (j > 0 && v[j - 1] > x) { v[j] = v[j - 1]; --j; }
        v[j] = x;
    }
    return v;
}

// ------------------------------------------------------------ dựng danh mục
using Sorter = std::function<void(vector<int>&, bool)>;
static Case makeSortCase(const SortCase& c, Sorter sorter) {
    const vector<int> ref = sapXepChen(c.data);
    return {c.id, c.name, join(c.data), join(ref), c.data, (int)c.data.size() <= TRACE_LIMIT,
            [ref, sorter](vector<int>& a, string& out, bool g) {
                sorter(a, g);
                out = join(a);
                return a == ref;
            }};
}

static vector<Algo> buildAlgos() {
    vector<Algo> algos;
    auto addSort = [&](const string& id, const string& file, const string& title,
                       vector<string> funcs, void (*p)(vector<int>&), void (*g)(vector<int>&)) {
        Algo a{id, file, title, "sap_xep", std::move(funcs), {}};
        Sorter fn = [p, g](vector<int>& v, bool ghiBuoc) { if (ghiBuoc) g(v); else p(v); };
        for (const SortCase& c : sortCases()) a.cases.push_back(makeSortCase(c, fn));
        algos.push_back(std::move(a));
    };
    addSort("co_dinh", "01_QuickSort_chot_co_dinh", "QuickSort — chốt cố định (Lomuto)",
            {"phanHoachLomuto", "quickSortChotCuoi"}, thuan::sapChotCuoi, ghi::sapChotCuoi);
    addSort("ngau_nhien", "02_QuickSort_chot_ngau_nhien", "QuickSort — chốt ngẫu nhiên (Lomuto)",
            {"phanHoachLomuto", "quickSortNgauNhien"}, thuan::sapNgauNhien, ghi::sapNgauNhien);
    addSort("median3", "03_QuickSort_median_of_3", "QuickSort — chốt median-of-three (Lomuto)",
            {"phanHoachLomuto", "chonTrungVi3", "quickSortTrungVi3"}, thuan::sapTrungVi3, ghi::sapTrungVi3);
    addSort("hoare", "04_QuickSort_Hoare", "QuickSort — phân hoạch Hoare",
            {"phanHoachHoare", "quickSortHoare"}, thuan::sapHoare, ghi::sapHoare);
    addSort("ba_nhanh", "05_QuickSort_3_nhanh", "QuickSort — phân hoạch 3 nhánh",
            {"quickSort3Nhanh"}, thuan::sap3Nhanh, ghi::sap3Nhanh);
    addSort("merge", "06_MergeSort", "MergeSort", {"tronHaiDoan", "mergeSort"},
            thuan::sapMerge, ghi::sapMerge);
    addSort("heap", "07_HeapSort", "HeapSort", {"vunDong", "heapSort"}, thuan::sapHeap, ghi::sapHeap);
    addSort("lc912", "08_LeetCode_912", "LeetCode 912 — Sort an Array", {"Solution912"},
            [](vector<int>& a) { thuan::Solution912 s; s.sortArray(a); },
            [](vector<int>& a) { ghi::Solution912 s; s.sortArray(a); });

    Algo k{"lc215", "09_LeetCode_215", "LeetCode 215 — Phần tử lớn thứ k", "leetcode", {"Solution215"}, {}};
    for (const KthCase& c : kthCases()) {
        const vector<int> ref = sapXepChen(c.data);               // tăng dần
        int want = ref[ref.size() - (size_t)c.k], kk = c.k;      // lớn thứ k
        k.cases.push_back({c.id, c.name, join(c.data) + " ; k = " + std::to_string(c.k),
                           std::to_string(want), c.data, (int)c.data.size() <= TRACE_LIMIT,
                           [kk, want](vector<int>& a, string& out, bool g) {
                               thuan::Solution215 p;
                               ghi::Solution215 q;
                               int got = g ? q.findKthLargest(a, kk) : p.findKthLargest(a, kk);
                               out = std::to_string(got);
                               return got == want;
                           }});
    }
    algos[7].source = "leetcode";
    algos.push_back(std::move(k));

    Algo col{"lc75", "10_LeetCode_75", "LeetCode 75 — Sort Colors", "leetcode", {"Solution75"}, {}};
    for (const SortCase& c : colorCases())
        col.cases.push_back(makeSortCase(c, [](vector<int>& a, bool g) {
            if (g) { ghi::Solution75 s; s.sortColors(a); }
            else   { thuan::Solution75 s; s.sortColors(a); }
        }));
    algos.push_back(std::move(col));

    Algo pw{"lc50", "11_LeetCode_50", "LeetCode 50 — Pow(x, n)", "leetcode", {"Solution50"}, {}};
    for (const PowCase& c : powCases()) {
        double x = c.x, want = c.expected;
        int n = c.n;
        pw.cases.push_back({c.id, c.name, "x = " + tr::num(x) + " ; n = " + std::to_string(n),
                            tr::num(want), {}, true,
                            [x, n, want](vector<int>&, string& out, bool g) {
                                thuan::Solution50 p;
                                ghi::Solution50 q;
                                double got = g ? q.myPow(x, n) : p.myPow(x, n);
                                out = tr::num(got);
                                double diff = got - want, scale = want < 0 ? -want : want;
                                if (diff < 0) diff = -diff;
                                return got == want || diff <= 1e-9 * scale;
                            }});
    }
    algos.push_back(std::move(pw));

    // ---- Đệ quy có nhớ / quy hoạch động: Fibonacci và lũy thừa -------------
    auto addFib = [&](const string& id, const string& file, const string& title, const string& fn,
                      int traceMax, int maxN, const string& table,
                      std::function<int(int, vector<int>&)> runP, std::function<int(int, vector<int>&)> runG) {
        Algo al{id, file, title, "de_quy_co_nho", {fn}, {}};
        al.arrayName = table.empty() ? "a" : table;
        al.noArray = table.empty();
        for (const FibCase& c : fibCases()) {
            if (c.n > maxN) continue;   // đệ quy thuần quá chậm với n lớn
            int n = c.n, want = c.expected;
            vector<int> data = table.empty() ? vector<int>{} : vector<int>(n + 1, -1);
            al.cases.push_back({c.id, c.name, "n = " + std::to_string(n), std::to_string(want), data,
                                n <= traceMax, [n, want, runP, runG](vector<int>& bang, string& out, bool g) {
                                    int got = g ? runG(n, bang) : runP(n, bang);
                                    out = std::to_string(got);
                                    return got == want;
                                }});
        }
        algos.push_back(std::move(al));
    };
    // F(30) trở lên với đệ quy thuần mất hàng triệu lời gọi: chỉ chạy tới F(30)
    addFib("fib_de_quy", "12_Fibonacci_de_quy_thuan", "Fibonacci — đệ quy thuần (không nhớ)", "fibDeQuy", 7, 30, "",
           [](int n, vector<int>&) { return thuan::fibDeQuy(n); }, [](int n, vector<int>&) { return ghi::fibDeQuy(n); });
    addFib("fib_co_nho", "13_Fibonacci_de_quy_co_nho", "Fibonacci — đệ quy có nhớ", "fibCoNho", 12, 46, "nho",
           thuan::fibCoNho, ghi::fibCoNho);
    addFib("fib_quy_hoach", "14_Fibonacci_quy_hoach_dong", "Fibonacci — quy hoạch động", "fibQuyHoach", 12, 46, "bang",
           thuan::fibQuyHoach, ghi::fibQuyHoach);
    auto addPow = [&](const string& id, const string& file, const string& title, const string& fn,
                      double (*runP)(double, int), double (*runG)(double, int)) {
        Algo al{id, file, title, "de_quy_co_nho", {fn}, {}};
        al.noArray = true;
        for (const PowNCase& c : powNCases()) {
            double x = c.x, want = c.expected;
            int n = c.n;
            al.cases.push_back({c.id, c.name, "x = " + tr::num(x) + " ; n = " + std::to_string(n), tr::num(want),
                                {}, n <= 20, [x, n, want, runP, runG](vector<int>&, string& out, bool g) {
                                    double got = g ? runG(x, n) : runP(x, n);
                                    out = tr::num(got);
                                    double diff = got - want;
                                    if (diff < 0) diff = -diff;
                                    return got == want || diff <= 1e-9 * want;
                                }});
        }
        algos.push_back(std::move(al));
    };
    addPow("luy_thua_cham", "15_Luy_thua_goi_lai_2_lan", "Lũy thừa — gọi lại bài con 2 lần (chậm)", "luyThuaCham",
           thuan::luyThuaCham, ghi::luyThuaCham);
    addPow("luy_thua_nhanh", "16_Luy_thua_nho_bai_con", "Lũy thừa — nhớ bài con (nhanh)", "luyThuaNhanh",
           thuan::luyThuaNhanh, ghi::luyThuaNhanh);
    return algos;
}

static void datHatGiong() {                           // cùng hạt giống ngẫu nhiên cho 2 lần chạy
    thuan::hatGiong = 202605;
    ghi::hatGiong = 202605;
}

static Result execute(const Case& c) {
    Result r;
    vector<int> a = c.data;                           // 1) code thuần: kết quả, ĐÚNG/SAI
    datHatGiong();
    tr::resetCounters();
    tr::recording = false;
    r.pass = c.body(a, r.output, false);

    vector<int> b = c.data;                           // 2) bản ghi bước: đếm và ghi từng bước
    datHatGiong();
    tr::resetCounters();
    tr::start(b.data(), (int)b.size(), c.traced);
    string traceOut;
    bool tracePass = c.body(b, traceOut, true);
    r.sameAsTrace = traceOut == r.output && tracePass == r.pass;
    tr::emit('E', 0, "Kết thúc. Kết quả: " + traceOut);
    r.cmp = tr::cmp; r.wr = tr::wr; r.calls = tr::calls; r.depth = tr::maxDepth;
    r.events = tr::events;
    tr::recording = false;
    return r;
}

// ------------------------------------------------------------ xuất file .txt
static string traceText(const Algo& al, const Result& r) {
    std::ostringstream o;
    vector<int> arr;
    int no = 0;
    for (const tr::Event& e : r.events) {
        if (e.hasArr) arr = e.arr;
        o << "  #" << ++no;
        if (e.line) o << "  [" << al.source << ".hpp dòng " << e.line << "]";
        o << "  " << e.text;
        if (!e.vars.empty()) {
            o << "   |";
            for (const auto& v : e.vars) o << " " << v.first << "=" << v.second;
        }
        if (e.kind == 'S' || e.kind == 'P') o << "\n        mảng: " << join(arr, 32);
        o << "\n";
    }
    return o.str();
}

static void printResult(std::ostream& o, const Algo& al, const Case& c, const Result& r, bool steps) {
    o << "------------------------------------------------------------------------\n";
    o << "Trường hợp: " << c.name << "  [" << c.id << "]\n";
    o << "Đầu vào : " << c.input << "\n";
    o << "Đầu ra  : " << r.output << "\n";
    o << "Đáp án  : " << c.expected << "\n";
    o << "Kết luận: " << (r.pass ? "ĐÚNG" : "SAI") << "\n";
    if (!r.sameAsTrace)
        o << "Lưu ý: code trong src/ đã khác bản ghi bước src/ghi_buoc/, số đếm và từng bước dưới đây là của bản ghi bước.\n";
    o << "So sánh = " << r.cmp << " ; Ghi mảng = " << r.wr << " ; Lời gọi đệ quy = " << r.calls
      << " ; Độ sâu lớn nhất = " << r.depth << "\n";
    if (!steps) return;
    if (c.traced) o << "Từng bước:\n" << traceText(al, r);
    else o << "(Mảng lớn hơn " << TRACE_LIMIT << " phần tử: chỉ kiểm tra kết quả, không in từng bước.)\n";
}

// ------------------------------------------------------------ xuất dữ liệu web
static string js(const string& s) {
    string o = "\"";
    for (unsigned char c : s) {
        if (c == '"' || c == '\\') { o += '\\'; o += c; }
        else if (c == '\n') o += "\\n";
        else if (c == '\r') continue;
        else if (c == '\t') o += "    ";
        else o += c;
    }
    return o + "\"";
}
template <class T, class F> static string jsList(const vector<T>& v, F f) {
    string o = "[";
    for (size_t i = 0; i < v.size(); ++i) o += (i ? "," : "") + f(v[i]);
    return o + "]";
}
static string jsInts(const vector<int>& v) {
    return jsList(v, [](int x) { return std::to_string(x); });
}

static string caseJson(const Case& c, const Result& r) {
    string o = "{\"id\":" + js(c.id) + ",\"name\":" + js(c.name) + ",\"input\":" + js(c.input) +
               ",\"data\":" + jsInts(c.data) + ",\"output\":" + js(r.output) +
               ",\"pass\":" + (r.pass ? "true" : "false") + ",\"cmp\":" + std::to_string(r.cmp) +
               ",\"wr\":" + std::to_string(r.wr) + ",\"calls\":" + std::to_string(r.calls) +
               ",\"events\":";
    o += jsList(r.events, [](const tr::Event& e) {
        string s = string("{\"k\":\"") + e.kind + "\",\"l\":" + std::to_string(e.line) + ",\"t\":" + js(e.text);
        if (!e.mark.empty()) s += ",\"m\":" + jsInts(e.mark);
        if (e.hasArr) s += ",\"a\":" + jsInts(e.arr);
        if (e.hasAux) s += ",\"x\":" + jsInts(e.aux);
        if (e.hasStack) s += ",\"s\":" + jsList(e.stack, [](const string& f) { return js(f); });
        if (!e.vars.empty())
            s += ",\"v\":" + jsList(e.vars, [](const std::pair<string, string>& p) {
                     return "[" + js(p.first) + "," + js(p.second) + "]";
                 });
        s += ",\"c\":" + std::to_string(e.cmp) + ",\"w\":" + std::to_string(e.wr) +
             ",\"n\":" + std::to_string(e.calls) + "}";
        return s;
    });
    return o + "}";
}

static string readFile(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) {
        std::fprintf(stderr, "Không mở được %s — hãy chạy từ thư mục gốc dự án (build.bat).\n",
                     p.string().c_str());
        std::exit(2);
    }
    std::ostringstream o;
    o << f.rdbuf();
    return o.str();
}

static void writeFile(const fs::path& p, const string& text) {
    std::ofstream f(p, std::ios::binary);
    if (!f) { std::fprintf(stderr, "Không ghi được %s\n", p.string().c_str()); std::exit(2); }
    f << text;
}

// Tìm thư mục gốc dự án (có input/ và src/) từ thư mục hiện tại hoặc nơi đặt file .exe
static bool goToProjectRoot(const char* exe) {
    std::error_code ec;
    vector<fs::path> starts = {fs::current_path(ec)};
    fs::path p = fs::absolute(fs::path(exe), ec);
    if (!ec) starts.push_back(p.parent_path());
    for (fs::path d : starts)
        for (; !d.empty(); d = d.parent_path()) {
            if (fs::exists(d / "input" / "sap_xep.txt", ec) && fs::exists(d / "src" / "sap_xep.hpp", ec)) {
                fs::current_path(d, ec);
                return !ec;
            }
            if (d == d.parent_path()) break;
        }
    return false;
}

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    if (!goToProjectRoot(argv[0])) {
        std::fprintf(stderr, "Không tìm thấy thư mục dự án (cần có input/ và src/).\n");
        return 2;
    }
    vector<Algo> algos = buildAlgos();

    if (argc == 2 && string(argv[1]) == "--list") {
        for (const Algo& a : algos) {
            std::printf("%-12s %s\n   ca:", a.id.c_str(), a.title.c_str());
            for (const Case& c : a.cases) std::printf(" %s", c.id.c_str());
            std::printf("\n");
        }
        return 0;
    }
    if (argc == 3) {                                   // xem một trường hợp
        for (const Algo& a : algos)
            if (a.id == argv[1])
                for (const Case& c : a.cases)
                    if (c.id == argv[2]) {
                        Result r = execute(c);
                        std::ostringstream o;
                        o << a.title << "\n";
                        printResult(o, a, c, r, true);
                        std::fputs(o.str().c_str(), stdout);
                        return r.pass ? 0 : 1;
                    }
        std::printf("Không có thuật toán/trường hợp này. Xem danh sách: ghi_buoc --list\n");
        return 2;
    }

    fs::create_directories("output/tung_buoc");
    fs::create_directories("web/data");
    const string BOM = "\xEF\xBB\xBF";

    std::ostringstream sum;
    sum << BOM << "SỐ PHÉP TOÁN TỪNG TRƯỜNG HỢP (bản ghi bước) — Đề 5 QuickSort\n\n";
    int total = 0, passed = 0, khacBanGhi = 0;
    string index = "window.DE5_INDEX=[";

    for (size_t ai = 0; ai < algos.size(); ++ai) {
        const Algo& al = algos[ai];
        std::ostringstream txt;
        txt << BOM << al.title << "\n" << al.cases.size() << " trường hợp có sẵn\n";
        sum << "== " << al.title << "\n";
        sum << "   Kết luận  So sánh      Ghi mảng     Lời gọi   Trường hợp\n";
        string data = "window.DE5_DATA=window.DE5_DATA||{};\nwindow.DE5_DATA[" + js(al.id) +
                      "]={\"id\":" + js(al.id) + ",\"title\":" + js(al.title) + ",\"source\":" + js(al.source) +
                      ",\"funcs\":" + jsList(al.funcs, [](const string& f) { return js(f); }) +
                      ",\"arrayName\":" + js(al.arrayName) + ",\"noArray\":" + (al.noArray ? "true" : "false") +
                      ",\"cases\":[";
        bool first = true;
        int ok = 0;
        for (const Case& c : al.cases) {
            Result r = execute(c);
            ++total;
            if (r.pass) { ++passed; ++ok; }
            if (!r.sameAsTrace) ++khacBanGhi;
            printResult(txt, al, c, r, true);
            char line[160];
            std::snprintf(line, sizeof line, "   %-4s      %-12lld %-12lld %-9lld ",
                          r.pass ? "DUNG" : "SAI", r.cmp, r.wr, r.calls);
            sum << line << c.name << " [" << c.id << "]\n";
            if (c.traced) {
                data += (first ? "\n" : ",\n") + caseJson(c, r);
                first = false;
            }
        }
        data += "\n]};\n";
        writeFile(fs::path("output/tung_buoc") / (al.file + ".txt"), txt.str());
        writeFile(fs::path("web/data") / (al.id + ".js"), data);
        sum << "\n";
        index += (ai ? "," : "") + string("{\"id\":") + js(al.id) + ",\"title\":" + js(al.title) + "}";
        std::printf("%-44s %3d/%zu đúng  ->  output/tung_buoc/%s.txt\n", al.title.c_str(), ok,
                    al.cases.size(), al.file.c_str());
    }
    sum << "TỔNG: " << passed << "/" << total << " trường hợp ĐÚNG\n";
    writeFile("output/tung_buoc/00_TONG_HOP.txt", sum.str());
    writeFile("web/data/index.js", index + "];\n");
    writeFile("web/data/source.js",
              "window.DE5_SOURCE={\"sap_xep\":" + js(readFile("src/sap_xep.hpp")) +
              ",\"leetcode\":" + js(readFile("src/leetcode.hpp")) +
              ",\"de_quy_co_nho\":" + js(readFile("src/de_quy_co_nho.hpp")) + "};\n");

    if (khacBanGhi)
        std::printf("\nLưu ý: %d trường hợp code trong src/ cho kết quả khác bản ghi bước src/ghi_buoc/\n"
                    "(do code vừa được sửa). Kết luận ĐÚNG/SAI là của code trong src/.\n", khacBanGhi);
    std::printf("\nTỔNG: %d/%d trường hợp ĐÚNG. Xem output/tung_buoc/00_TONG_HOP.txt\n", passed, total);
    return passed == total ? 0 : 1;
}
