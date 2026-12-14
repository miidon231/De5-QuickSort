// ============================================================================
// trace.hpp — Đếm phép toán và ghi lại từng bước chạy của thuật toán.
//
// Cùng một mã thuật toán (sorts.hpp, leetcode.hpp) được biên dịch theo 3 chế độ:
//   -DMODE_TIME   : chỉ chạy thuật toán, không thêm chi phí nào (đo thời gian).
//   -DMODE_COUNT  : đếm số so sánh khóa, số lần ghi mảng, số lời gọi đệ quy.
//   (mặc định)    : TRACE — đếm và ghi lại TỪNG BƯỚC để in ra file .txt và
//                   để giao diện web phát lại.
//
// Các macro dùng trong mã thuật toán:
//   CMP(điều kiện)   so sánh khóa (được đếm vào "số phép so sánh")
//   IF(điều kiện)    kiểm tra điều khiển, ví dụ lo >= hi (không đếm)
//   SWAP(a, i, j)    đổi chỗ a[i] và a[j] (tính 2 lần ghi)
//   PUT(a, k, v)     ghi a[k] = v (tính 1 lần ghi)
//   CALL(lo, hi)     đặt đầu hàm đệ quy: tính 1 lời gọi
//   CALL1(n)         như CALL, cho hàm đệ quy theo một số n
//   WATCH(x, y, ..)  khai báo biến muốn hiện giá trị trên giao diện
//   STEP             đánh dấu "vừa chạy xong dòng này"
//
// Không dùng hàm có sẵn: đổi chỗ (hoanVi) và sinh số ngẫu nhiên (XorShift)
// đều tự viết ở dưới.
// ============================================================================
#pragma once

#include <string>
#include <utility>
#include <vector>

namespace tr {
// Sinh số giả ngẫu nhiên tự viết (xorshift 32 bit, Marsaglia 2003).
// Cùng hạt giống thì luôn ra cùng một dãy số -> chạy lại ra y hệt.
struct XorShift {
    unsigned x;
    explicit XorShift(unsigned seed = 202605) : x(seed ? seed : 1) {}
    void seed(unsigned s) { x = s ? s : 1; }
    unsigned next() {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        return x;
    }
};
inline XorShift rng(202605);
inline int randomIndex(int lo, int hi) {          // số ngẫu nhiên trong [lo, hi]
    return lo + (int)(rng.next() % (unsigned)(hi - lo + 1));
}

// Đổi chỗ a[i] và a[j] (tự viết, không dùng std::swap)
template <class A>
inline void hoanVi(A& a, int i, int j) {
    int t = a[i];
    a[i] = a[j];
    a[j] = t;
}
inline long long cmp = 0, wr = 0, calls = 0;
inline int depth = 0, maxDepth = 0;
inline void resetCounters(unsigned seed = 202605) {
    rng.seed(seed);
    cmp = wr = calls = 0;
    depth = maxDepth = 0;
}
}  // namespace tr

// ---------------------------------------------------------------- MODE_TIME
#if defined(MODE_TIME)

#define CMP(e) (e)
#define IF(e) (e)
#define SWAP(a, i, j) tr::hoanVi((a), (i), (j))
#define PUT(a, k, v) ((a)[(k)] = (v))
#define CALL(lo, hi) ((void)0)
#define CALL1(n) ((void)0)
#define CALLN() ((void)0)
#define WATCH(...) ((void)0)
#define STEP ((void)0)

// ---------------------------------------------------------------- MODE_COUNT
#elif defined(MODE_COUNT)

namespace tr {
struct CountCall {
    CountCall() {
        ++calls;
        if (++depth > maxDepth) maxDepth = depth;
    }
    ~CountCall() { --depth; }
};
}  // namespace tr

#define CMP(e) (++tr::cmp, (e))
#define IF(e) (e)
#define SWAP(a, i, j) (tr::wr += 2, tr::hoanVi((a), (i), (j)))
#define PUT(a, k, v) (++tr::wr, (a)[(k)] = (v))
#define CALL(lo, hi) tr::CountCall trCall_
#define CALL1(n) tr::CountCall trCall_
#define CALLN() tr::CountCall trCall_
#define WATCH(...) ((void)0)
#define STEP ((void)0)

// ---------------------------------------------------------------- TRACE
#else

