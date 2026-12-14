"""Sinh src/ghi_buoc/*.hpp từ code thuần src/*.hpp (giữ đúng số dòng).

Chạy:  python src/ghi_buoc/tao_ban_ghi.py   rồi   python src/ghi_buoc/kiem_tra_khop.py
Chỉ cần chạy lại khi sửa code thuần trong src/ (sửa xong vẫn phải còn đúng các mẫu bên dưới)."""
import re
import sys
from pathlib import Path

SRC = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent.parent

HEAD = [
    "// ghi_buoc/{f} — BẢN GHI TỪNG BƯỚC của src/{f}, chỉ dùng cho giao diện web",
    "// và cho phần đếm phép toán. Giống code thuần TỪNG DÒNG, chỉ gắn thêm lệnh ghi:",
    "//   CMP(x), IF(x) = x;  SWAP(a, i, j) = hoanVi(a[i], a[j]);  PUT(a, k, v) = a[k] = v",
    "//   CALL, WATCH, STEP: ghi lời gọi hàm, giá trị biến, dòng vừa chạy (xem trace.hpp)",
]


def build(name, head_lines, include_line, edits, all_edits=()):
    plain = (SRC / name).read_text(encoding="utf-8")
    lines = plain.split("\n")
    for k, no in enumerate(head_lines):          # thay các dòng chú thích đầu file
        assert lines[no - 1].lstrip().startswith("//"), (name, no)
        lines[no - 1] = HEAD[k].format(f=name) if k < len(HEAD) else "//"
    assert lines[include_line - 1].lstrip().startswith("//"), (name, include_line)
    lines[include_line - 1] = '#include "trace.hpp"'
    s = "\n".join(lines)
    s = re.sub(r"hoanVi\((\w+)\[(.*?)\], \1\[(.*?)\]\)", r"SWAP(\1, \2, \3)", s)
    for old, new in all_edits:
        assert old in s, (name, old)
        s = s.replace(old, new)
    for old, new in edits:
        assert s.count(old) == 1, (name, old, s.count(old))
        s = s.replace(old, new)
    out = SRC / "ghi_buoc" / name
    out.parent.mkdir(exist_ok=True)
    out.write_text(s, encoding="utf-8", newline="\n")
    print("đã sinh", out)


