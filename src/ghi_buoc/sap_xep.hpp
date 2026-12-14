// ============================================================================
// ghi_buoc/sap_xep.hpp — BẢN GHI TỪNG BƯỚC của src/sap_xep.hpp, chỉ dùng cho giao diện web
// và cho phần đếm phép toán. Giống code thuần TỪNG DÒNG, chỉ gắn thêm lệnh ghi:
//   CMP(x), IF(x) = x;  SWAP(a, i, j) = SWAP(a, i, j);  PUT(a, k, v) = a[k] = v
//   CALL, WATCH, STEP: ghi lời gọi hàm, giá trị biến, dòng vừa chạy (xem trace.hpp)
#include "trace.hpp"
// Quy ước: dau, cuoi là vị trí đầu và cuối của đoạn đang sắp.
// ============================================================================
#pragma once
#include <vector>
using namespace std;

// Đổi chỗ 2 số bằng biến tạm
void hoanVi(int &x, int &y) {
    int tam = x;
    x = y;
    y = tam;
}

// Sinh số ngẫu nhiên trong [dau, cuoi] (thuật toán xorshift)
unsigned int hatGiong = 202605;
int ngauNhien(int dau, int cuoi) {
    hatGiong ^= hatGiong << 13;
    hatGiong ^= hatGiong >> 17;
    hatGiong ^= hatGiong << 5;
    return dau + hatGiong % (cuoi - dau + 1);
}

// ---------------------------------------------------------------------------
// Phân hoạch Lomuto: chốt là phần tử cuối
// Xong: các số <= chốt ở bên trái, chốt ở vị trí trả về, các số > chốt ở bên phải
// ---------------------------------------------------------------------------
int phanHoachLomuto(vector<int>& a, int dau, int cuoi) {
    int chot = a[cuoi];
    int i = dau - 1; WATCH(chot, i); STEP;                         // a[dau..i] là vùng <= chốt
    for (int j = dau; j < cuoi; j++) {
        WATCH(j); if (CMP(a[j] <= chot)) {                  // gặp số không lớn hơn chốt
            i++;
            SWAP(a, i, j);              // dồn về vùng bên trái
        }
    }
    SWAP(a, i + 1, cuoi);               // đưa chốt về đúng chỗ
    return i + 1;
}

// ---------------------------------------------------------------------------
// 1) QuickSort, chốt là phần tử cuối
// ---------------------------------------------------------------------------
void quickSortChotCuoi(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);
    if (IF(dau < cuoi)) {                        // đoạn còn từ 2 phần tử trở lên
        int p = phanHoachLomuto(a, dau, cuoi); WATCH(p); STEP;
        quickSortChotCuoi(a, dau, p - 1);    // sắp bên trái chốt
        quickSortChotCuoi(a, p + 1, cuoi);   // sắp bên phải chốt
    }
}

// ---------------------------------------------------------------------------
// 2) QuickSort, chốt ngẫu nhiên
// ---------------------------------------------------------------------------
void quickSortNgauNhien(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);
    if (IF(dau < cuoi)) {
        SWAP(a, ngauNhien(dau, cuoi), cuoi);   // đưa chốt ngẫu nhiên về cuối
        int p = phanHoachLomuto(a, dau, cuoi); WATCH(p); STEP;
        quickSortNgauNhien(a, dau, p - 1);
        quickSortNgauNhien(a, p + 1, cuoi);
    }
}

// ---------------------------------------------------------------------------
// 3) QuickSort, chốt median-of-three: trung vị của a[dau], a[giua], a[cuoi]
// ---------------------------------------------------------------------------
void chonTrungVi3(vector<int>& a, int dau, int cuoi) {
    int giua = (dau + cuoi) / 2; WATCH(dau, giua, cuoi); STEP;
    if (CMP(a[giua] < a[dau])) SWAP(a, giua, dau);
    if (CMP(a[cuoi] < a[dau])) SWAP(a, cuoi, dau);     // a[dau] là số nhỏ nhất
    if (CMP(a[giua] < a[cuoi])) SWAP(a, giua, cuoi);   // trung vị về cuối làm chốt
}

void quickSortTrungVi3(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);
    if (IF(dau < cuoi)) {
        chonTrungVi3(a, dau, cuoi);
        int p = phanHoachLomuto(a, dau, cuoi); WATCH(p); STEP;
        quickSortTrungVi3(a, dau, p - 1);
        quickSortTrungVi3(a, p + 1, cuoi);
    }
}

// ---------------------------------------------------------------------------
// 4) QuickSort, phân hoạch Hoare: chốt ở giữa, hai con trỏ đi từ hai đầu
// Xong: mọi số trong a[dau..j] <= mọi số trong a[j+1..cuoi]
// ---------------------------------------------------------------------------
int phanHoachHoare(vector<int>& a, int dau, int cuoi) {
    int chot = a[(dau + cuoi) / 2];
    int i = dau - 1, j = cuoi + 1; WATCH(chot, i, j); STEP;
    while (true) {
        do { i++; } while (CMP(a[i] < chot));     // tìm số >= chốt từ bên trái
        do { j--; } while (CMP(a[j] > chot));     // tìm số <= chốt từ bên phải
        if (IF(i >= j)) return j;                // hai con trỏ gặp nhau: dừng
        SWAP(a, i, j);
    }
}

