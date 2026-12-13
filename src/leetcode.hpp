// ============================================================================
// leetcode.hpp — Lời giải 4 bài LeetCode của Đề 5 (912, 215, 75, 50)
// Giữ đúng dạng class Solution như trên LeetCode, không dùng hàm có sẵn.
// Khi nộp bài: bỏ các dòng CALL / WATCH / STEP, thay CMP(x), IF(x) bằng x,
// và thay SWAP(a, i, j) bằng 3 lệnh đổi chỗ: t = a[i]; a[i] = a[j]; a[j] = t;
// ============================================================================
#pragma once

#include <vector>
#include "trace.hpp"

// ---------------------------------------------------------------------------
// LC 912 — Sort an Array
// QuickSort 3 nhánh + chốt ngẫu nhiên; đệ quy nhánh NHỎ trước, lặp trên nhánh
// lớn (khử đệ quy đuôi) => ngăn xếp sâu nhất O(log n).
// ---------------------------------------------------------------------------
class Solution912 {
    unsigned seed = 912;                       // sinh số ngẫu nhiên tự viết (xorshift)
    int randomIndex(int lo, int hi) {
        seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
        return lo + (int)(seed % (unsigned)(hi - lo + 1));
    }
    void qs(std::vector<int>& a, int lo, int hi) {
        CALL(lo, hi);
        WATCH(lo, hi);
        while (IF(lo < hi)) {
            int p = a[randomIndex(lo, hi)];              // chốt ngẫu nhiên
            int lt = lo, i = lo, gt = hi;
            WATCH(p, lt, i, gt); STEP;
            while (i <= gt) {                            // phân hoạch 3 nhánh
                if (CMP(a[i] < p))      { SWAP(a, lt, i); lt++; i++; }
                else if (CMP(a[i] > p)) { SWAP(a, i, gt); gt--; }
                else                    { i++; STEP; }
            }
            if (IF(lt - lo < hi - gt)) { qs(a, lo, lt - 1); lo = gt + 1; }
            else                       { qs(a, gt + 1, hi); hi = lt - 1; }
            STEP;
        }
    }
public:
    std::vector<int> sortArray(std::vector<int>& nums) {
        qs(nums, 0, (int)nums.size() - 1);
        return nums;
    }
};

// ---------------------------------------------------------------------------
// LC 215 — Kth Largest Element (QuickSelect 3 nhánh)
// Chỉ đi tiếp vào ĐÚNG một nhánh chứa vị trí target = n - k. Kỳ vọng O(n).
// ---------------------------------------------------------------------------
class Solution215 {
    unsigned seed = 215;
    int randomIndex(int lo, int hi) {
        seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
        return lo + (int)(seed % (unsigned)(hi - lo + 1));
    }
public:
    int findKthLargest(std::vector<int>& nums, int k) {
        CALL(0, (int)nums.size() - 1);
        int lo = 0, hi = (int)nums.size() - 1;
        int target = (int)nums.size() - k;       // vị trí trong mảng TĂNG dần
        WATCH(k, target, lo, hi); STEP;
        while (true) {
            int p = nums[randomIndex(lo, hi)];
            int lt = lo, i = lo, gt = hi;
            WATCH(p, lt, i, gt); STEP;
            while (i <= gt) {
                if (CMP(nums[i] < p))      { SWAP(nums, lt, i); lt++; i++; }
                else if (CMP(nums[i] > p)) { SWAP(nums, i, gt); gt--; }
                else                       { i++; STEP; }
            }
            if (IF(target < lt))      hi = lt - 1;   // đáp án ở nhánh trái
            else if (IF(target > gt)) lo = gt + 1;   // đáp án ở nhánh phải
            else return nums[target];                // nằm trong nhóm == chốt
            STEP;
        }
    }
};

// ---------------------------------------------------------------------------
// LC 75 — Sort Colors (cờ Hà Lan): phân hoạch 3 nhánh với chốt = 1
// ---------------------------------------------------------------------------
class Solution75 {
public:
    void sortColors(std::vector<int>& nums) {
        CALL(0, (int)nums.size() - 1);
        int low = 0, i = 0, gt = (int)nums.size() - 1;
        WATCH(low, i, gt); STEP;
        while (i <= gt) {
            if (CMP(nums[i] == 0))      { SWAP(nums, low, i); low++; i++; }   // 0 về đầu
            else if (CMP(nums[i] == 2)) { SWAP(nums, i, gt); gt--; }          // 2 về cuối, giữ i
            else                        { i++; STEP; }                        // 1 ở giữa
        }
    }
};

// ---------------------------------------------------------------------------
// LC 50 — Pow(x, n): bình phương liên tiếp, T(n) = T(n/2) + 1 => O(log n)
// Bẫy: n = -2^31 thì -n tràn kiểu int => ép sang long long TRƯỚC.
// ---------------------------------------------------------------------------
class Solution50 {
public:
    double myPow(double x, int n) {
        CALLN();
        long long e = n;                          // ép kiểu ngay từ đầu
        double r = 1.0;
        WATCH(x, e, r); STEP;
        if (IF(e < 0)) { x = 1.0 / x; e = -e; STEP; }   // x^(-n) = (1/x)^n
        while (IF(e > 0)) {
            if (IF(e & 1)) { r *= x; STEP; }      // bit cuối là 1: nhân thêm x
            x *= x;                               // x, x^2, x^4, x^8 ...
            e >>= 1; STEP;
        }
        return r;
    }
};
