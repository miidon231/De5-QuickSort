// ============================================================================
// sorts.hpp — 7 giải thuật sắp xếp của Đề 5
// (dùng chung cho run_all.cpp, bench.cpp và giao diện web)
//
// CMP, SWAP, PUT, CALL, WATCH, STEP chỉ để đếm và ghi lại từng bước,
// không làm thay đổi thuật toán (xem trace.hpp).
// ============================================================================
#pragma once

#include <vector>
#include "trace.hpp"

// ---------------------------------------------------------------------------
// Phân hoạch Lomuto: chốt = phần tử cuối a[hi]
// Bất biến: a[lo..i] <= chốt,  a[i+1..j-1] > chốt
// ---------------------------------------------------------------------------
inline int partitionLomuto(int* a, int lo, int hi) {
    int p = a[hi], i = lo - 1, j = lo;
    WATCH(p, i, j); STEP;
    for (; j < hi; j++) {
        if (CMP(a[j] <= p)) {      // phần tử không lớn hơn chốt
            i++;
            SWAP(a, i, j);         // dồn về vùng bên trái
        }
    }
    SWAP(a, i + 1, hi);            // đưa chốt về đúng vị trí cuối cùng
    return i + 1;
}

// ---------------------------------------------------------------------------
// 1) QuickSort, chốt cố định (phần tử cuối)
// ---------------------------------------------------------------------------
inline void quickSortFixed(int* a, int lo, int hi) {
    CALL(lo, hi);
    if (IF(lo >= hi)) return;      // 0 hoặc 1 phần tử: đã sắp xếp
    int pos = partitionLomuto(a, lo, hi);
    WATCH(pos); STEP;
    quickSortFixed(a, lo, pos - 1);
    quickSortFixed(a, pos + 1, hi);
}

// ---------------------------------------------------------------------------
// 2) QuickSort, chốt ngẫu nhiên
// ---------------------------------------------------------------------------
inline void quickSortRandom(int* a, int lo, int hi) {
    CALL(lo, hi);
    if (IF(lo >= hi)) return;
    SWAP(a, tr::randomIndex(lo, hi), hi);   // chọn ngẫu nhiên, đưa chốt về cuối
    int pos = partitionLomuto(a, lo, hi);
    WATCH(pos); STEP;
    quickSortRandom(a, lo, pos - 1);
    quickSortRandom(a, pos + 1, hi);
}

// ---------------------------------------------------------------------------
// 3) QuickSort, chốt median-of-three: trung vị của a[lo], a[mid], a[hi]
// ---------------------------------------------------------------------------
inline void medianOfThree(int* a, int lo, int hi) {
    int mid = lo + (hi - lo) / 2;
    WATCH(lo, mid, hi); STEP;
    if (CMP(a[mid] < a[lo])) SWAP(a, mid, lo);
    if (CMP(a[hi] < a[lo]))  SWAP(a, hi, lo);    // a[lo] là số nhỏ nhất
    if (CMP(a[mid] < a[hi])) SWAP(a, mid, hi);   // trung vị về cuối làm chốt
}

inline void quickSortMedian3(int* a, int lo, int hi) {
    CALL(lo, hi);
    if (IF(lo >= hi)) return;
    medianOfThree(a, lo, hi);
    int pos = partitionLomuto(a, lo, hi);
    WATCH(pos); STEP;
    quickSortMedian3(a, lo, pos - 1);
    quickSortMedian3(a, pos + 1, hi);
}

// ---------------------------------------------------------------------------
// 4) QuickSort, phân hoạch Hoare: chốt = phần tử giữa
// Bảo đảm: mọi a[lo..j] <= mọi a[j+1..hi]
// ---------------------------------------------------------------------------
inline int partitionHoare(int* a, int lo, int hi) {
    int p = a[lo + (hi - lo) / 2], i = lo - 1, j = hi + 1;
    WATCH(p, i, j); STEP;
    while (true) {
        do { i++; } while (CMP(a[i] < p));   // tìm phần tử >= chốt từ bên trái
        do { j--; } while (CMP(a[j] > p));   // tìm phần tử <= chốt từ bên phải
        if (IF(i >= j)) return j;            // hai con trỏ gặp nhau: dừng
        SWAP(a, i, j);
    }
}

inline void quickSortHoare(int* a, int lo, int hi) {
    CALL(lo, hi);
    if (IF(lo >= hi)) return;
    int pos = partitionHoare(a, lo, hi);
    WATCH(pos); STEP;
    quickSortHoare(a, lo, pos);              // chú ý: pos, KHÔNG phải pos - 1
    quickSortHoare(a, pos + 1, hi);
}