void quickSortHoare(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);
    if (IF(dau < cuoi)) {
        int p = phanHoachHoare(a, dau, cuoi); WATCH(p); STEP;
        quickSortHoare(a, dau, p);           // chú ý: p, KHÔNG phải p - 1
        quickSortHoare(a, p + 1, cuoi);
    }
}

// ---------------------------------------------------------------------------
// 5) QuickSort phân hoạch 3 nhánh, chốt ngẫu nhiên
// Chia thành: [dau..trai-1] < chốt | [trai..phai] = chốt | [phai+1..cuoi] > chốt
// ---------------------------------------------------------------------------
void quickSort3Nhanh(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);
    if (IF(dau < cuoi)) {
        int chot = a[ngauNhien(dau, cuoi)];
        int trai = dau, i = dau, phai = cuoi; WATCH(chot, trai, i, phai); STEP;
        while (i <= phai) {
            if (CMP(a[i] < chot))      { SWAP(a, trai, i); trai++; i++; }
            else if (CMP(a[i] > chot)) { SWAP(a, i, phai); phai--; }   // giữ nguyên i
            else                  { i++; STEP; }
        }
        quickSort3Nhanh(a, dau, trai - 1);   // phần bằng chốt không sắp lại
        quickSort3Nhanh(a, phai + 1, cuoi);
    }
}

// ---------------------------------------------------------------------------
// 6) MergeSort trên đoạn a[dau..cuoi-1] (cuoi không tính), dùng mảng phụ
// ---------------------------------------------------------------------------
vector<int> mangPhu;                         // mảng phụ để trộn

// Trộn 2 đoạn đã sắp a[dau..giua-1] và a[giua..cuoi-1]
void tronHaiDoan(vector<int>& a, int dau, int giua, int cuoi) {
    int i = dau, j = giua, k = dau; WATCH(giua, i, j, k); STEP;
    while (i < giua && j < cuoi) {
        if (CMP(a[j] < a[i])) { PUT(mangPhu, k, a[j]); j++; }
        else             { PUT(mangPhu, k, a[i]); i++; }   // bằng nhau lấy bên trái: ổn định
        k++;
    }
    while (i < giua) { PUT(mangPhu, k, a[i]); i++; k++; }
    while (j < cuoi) { PUT(mangPhu, k, a[j]); j++; k++; }
    for (k = dau; k < cuoi; k++) PUT(a, k, mangPhu[k]);
}

void mergeSort(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi - 1);
    if (IF(cuoi - dau >= 2)) {                   // đoạn còn từ 2 phần tử trở lên
        int giua = (dau + cuoi) / 2; WATCH(giua); STEP;
        mergeSort(a, dau, giua);
        mergeSort(a, giua, cuoi);
        tronHaiDoan(a, dau, giua, cuoi);
    }
}

// ---------------------------------------------------------------------------
// 7) HeapSort
// ---------------------------------------------------------------------------
// Vun đống: đẩy a[i] xuống cho tới khi cha lớn hơn hai con (heap có n phần tử)
void vunDong(vector<int>& a, int n, int i) {
    while (true) {
        int conTrai = 2 * i + 1;
        int conPhai = 2 * i + 2;
        int lonNhat = i; WATCH(n, i, conTrai, conPhai, lonNhat); STEP;
        if (conTrai < n && CMP(a[conTrai] > a[lonNhat])) lonNhat = conTrai;
        if (conPhai < n && CMP(a[conPhai] > a[lonNhat])) lonNhat = conPhai;
        if (IF(lonNhat == i)) return;            // cha đã lớn nhất: xong
        SWAP(a, i, lonNhat);
        i = lonNhat;                         // đi xuống nút con
    }
}

void heapSort(vector<int>& a) {
    int n = a.size(); CALL(0, n - 1);
    for (int i = n / 2 - 1; i >= 0; i--) vunDong(a, n, i);   // tạo max-heap
    for (int cuoi = n - 1; cuoi > 0; cuoi--) {
        SWAP(a, 0, cuoi);               // số lớn nhất về cuối
        vunDong(a, cuoi, 0);                 // vun lại phần còn lại
    }
}

// ---------------------------------------------------------------------------
// Sắp cả mảng (chương trình chạy thử và chương trình đo gọi các hàm này)
// ---------------------------------------------------------------------------
void sapChotCuoi(vector<int>& a)  { quickSortChotCuoi(a, 0, a.size() - 1); }
void sapNgauNhien(vector<int>& a) { quickSortNgauNhien(a, 0, a.size() - 1); }
void sapTrungVi3(vector<int>& a)  { quickSortTrungVi3(a, 0, a.size() - 1); }
void sapHoare(vector<int>& a)     { quickSortHoare(a, 0, a.size() - 1); }
void sap3Nhanh(vector<int>& a)    { quickSort3Nhanh(a, 0, a.size() - 1); }
void sapMerge(vector<int>& a) {
    mangPhu.assign(a.size(), 0);             // mảng phụ gồm n số 0
    mergeSort(a, 0, a.size());
}
void sapHeap(vector<int>& a)      { heapSort(a); }