#include <cstdio>
#include <cstring>
#ifdef __GNUC__
#pragma GCC diagnostic ignored "-Wparentheses"
#endif

namespace tr {

struct Var   { std::string name; const void* ptr; int type; };
struct Frame { std::string fn; int lo, hi; int nargs; size_t varStart; };
struct Event {
    char kind;                 // F gọi, R trả về, C so sánh, I kiểm tra, S đổi chỗ, P ghi, L dòng
    int line;
    std::string text;          // lời giải thích tiếng Việt
    std::vector<int> mark;     // chỉ số mảng vừa bị tác động
    bool hasArr = false, hasAux = false, hasStack = false;
    std::vector<int> arr, aux; // ảnh chụp mảng (chỉ lưu khi có thay đổi)
    std::vector<std::string> stack;
    std::vector<std::pair<std::string, std::string>> vars;
    long long cmp, wr, calls;
};

inline bool recording = false;
inline std::vector<Event> events;
inline std::vector<Var> vars;
inline std::vector<Frame> frames;
inline const int* mainPtr = nullptr;
inline const int* auxPtr = nullptr;
inline int mainN = 0;
inline std::vector<int> lastArr, lastAux;
inline std::vector<std::string> lastStack;
inline bool firstEvent = true;

inline void start(const int* data, int n, bool rec) {
    events.clear(); vars.clear(); frames.clear();
    lastArr.clear(); lastAux.clear(); lastStack.clear();
    mainPtr = data; mainN = n; auxPtr = nullptr;
    firstEvent = true; recording = rec;
}

// In số: số nguyên thì không có phần thập phân
inline std::string num(double d) {
    char buf[40];
    if (d > -1e15 && d < 1e15 && d == (double)(long long)d)
        std::snprintf(buf, sizeof buf, "%.0f", d);
    else
        std::snprintf(buf, sizeof buf, "%.10g", d);
    return buf;
}

inline std::string label(const Frame& f) {
    if (f.nargs == 0) return f.fn + "()";
    if (f.nargs == 1) return f.fn + "(" + std::to_string(f.lo) + ")";
    return f.fn + "(" + std::to_string(f.lo) + ", " + std::to_string(f.hi) + ")";
}

inline void emit(char kind, int line, const std::string& text, std::vector<int> mark = {}) {
    if (!recording || events.size() >= 20000) return;
    Event ev;
    ev.kind = kind; ev.line = line; ev.text = text; ev.mark = std::move(mark);
    std::vector<int> arr;
    if (mainPtr) arr.assign(mainPtr, mainPtr + mainN);
    if (firstEvent || arr != lastArr) { ev.hasArr = true; ev.arr = arr; lastArr = arr; }
    if (auxPtr) {
        std::vector<int> aux(auxPtr, auxPtr + mainN);
        if (aux != lastAux) { ev.hasAux = true; ev.aux = aux; lastAux = aux; }
    }
    std::vector<std::string> st;
    for (const Frame& f : frames) st.push_back(label(f));
    if (firstEvent || st != lastStack) { ev.hasStack = true; ev.stack = st; lastStack = st; }
    for (size_t k = frames.empty() ? 0 : frames.back().varStart; k < vars.size(); ++k) {
        const Var& v = vars[k];
        double d = v.type == 0 ? (double)*static_cast<const int*>(v.ptr)
                 : v.type == 1 ? (double)*static_cast<const long long*>(v.ptr)
                               : *static_cast<const double*>(v.ptr);
        ev.vars.push_back({v.name, num(d)});
    }
    ev.cmp = cmp; ev.wr = wr; ev.calls = calls;
    firstEvent = false;
    events.push_back(std::move(ev));
}

struct Call {
    int line;
    Call(const char* fn, int lo, int hi, int nargs, int ln) : line(ln) {
        ++calls;
        if (++depth > maxDepth) maxDepth = depth;
        frames.push_back({fn, lo, hi, nargs, vars.size()});
        emit('F', line, "Gọi " + label(frames.back()));
    }
    ~Call() {
        emit('R', line, "Xong " + label(frames.back()) + " — quay về nơi gọi");
        frames.pop_back();
        --depth;
    }
};

struct Watch {
    size_t mark;
    void add(const std::string& n, const int& v)       { vars.push_back({n, &v, 0}); }
    void add(const std::string& n, const long long& v) { vars.push_back({n, &v, 1}); }
    void add(const std::string& n, const double& v)    { vars.push_back({n, &v, 2}); }
    template <class... T>
    Watch(const char* names, const T&... v) : mark(vars.size()) {
        std::vector<std::string> n(1);
        for (const char* c = names; *c; ++c) {
            if (*c == ',') n.push_back("");
            else if (*c != ' ') n.back() += *c;
        }
        size_t k = 0;
        (add(n[k++], v), ...);
    }
    ~Watch() { vars.resize(mark); }
};

// ---- Tách biểu thức "vế trái <phép> vế phải" để in được giá trị hai vế ----
struct Expr { double l, r; const char* op; bool res; };
template <class L> struct Lhs {
    L v;
    template <class R> Expr operator<(const R& r) const  { return {(double)v, (double)r, "<",  v < r}; }
    template <class R> Expr operator<=(const R& r) const { return {(double)v, (double)r, "<=", v <= r}; }
    template <class R> Expr operator>(const R& r) const  { return {(double)v, (double)r, ">",  v > r}; }
    template <class R> Expr operator>=(const R& r) const { return {(double)v, (double)r, ">=", v >= r}; }
    template <class R> Expr operator==(const R& r) const { return {(double)v, (double)r, "==", v == r}; }
    template <class R> Expr operator!=(const R& r) const { return {(double)v, (double)r, "!=", v != r}; }
    template <class R> Expr operator&(const R& r) const  { return {(double)v, (double)r, "&",  (v & r) != 0}; }
};
struct Dec {
    template <class L> Lhs<L> operator<=(const L& v) const { return {v}; }
};

inline bool test(char kind, const Expr& e, const char* text, int line) {
    if (kind == 'C') ++cmp;
    if (recording) {
        std::string s = std::string(kind == 'C' ? "So sánh " : "Kiểm tra ") + text + "  →  " +
                        num(e.l) + " " + e.op + " " + num(e.r) + "  →  " + (e.res ? "ĐÚNG" : "SAI");
        emit(kind, line, s);
    }
    return e.res;
}

template <class A>
void swapAt(A& a, int i, int j, int line, const char* name) {
    int x = a[i], y = a[j];
    hoanVi(a, i, j);
    wr += 2;
    if (recording)
        emit('S', line, "Đổi chỗ " + std::string(name) + "[" + std::to_string(i) + "] ↔ " + name + "[" +
                        std::to_string(j) + "]  (" +
                        std::to_string(x) + " ↔ " + std::to_string(y) + ")", {i, j});
}

template <class A>
void put(A& a, int k, int v, int line, const char* name) {
    a[k] = v;
    ++wr;
    if (!recording) return;
    bool isMain = &a[0] == mainPtr;
    if (!isMain) auxPtr = &a[0];
    std::string where = std::string(name) + "[" + std::to_string(k) + "] = " + std::to_string(v);
    if (!isMain) emit('P', line, "Ghi vào mảng phụ " + where, {k});
    else if (std::string(name) == "a") emit('P', line, "Chép về " + where, {k});
    else emit('P', line, "Ghi nhớ " + where, {k});
}

}  // namespace tr

#define TR_JOIN_(a, b) a##b
#define TR_JOIN(a, b) TR_JOIN_(a, b)
#define CMP(e) tr::test('C', (tr::Dec() <= e), #e, __LINE__)
#define IF(e) tr::test('I', (tr::Dec() <= e), #e, __LINE__)
#define SWAP(a, i, j) tr::swapAt((a), (i), (j), __LINE__, #a)
#define PUT(a, k, v) tr::put((a), (k), (v), __LINE__, #a)
#define CALL(lo, hi) tr::Call trCall_(__func__, (lo), (hi), 2, __LINE__)
#define CALL1(n) tr::Call trCall_(__func__, (n), (n), 1, __LINE__)
#define CALLN() tr::Call trCall_(__func__, 0, 0, 0, __LINE__)
#define WATCH(...) tr::Watch TR_JOIN(trWatch_, __LINE__)(#__VA_ARGS__, __VA_ARGS__)
#define STEP tr::emit('L', __LINE__, "Cập nhật biến")

#endif
