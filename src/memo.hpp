// ============================================================================
// memo.hpp — Đệ quy có nhớ (memoization) và quy hoạch động (dynamic programming)
//
// Ý tưởng chung: nếu cây đệ quy giải đi giải lại CÙNG MỘT bài toán con thì
// ghi nhớ kết quả bài con lần đầu, các lần sau lấy ra dùng lại.
//   * Đệ quy có nhớ: vẫn viết đệ quy (từ trên xuống), thêm bảng nhớ.
//   * Quy hoạch động: bỏ đệ quy, tính bảng từ bài nhỏ nhất lên (từ dưới lên).
//
// Lưu ý C++: trong "f(a) + f(b)" thứ tự gọi f(a), f(b) KHÔNG được quy định
// (g++ gọi trái trước, Visual Studio gọi phải trước). Vì vậy mỗi lời gọi đệ
// quy được tách ra một dòng riêng để thứ tự chạy giống nhau trên mọi máy.
// ============================================================================
#pragma once

#include <vector>
#include "trace.hpp"

// ---------------------------------------------------------------------------
// Fibonacci: F(0) = 0, F(1) = 1, F(n) = F(n-1) + F(n-2)
// ---------------------------------------------------------------------------

// 1) Đệ quy thuần: F(n-2) bị tính lại rất nhiều lần
//    Số lời gọi T(n) = T(n-1) + T(n-2) + 1  =>  tăng theo cấp số mũ (~1,618^n)
inline int fibDeQuy(int n) {
    CALL1(n);
    if (IF(n <= 1)) return n;                    // F(0) = 0, F(1) = 1
    int a = fibDeQuy(n - 1);                     // tính F(n-1) trước
    int b = fibDeQuy(n - 2);                     // rồi tới F(n-2)
    int kq = a + b;
    WATCH(n, kq); STEP;
    return kq;
}

// 2) Đệ quy có nhớ: nho[k] = -1 nghĩa là F(k) chưa tính
//    Mỗi F(k) chỉ tính đúng 1 lần  =>  O(n) lời gọi, bộ nhớ O(n)
inline int fibCoNho(int n, std::vector<int>& nho) {
    CALL1(n);
    if (IF(n <= 1)) return n;
    if (IF(nho[n] != -1)) return nho[n];         // đã tính rồi: lấy ra dùng lại
    int a = fibCoNho(n - 1, nho);
    int b = fibCoNho(n - 2, nho);
    int kq = a + b;
    PUT(nho, n, kq);                             // ghi nhớ kết quả
    return kq;
}

// 3) Quy hoạch động: điền bảng từ nhỏ lên lớn, không đệ quy  =>  O(n)
inline int fibQuyHoach(int n, std::vector<int>& bang) {
    CALL1(n);
    if (IF(n <= 1)) return n;
    PUT(bang, 0, 0);
    PUT(bang, 1, 1);
    for (int i = 2; i <= n; i++) {
        WATCH(i);
        PUT(bang, i, bang[i - 1] + bang[i - 2]); // dùng lại 2 kết quả đã có
    }
    return bang[n];
}

// ---------------------------------------------------------------------------
// Lũy thừa x^n (n >= 0): x^n = x^(n/2) * x^(n/2), nhân thêm x nếu n lẻ
// ---------------------------------------------------------------------------

// 4) Gọi lại 2 lần CÙNG một bài con x^(n/2)
//    T(n) = 2T(n/2) + 1  =>  định lý thợ trường hợp 1: Θ(n) lời gọi
inline double luyThuaCham(double x, int n) {
    CALL1(n);
    if (IF(n == 0)) return 1.0;
    double trai = luyThuaCham(x, n / 2);         // tính x^(n/2) lần 1
    double phai = luyThuaCham(x, n / 2);         // tính lại x^(n/2) lần 2
    double kq = trai * phai;
    if (IF(n % 2 == 1)) kq *= x;
    WATCH(x, n, kq); STEP;
    return kq;
}

// 5) Tính bài con 1 lần, nhớ vào biến "nua" rồi dùng lại
//    T(n) = T(n/2) + 1  =>  định lý thợ trường hợp 2: Θ(log n) lời gọi
inline double luyThuaNhanh(double x, int n) {
    CALL1(n);
    if (IF(n == 0)) return 1.0;
    double nua = luyThuaNhanh(x, n / 2);         // nhớ kết quả bài con
    double kq = nua * nua;
    if (IF(n % 2 == 1)) kq *= x;
    WATCH(x, n, nua, kq); STEP;
    return kq;
}