build("sap_xep.hpp", [2, 3, 4, 5], 6, [
    ("    int i = dau - 1;", "    int i = dau - 1; WATCH(chot, i); STEP;"),
    ("        if (a[j] <= chot) {", "        WATCH(j); if (CMP(a[j] <= chot)) {"),
    ("void quickSortChotCuoi(vector<int>& a, int dau, int cuoi) {", "void quickSortChotCuoi(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);"),
    ("void quickSortNgauNhien(vector<int>& a, int dau, int cuoi) {", "void quickSortNgauNhien(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);"),
    ("void quickSortTrungVi3(vector<int>& a, int dau, int cuoi) {", "void quickSortTrungVi3(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);"),
    ("void quickSortHoare(vector<int>& a, int dau, int cuoi) {", "void quickSortHoare(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);"),
    ("void quickSort3Nhanh(vector<int>& a, int dau, int cuoi) {", "void quickSort3Nhanh(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);"),
    ("void mergeSort(vector<int>& a, int dau, int cuoi) {", "void mergeSort(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi - 1);"),
    ("int p = phanHoachHoare(a, dau, cuoi);", "int p = phanHoachHoare(a, dau, cuoi); WATCH(p); STEP;"),
    ("    int giua = (dau + cuoi) / 2;\n    if (a[giua] < a[dau]) SWAP",
     "    int giua = (dau + cuoi) / 2; WATCH(dau, giua, cuoi); STEP;\n    if (CMP(a[giua] < a[dau])) SWAP"),
    ("    if (a[cuoi] < a[dau]) SWAP", "    if (CMP(a[cuoi] < a[dau])) SWAP"),
    ("    if (a[giua] < a[cuoi]) SWAP", "    if (CMP(a[giua] < a[cuoi])) SWAP"),
    ("    int i = dau - 1, j = cuoi + 1;", "    int i = dau - 1, j = cuoi + 1; WATCH(chot, i, j); STEP;"),
    ("while (a[i] < chot);", "while (CMP(a[i] < chot));"),
    ("while (a[j] > chot);", "while (CMP(a[j] > chot));"),
    ("if (i >= j) return j;", "if (IF(i >= j)) return j;"),
    ("int trai = dau, i = dau, phai = cuoi;", "int trai = dau, i = dau, phai = cuoi; WATCH(chot, trai, i, phai); STEP;"),
    ("if (a[i] < chot)      {", "if (CMP(a[i] < chot))      {"),
    ("else if (a[i] > chot) {", "else if (CMP(a[i] > chot)) {"),
    ("else                  { i++; }", "else                  { i++; STEP; }"),
    ("int i = dau, j = giua, k = dau;", "int i = dau, j = giua, k = dau; WATCH(giua, i, j, k); STEP;"),
    ("if (a[j] < a[i]) { mangPhu[k] = a[j]; j++; }", "if (CMP(a[j] < a[i])) { PUT(mangPhu, k, a[j]); j++; }"),
    ("else             { mangPhu[k] = a[i]; i++; }", "else             { PUT(mangPhu, k, a[i]); i++; }"),
    ("while (i < giua) { mangPhu[k] = a[i]; i++; k++; }", "while (i < giua) { PUT(mangPhu, k, a[i]); i++; k++; }"),
    ("while (j < cuoi) { mangPhu[k] = a[j]; j++; k++; }", "while (j < cuoi) { PUT(mangPhu, k, a[j]); j++; k++; }"),
    ("k++) a[k] = mangPhu[k];", "k++) PUT(a, k, mangPhu[k]);"),
    ("if (cuoi - dau >= 2) {", "if (IF(cuoi - dau >= 2)) {"),
    ("        int giua = (dau + cuoi) / 2;\n        mergeSort", "        int giua = (dau + cuoi) / 2; WATCH(giua); STEP;\n        mergeSort"),
    ("int lonNhat = i;", "int lonNhat = i; WATCH(n, i, conTrai, conPhai, lonNhat); STEP;"),
    ("if (conTrai < n && a[conTrai] > a[lonNhat])", "if (conTrai < n && CMP(a[conTrai] > a[lonNhat]))"),
    ("if (conPhai < n && a[conPhai] > a[lonNhat])", "if (conPhai < n && CMP(a[conPhai] > a[lonNhat]))"),
    ("if (lonNhat == i) return;", "if (IF(lonNhat == i)) return;"),
    ("    int n = a.size();\n    for", "    int n = a.size(); CALL(0, n - 1);\n    for"),
], all_edits=[
    ("if (dau < cuoi) {", "if (IF(dau < cuoi)) {"),
    ("int p = phanHoachLomuto(a, dau, cuoi);", "int p = phanHoachLomuto(a, dau, cuoi); WATCH(p); STEP;"),
])

