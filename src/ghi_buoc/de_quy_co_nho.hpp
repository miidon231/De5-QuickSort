// ============================================================================
// ghi_buoc/de_quy_co_nho.hpp — BẢN GHI TỪNG BƯỚC của src/de_quy_co_nho.hpp, chỉ dùng cho giao diện web
// và cho phần đếm phép toán. Giống code thuần TỪNG DÒNG, chỉ gắn thêm lệnh ghi:
//   CMP(x), IF(x) = x;  SWAP(a, i, j) = SWAP(a, i, j);  PUT(a, k, v) = a[k] = v
//   CALL, WATCH, STEP: ghi lời gọi hàm, giá trị biến, dòng vừa chạy (xem trace.hpp)
#include "trace.hpp"
//   * Quy hoạch động: không đệ quy, điền bảng từ bài nhỏ nhất lên.
//
// Lưu ý: trong "f(a) + f(b)" C++ không quy định gọi f(a) hay f(b) trước, nên mỗi
// lời gọi đệ quy được viết một dòng riêng để máy nào cũng chạy cùng thứ tự.
// ============================================================================
#pragma once
#include <vector>
using namespace std;

int soLanGoi = 0;                            // đếm số lần gọi hàm, để so sánh các cách

// ---------------------------------------------------------------------------
// Fibonacci: F(0) = 0, F(1) = 1, F(n) = F(n-1) + F(n-2)
// ---------------------------------------------------------------------------

// 1) Đệ quy thường: F(n-2) bị tính lại rất nhiều lần
//    Số lời gọi tăng theo cấp số mũ (khoảng 1,618^n)
int fibDeQuy(int n) { CALL1(n);
    soLanGoi++;
    if (IF(n <= 1)) return n;                    // F(0) = 0, F(1) = 1
    int a = fibDeQuy(n - 1);                 // tính F(n-1) trước
    int b = fibDeQuy(n - 2);                 // rồi tới F(n-2)
    int kq = a + b; WATCH(n, kq); STEP;
    return kq;
}

// 2) Đệ quy có nhớ: nho[k] = -1 nghĩa là F(k) chưa tính
//    Mỗi F(k) chỉ tính đúng 1 lần  =>  O(n) lời gọi
int fibCoNho(int n, vector<int>& nho) { CALL1(n);
    soLanGoi++;
    if (IF(n <= 1)) return n;
    if (IF(nho[n] != -1)) return nho[n];         // đã tính rồi: lấy ra dùng lại
    int a = fibCoNho(n - 1, nho);
    int b = fibCoNho(n - 2, nho);
    PUT(nho, n, a + b);                          // ghi nhớ kết quả
    return nho[n];
}

// 3) Quy hoạch động: điền bảng từ nhỏ lên lớn, không đệ quy  =>  O(n)
int fibQuyHoach(int n, vector<int>& bang) { CALL1(n);
    soLanGoi++;
    if (IF(n <= 1)) return n;
    PUT(bang, 0, 0);
    PUT(bang, 1, 1);
    for (int i = 2; i <= n; i++) {
        WATCH(i); PUT(bang, i, bang[i - 1] + bang[i - 2]);  // dùng lại 2 kết quả đã có
    }
    return bang[n];
}

// ---------------------------------------------------------------------------
// Lũy thừa x^n (n >= 0): x^n = x^(n/2) * x^(n/2), nhân thêm x nếu n lẻ
// ---------------------------------------------------------------------------

// 4) Gọi 2 lần CÙNG một bài con x^(n/2)
//    T(n) = 2T(n/2) + 1  =>  định lý thợ trường hợp 1: Θ(n) lời gọi
double luyThuaCham(double x, int n) { CALL1(n);
    soLanGoi++;
    if (IF(n == 0)) return 1;
    double trai = luyThuaCham(x, n / 2);     // tính x^(n/2) lần 1
    double phai = luyThuaCham(x, n / 2);     // tính lại x^(n/2) lần 2
    double kq = trai * phai;
    if (IF(n % 2 == 1)) kq = kq * x;
    WATCH(x, n, kq); STEP; return kq;
}

// 5) Tính bài con 1 lần, nhớ vào biến "nua" rồi dùng lại
//    T(n) = T(n/2) + 1  =>  định lý thợ trường hợp 2: Θ(log n) lời gọi
double luyThuaNhanh(double x, int n) { CALL1(n);
    soLanGoi++;
    if (IF(n == 0)) return 1;
    double nua = luyThuaNhanh(x, n / 2);     // nhớ kết quả bài con
    double kq = nua * nua;
    if (IF(n % 2 == 1)) kq = kq * x;
    WATCH(x, n, nua, kq); STEP; return kq;
}