// ---------------------------------------------------------------------------
// 5) QuickSort 3 nhánh (Dijkstra), chốt ngẫu nhiên
// Bất biến: [lo,lt) < p | [lt,i) == p | [i,gt] chưa xét | (gt,hi] > p
// ---------------------------------------------------------------------------
inline void quickSort3Way(int* a, int lo, int hi) {
    CALL(lo, hi);
    if (IF(lo >= hi)) return;
    int p = a[tr::randomIndex(lo, hi)];
    int lt = lo, i = lo, gt = hi;
    WATCH(p, lt, i, gt); STEP;
    while (i <= gt) {
        if (CMP(a[i] < p))      { SWAP(a, lt, i); lt++; i++; }
        else if (CMP(a[i] > p)) { SWAP(a, i, gt); gt--; }   // giữ nguyên i
        else                    { i++; STEP; }
    }
    quickSort3Way(a, lo, lt - 1);            // nhóm == chốt không đệ quy lại
    quickSort3Way(a, gt + 1, hi);
}

// ---------------------------------------------------------------------------
// 6) MergeSort trên đoạn [lo, hi) — dùng mảng phụ
// ---------------------------------------------------------------------------
inline std::vector<int> g_aux;               // mảng phụ, cấp phát một lần

inline void mergeRuns(int* a, int lo, int mid, int hi) {
    int i = lo, j = mid, k = lo;
    WATCH(mid, i, j, k); STEP;
    while (i < mid && j < hi) {
        if (CMP(a[j] < a[i])) { PUT(g_aux, k, a[j]); j++; }
        else                  { PUT(g_aux, k, a[i]); i++; }  // bằng nhau lấy trái: ổn định
        k++;
    }
    while (i < mid) { PUT(g_aux, k, a[i]); i++; k++; }
    while (j < hi)  { PUT(g_aux, k, a[j]); j++; k++; }
    for (k = lo; k < hi; k++) PUT(a, k, g_aux[k]);
}

inline void mergeSortRec(int* a, int lo, int hi) {
    CALL(lo, hi - 1);
    if (IF(hi - lo < 2)) return;
    int mid = lo + (hi - lo) / 2;
    WATCH(mid); STEP;
    mergeSortRec(a, lo, mid);
    mergeSortRec(a, mid, hi);
    mergeRuns(a, lo, mid, hi);
}

// ---------------------------------------------------------------------------
// 7) HeapSort
// ---------------------------------------------------------------------------
inline void siftDown(int* a, int size, int i) {   // sửa max-heap tại nút i
    int L = 0, R = 0, big = i;
    WATCH(size, i, L, R, big);
    while (true) {
        L = 2 * i + 1; R = 2 * i + 2; big = i; STEP;
        if (L < size && CMP(a[L] > a[big])) big = L;
        if (R < size && CMP(a[R] > a[big])) big = R;
        if (IF(big == i)) return;                 // cha đã lớn nhất
        SWAP(a, i, big);
        i = big;
    }
}

inline void heapSort(int* a, int n) {
    CALL(0, n - 1);
    for (int s = n / 2 - 1; s >= 0; s--) siftDown(a, n, s);   // xây max-heap
    for (int e = n - 1; e > 0; e--) {
        SWAP(a, 0, e);                     // đưa phần tử lớn nhất về cuối
        siftDown(a, e, 0);                 // sửa heap cho phần còn lại
    }
}

// ---------------------------------------------------------------- gọi chung
inline void sortFixed(std::vector<int>& v)   { quickSortFixed(v.data(), 0, (int)v.size() - 1); }
inline void sortRandom(std::vector<int>& v)  { quickSortRandom(v.data(), 0, (int)v.size() - 1); }
inline void sortMedian3(std::vector<int>& v) { quickSortMedian3(v.data(), 0, (int)v.size() - 1); }
inline void sortHoare(std::vector<int>& v)   { quickSortHoare(v.data(), 0, (int)v.size() - 1); }
inline void sort3Way(std::vector<int>& v)    { quickSort3Way(v.data(), 0, (int)v.size() - 1); }
inline void sortMerge(std::vector<int>& v) {
    g_aux.assign(v.size(), 0);
    mergeSortRec(v.data(), 0, (int)v.size());
}
inline void sortHeap(std::vector<int>& v)    { heapSort(v.data(), (int)v.size()); }
