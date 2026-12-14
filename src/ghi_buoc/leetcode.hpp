// ============================================================================
// ghi_buoc/leetcode.hpp — BẢN GHI TỪNG BƯỚC của src/leetcode.hpp, chỉ dùng cho giao diện web
// và cho phần đếm phép toán. Giống code thuần TỪNG DÒNG, chỉ gắn thêm lệnh ghi:
#include "trace.hpp"
// Không dùng hàm có sẵn: đổi chỗ và sinh số ngẫu nhiên tự viết trong class.
// ============================================================================
#pragma once
#include <vector>
using namespace std;

// ---------------------------------------------------------------------------
// LC 912 — Sort an Array
// QuickSort 3 nhánh, chốt ngẫu nhiên. Đệ quy bên NHỎ hơn, bên lớn hơn thì lặp
// tiếp, nên ngăn xếp đệ quy sâu nhiều nhất khoảng log n tầng.
// ---------------------------------------------------------------------------
class Solution912 {
public:
    vector<int> sortArray(vector<int>& nums) {
        quickSort(nums, 0, nums.size() - 1);
        return nums;
    }

private:
    unsigned int hatGiong = 912;
    int ngauNhien(int dau, int cuoi) {           // số ngẫu nhiên trong [dau, cuoi] (xorshift)
        hatGiong ^= hatGiong << 13;
        hatGiong ^= hatGiong >> 17;
        hatGiong ^= hatGiong << 5;
        return dau + hatGiong % (cuoi - dau + 1);
    }
    void hoanVi(int &x, int &y) {
        int tam = x;
        x = y;
        y = tam;
    }
    void quickSort(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);
        while (IF(dau < cuoi)) { WATCH(dau, cuoi);
            int chot = a[ngauNhien(dau, cuoi)];
            int trai = dau, i = dau, phai = cuoi; WATCH(chot, trai, i, phai); STEP;
            while (i <= phai) {                          // phân hoạch 3 nhánh
                if (CMP(a[i] < chot))      { SWAP(a, trai, i); trai++; i++; }
                else if (CMP(a[i] > chot)) { SWAP(a, i, phai); phai--; }
                else                  { i++; STEP; }
            }
            if (IF(trai - dau < cuoi - phai)) { quickSort(a, dau, trai - 1); dau = phai + 1; STEP; }
            else                          { quickSort(a, phai + 1, cuoi); cuoi = trai - 1; STEP; }
        }
    }
};

// ---------------------------------------------------------------------------
// LC 215 — Kth Largest Element in an Array (QuickSelect 3 nhánh)
// Chỉ đi tiếp vào MỘT bên chứa đáp án, nên trung bình chỉ O(n).
// ---------------------------------------------------------------------------
class Solution215 {
public:
    int findKthLargest(vector<int>& nums, int k) { CALL(0, (int)nums.size() - 1);
        int dau = 0, cuoi = nums.size() - 1;
        int viTri = nums.size() - k; WATCH(k, viTri, dau, cuoi); STEP;                     // vị trí đáp án khi mảng tăng dần
        while (true) {
            int chot = nums[ngauNhien(dau, cuoi)];
            int trai = dau, i = dau, phai = cuoi; WATCH(chot, trai, i, phai); STEP;
            while (i <= phai) {
                if (CMP(nums[i] < chot))      { SWAP(nums, trai, i); trai++; i++; }
                else if (CMP(nums[i] > chot)) { SWAP(nums, i, phai); phai--; }
                else                     { i++; STEP; }
            }
            if (IF(viTri < trai))      cuoi = trai - 1;      // đáp án ở bên trái
            else if (IF(viTri > phai)) dau = phai + 1;       // đáp án ở bên phải
            else return nums[viTri];                     // đáp án bằng chốt
        }
    }

private:
    unsigned int hatGiong = 215;
    int ngauNhien(int dau, int cuoi) {
        hatGiong ^= hatGiong << 13;
        hatGiong ^= hatGiong >> 17;
        hatGiong ^= hatGiong << 5;
        return dau + hatGiong % (cuoi - dau + 1);
    }
    void hoanVi(int &x, int &y) {
        int tam = x;
        x = y;
        y = tam;
    }
};

// ---------------------------------------------------------------------------
// LC 75 — Sort Colors (cờ Hà Lan): một lượt, 0 về đầu, 2 về cuối, 1 ở giữa
// ---------------------------------------------------------------------------
class Solution75 {
public:
    void sortColors(vector<int>& nums) { CALL(0, (int)nums.size() - 1);
        int dau = 0, i = 0, cuoi = nums.size() - 1; WATCH(dau, i, cuoi); STEP;
        while (i <= cuoi) {
            if (CMP(nums[i] == 0))      { SWAP(nums, dau, i); dau++; i++; }   // 0 về đầu
            else if (CMP(nums[i] == 2)) { SWAP(nums, i, cuoi); cuoi--; }      // 2 về cuối, giữ i
            else                   { i++; STEP; }                                      // 1 để giữa
        }
    }

private:
    void hoanVi(int &x, int &y) {
        int tam = x;
        x = y;
        y = tam;
    }
};

// ---------------------------------------------------------------------------
// LC 50 — Pow(x, n): bình phương liên tiếp, T(n) = T(n/2) + 1 => O(log n)
// Bẫy: n = -2^31 thì -n bị tràn kiểu int, nên đổi sang long long TRƯỚC.
// ---------------------------------------------------------------------------
class Solution50 {
public:
    double myPow(double x, int n) { CALLN();
        long long soMu = n;                  // đổi sang long long ngay từ đầu
        double kq = 1; WATCH(x, soMu, kq); STEP;
        if (IF(soMu < 0)) { x = 1 / x; soMu = -soMu; STEP; }       // x^(-n) = (1/x)^n
        while (IF(soMu > 0)) {
            if (IF(soMu % 2 == 1)) kq = kq * x;  // số mũ lẻ: nhân thêm x
            x = x * x;                       // x, x^2, x^4, x^8, ...
            soMu = soMu / 2; STEP;
        }
        return kq;
    }
};