build("leetcode.hpp", [2, 3], 4, [
    ("void quickSort(vector<int>& a, int dau, int cuoi) {", "void quickSort(vector<int>& a, int dau, int cuoi) { CALL(dau, cuoi);"),
    ("while (dau < cuoi) {", "while (IF(dau < cuoi)) { WATCH(dau, cuoi);"),
    ("if (a[i] < chot)      {", "if (CMP(a[i] < chot))      {"),
    ("else if (a[i] > chot) {", "else if (CMP(a[i] > chot)) {"),
    ("else                  { i++; }", "else                  { i++; STEP; }"),
    ("if (trai - dau < cuoi - phai) {", "if (IF(trai - dau < cuoi - phai)) {"),
    ("dau = phai + 1; }", "dau = phai + 1; STEP; }"),
    ("cuoi = trai - 1; }", "cuoi = trai - 1; STEP; }"),
    ("int findKthLargest(vector<int>& nums, int k) {", "int findKthLargest(vector<int>& nums, int k) { CALL(0, (int)nums.size() - 1);"),
    ("int viTri = nums.size() - k;", "int viTri = nums.size() - k; WATCH(k, viTri, dau, cuoi); STEP;"),
    ("if (nums[i] < chot)      {", "if (CMP(nums[i] < chot))      {"),
    ("else if (nums[i] > chot) {", "else if (CMP(nums[i] > chot)) {"),
    ("else                     { i++; }", "else                     { i++; STEP; }"),
    ("if (viTri < trai)      cuoi", "if (IF(viTri < trai))      cuoi"),
    ("else if (viTri > phai) dau", "else if (IF(viTri > phai)) dau"),
    ("void sortColors(vector<int>& nums) {", "void sortColors(vector<int>& nums) { CALL(0, (int)nums.size() - 1);"),
    ("int dau = 0, i = 0, cuoi = nums.size() - 1;", "int dau = 0, i = 0, cuoi = nums.size() - 1; WATCH(dau, i, cuoi); STEP;"),
    ("if (nums[i] == 0)      {", "if (CMP(nums[i] == 0))      {"),
    ("else if (nums[i] == 2) {", "else if (CMP(nums[i] == 2)) {"),
    ("else                   { i++; }", "else                   { i++; STEP; }"),
    ("double myPow(double x, int n) {", "double myPow(double x, int n) { CALLN();"),
    ("double kq = 1;", "double kq = 1; WATCH(x, soMu, kq); STEP;"),
    ("if (soMu < 0) { x = 1 / x; soMu = -soMu; }", "if (IF(soMu < 0)) { x = 1 / x; soMu = -soMu; STEP; }"),
    ("while (soMu > 0) {", "while (IF(soMu > 0)) {"),
    ("if (soMu % 2 == 1) kq", "if (IF(soMu % 2 == 1)) kq"),
    ("soMu = soMu / 2;", "soMu = soMu / 2; STEP;"),
], all_edits=[
    ("int trai = dau, i = dau, phai = cuoi;", "int trai = dau, i = dau, phai = cuoi; WATCH(chot, trai, i, phai); STEP;"),
])

build("de_quy_co_nho.hpp", [2, 3, 4, 5], 6, [
    ("int fibDeQuy(int n) {", "int fibDeQuy(int n) { CALL1(n);"),
    ("int kq = a + b;", "int kq = a + b; WATCH(n, kq); STEP;"),
    ("int fibCoNho(int n, vector<int>& nho) {", "int fibCoNho(int n, vector<int>& nho) { CALL1(n);"),
    ("if (nho[n] != -1)", "if (IF(nho[n] != -1))"),
    ("nho[n] = a + b;", "PUT(nho, n, a + b);"),
    ("int fibQuyHoach(int n, vector<int>& bang) {", "int fibQuyHoach(int n, vector<int>& bang) { CALL1(n);"),
    ("bang[0] = 0;", "PUT(bang, 0, 0);"),
    ("bang[1] = 1;", "PUT(bang, 1, 1);"),
    ("        bang[i] = bang[i - 1] + bang[i - 2];", "        WATCH(i); PUT(bang, i, bang[i - 1] + bang[i - 2]);"),
    ("double luyThuaCham(double x, int n) {", "double luyThuaCham(double x, int n) { CALL1(n);"),
    ("double luyThuaNhanh(double x, int n) {", "double luyThuaNhanh(double x, int n) { CALL1(n);"),
    ("kq = kq * x;\n    return kq;\n}\n\n// 5)", "kq = kq * x;\n    WATCH(x, n, kq); STEP; return kq;\n}\n\n// 5)"),
    ("kq = kq * x;\n    return kq;\n}\n", "kq = kq * x;\n    WATCH(x, n, nua, kq); STEP; return kq;\n}\n"),
], all_edits=[
    ("if (n <= 1) return n;", "if (IF(n <= 1)) return n;"),
    ("if (n == 0) return 1;", "if (IF(n == 0)) return 1;"),
    ("if (n % 2 == 1) kq", "if (IF(n % 2 == 1)) kq"),
])
