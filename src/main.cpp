// ============================================================================
// main.cpp — Chương trình chính của Đề 5
// Đọc các trường hợp có sẵn trong thư mục input/, chạy tất cả thuật toán,
// ghi kết quả ra thư mục output/. Không nhập gì từ bàn phím.
// Chạy: nhấp đúp build.bat, hoặc mở bằng Visual Studio rồi bấm Run.
// ============================================================================
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include "sap_xep.hpp"
#include "leetcode.hpp"
#include "de_quy_co_nho.hpp"
using namespace std;

string thuMucDuAn = "";      // đường dẫn tới thư mục dự án (nơi có input/ và output/)
bool coLoi = false;          // file input có dòng sai định dạng
int tongDung = 0, tongSo = 0;

// ------------------------------------------------------------ đọc file input
// Tìm thư mục dự án: thư mục hiện tại hoặc các thư mục cha (khi chạy bằng Visual Studio)
bool timThuMucDuAn() {
    string thu[5] = {"", "../", "../../", "../../../", "../../../../"};
    for (int i = 0; i < 5; i++) {
        ifstream f(thu[i] + "input/sap_xep.txt");
        if (f) {
            thuMucDuAn = thu[i];
            return true;
        }
    }
    return false;
}

// Bỏ khoảng trắng ở hai đầu chuỗi
string catKhoangTrang(string s) {
    int dau = 0, cuoi = s.size() - 1;
    while (dau <= cuoi && (s[dau] == ' ' || s[dau] == '\t' || s[dau] == '\r')) dau++;
    while (cuoi >= dau && (s[cuoi] == ' ' || s[cuoi] == '\t' || s[cuoi] == '\r')) cuoi--;
    return s.substr(dau, cuoi - dau + 1);
}

void baoLoi(string tenFile, int soDong, string lyDo) {
    cout << "Lỗi ở " << tenFile << " dòng " << soDong << ": " << lyDo << endl;
    coLoi = true;
}

// Một trường hợp = một dòng "mã | tên | dữ liệu ..." trong file input
struct TruongHop {
    int soDong;
    vector<string> cot;      // cot[0] = mã, cot[1] = tên, cot[2..] = dữ liệu
};

// Đọc file, bỏ dòng trống và dòng chú thích (#), tách mỗi dòng theo dấu |
vector<TruongHop> docFile(string tenFile, int soCot) {
    vector<TruongHop> ds;
    ifstream f(thuMucDuAn + tenFile);
    if (!f) {
        baoLoi(tenFile, 0, "không mở được file");
        return ds;
    }
    string dong;
    int soDong = 0;
    while (getline(f, dong)) {
        soDong++;
        if (soDong == 1 && dong.size() >= 3 && dong.substr(0, 3) == "\xEF\xBB\xBF")
            dong = dong.substr(3);                       // bỏ dấu BOM đầu file UTF-8
        dong = catKhoangTrang(dong);
        if (dong == "" || dong[0] == '#') continue;
        TruongHop t;
        t.soDong = soDong;
        string phan = "";
        for (int i = 0; i < (int)dong.size(); i++) {
            if (dong[i] == '|') {
                t.cot.push_back(catKhoangTrang(phan));
                phan = "";
            } else {
                phan += dong[i];
            }
        }
        t.cot.push_back(catKhoangTrang(phan));
        if ((int)t.cot.size() != soCot) {
            baoLoi(tenFile, soDong, "cần " + to_string(soCot) + " cột, đang có " + to_string(t.cot.size()));
            continue;
        }
        ds.push_back(t);
    }
    return ds;
}

// Đọc dãy số nguyên cách nhau bằng dấu cách
bool docDaySo(string s, vector<int>& v) {
    stringstream ss(s);
    long long x;
    while (ss >> x) {
        if (x < -2147483648LL || x > 2147483647LL) return false;
        v.push_back((int)x);
    }
    return ss.eof();
}

bool docSoNguyen(string s, int& x) {
    stringstream ss(s);
    ss >> x;
    return !ss.fail() && ss.eof();
}

bool docSoThuc(string s, double& x) {
    stringstream ss(s);
    ss >> x;
    return !ss.fail() && ss.eof();
}

// ------------------------------------------------------------ in kết quả
string inDay(vector<int> v) {
    if (v.size() == 0) return "(rỗng)";
    string s = "";
    int n = v.size();
    for (int i = 0; i < n; i++) {
        if (n > 20 && i == 10) {                         // mảng dài: chỉ in 10 số đầu và 10 số cuối
            s += "... ";
            i = n - 10;
        }
        s += to_string(v[i]) + " ";
    }
    if (n > 20) s += "  (n = " + to_string(n) + ")";
    return s;
}

string inSoThuc(double x) {
    ostringstream o;
    o << setprecision(12) << x;
    return o.str();
}

void ghiTruongHop(ofstream& f, TruongHop t, string dauVao, string dauRa, string dapAn, bool dung, int& soDung) {
    f << "------------------------------------------------------------------------\n";
    f << "Trường hợp: " << t.cot[1] << "  [" << t.cot[0] << "]\n";
    f << "Đầu vào : " << dauVao << "\n";
    f << "Đầu ra  : " << dauRa << "\n";
    f << "Đáp án  : " << dapAn << "\n";
    if (dung) f << "Kết luận: ĐÚNG\n";
    else      f << "Kết luận: SAI\n";
    if (dung) soDung++;
}

// In một dòng tổng kết ra màn hình và ghi vào file tổng hợp
void tongKet(ofstream& tongHop, string tieuDe, string tenFile, int soDung, int soCa) {
    cout << tieuDe << ": " << soDung << "/" << soCa << " đúng  ->  output/" << tenFile << ".txt\n";
    tongHop << tieuDe << ": " << soDung << "/" << soCa << " trường hợp đúng  (output/" << tenFile << ".txt)\n";
    tongDung += soDung;
    tongSo += soCa;
}

// Đáp án mẫu: sắp xếp chèn (đơn giản, chắc chắn đúng) để so với kết quả thuật toán
vector<int> sapXepChen(vector<int> v) {
    for (int i = 1; i < (int)v.size(); i++) {
        int x = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > x) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = x;
    }
    return v;
}

bool gan(double a, double b) {                            // a gần bằng b (sai số làm tròn)
    double hieu = a - b;
    if (hieu < 0) hieu = -hieu;
    double doLon = b;
    if (doLon < 0) doLon = -doLon;
    return a == b || hieu <= 1e-9 * doLon;
}

// ------------------------------------------------------------ chạy thuật toán
string tieuDeSapXep[8] = {
    "QuickSort — chốt cố định (Lomuto)", "QuickSort — chốt ngẫu nhiên (Lomuto)",
    "QuickSort — chốt median-of-three (Lomuto)", "QuickSort — phân hoạch Hoare",
    "QuickSort — phân hoạch 3 nhánh", "MergeSort", "HeapSort", "LeetCode 912 — Sort an Array"};
string fileSapXep[8] = {
    "01_QuickSort_chot_co_dinh", "02_QuickSort_chot_ngau_nhien", "03_QuickSort_median_of_3",
    "04_QuickSort_Hoare", "05_QuickSort_3_nhanh", "06_MergeSort", "07_HeapSort", "08_LeetCode_912"};

void chaySapXep(int so, vector<int>& a) {
    hatGiong = 202605;                                    // cùng hạt giống: chạy lại ra y hệt
    if (so == 0) sapChotCuoi(a);
    else if (so == 1) sapNgauNhien(a);
    else if (so == 2) sapTrungVi3(a);
    else if (so == 3) sapHoare(a);
    else if (so == 4) sap3Nhanh(a);
    else if (so == 5) sapMerge(a);
    else if (so == 6) sapHeap(a);
    else {
        Solution912 s;
        s.sortArray(a);
    }
}

int main() {
    system("chcp 65001 > nul");                   // để cửa sổ đen hiện đúng tiếng Việt (Windows)
    if (!timThuMucDuAn()) {
        cout << "Không tìm thấy thư mục input/. Hãy chạy bằng build.bat trong thư mục dự án." << endl;
        return 1;
    }
    string bom = "\xEF\xBB\xBF";                          // để Notepad nhận đúng tiếng Việt
    ofstream tongHop(thuMucDuAn + "output/00_TONG_HOP.txt");
    if (!tongHop) {
        cout << "Không ghi được vào thư mục output/. Hãy tạo thư mục output (nằm cạnh input) rồi chạy lại.\n";
        return 1;
    }
    tongHop << bom << "TỔNG HỢP KẾT QUẢ CHẠY TẤT CẢ TRƯỜNG HỢP — Đề 5 QuickSort\n\n";

    // ---- 1) 7 thuật toán sắp xếp và LeetCode 912: input/sap_xep.txt ----
    vector<TruongHop> dsSapXep = docFile("input/sap_xep.txt", 3);
    for (int so = 0; so < 8; so++) {
        ofstream f(thuMucDuAn + "output/" + fileSapXep[so] + ".txt");
        f << bom << tieuDeSapXep[so] << "\n";
        int soDung = 0, soCa = 0;
        for (TruongHop t : dsSapXep) {
            vector<int> a;
            if (!docDaySo(t.cot[2], a)) {
                if (so == 0) baoLoi("input/sap_xep.txt", t.soDong, "dãy số không hợp lệ");
                continue;
            }
            vector<int> dapAn = sapXepChen(a);
            string dauVao = inDay(a);
            chaySapXep(so, a);
            ghiTruongHop(f, t, dauVao, inDay(a), inDay(dapAn), a == dapAn, soDung);
            soCa++;
        }
        tongKet(tongHop, tieuDeSapXep[so], fileSapXep[so], soDung, soCa);
    }

    // ---- 2) LeetCode 215: phần tử lớn thứ k ----
    {
        ofstream f(thuMucDuAn + "output/09_LeetCode_215.txt");
        f << bom << "LeetCode 215 — Phần tử lớn thứ k\n";
        int soDung = 0, soCa = 0;
        for (TruongHop t : docFile("input/lc215.txt", 4)) {
            int k;
            vector<int> a;
            if (!docSoNguyen(t.cot[2], k) || !docDaySo(t.cot[3], a) || k < 1 || k > (int)a.size()) {
                baoLoi("input/lc215.txt", t.soDong, "cần k là số nguyên trong 1..n và một dãy số");
                continue;
            }
            vector<int> tang = sapXepChen(a);
            int dapAn = tang[tang.size() - k];
            string dauVao = inDay(a) + " ; k = " + to_string(k);
            Solution215 s;
            int ketQua = s.findKthLargest(a, k);
            ghiTruongHop(f, t, dauVao, to_string(ketQua), to_string(dapAn), ketQua == dapAn, soDung);
            soCa++;
        }
        tongKet(tongHop, "LeetCode 215 — Phần tử lớn thứ k", "09_LeetCode_215", soDung, soCa);
    }

    // ---- 3) LeetCode 75: sắp xếp 3 màu ----
    {
        ofstream f(thuMucDuAn + "output/10_LeetCode_75.txt");
        f << bom << "LeetCode 75 — Sort Colors\n";
        int soDung = 0, soCa = 0;
        for (TruongHop t : docFile("input/lc75.txt", 3)) {
            vector<int> a;
            bool hopLe = docDaySo(t.cot[2], a);
            for (int i = 0; i < (int)a.size(); i++)
                if (a[i] < 0 || a[i] > 2) hopLe = false;
            if (!hopLe) {
                baoLoi("input/lc75.txt", t.soDong, "LeetCode 75 chỉ nhận số 0, 1, 2");
                continue;
            }
            vector<int> dapAn = sapXepChen(a);
            string dauVao = inDay(a);
            Solution75 s;
            s.sortColors(a);
            ghiTruongHop(f, t, dauVao, inDay(a), inDay(dapAn), a == dapAn, soDung);
            soCa++;
        }
        tongKet(tongHop, "LeetCode 75 — Sort Colors", "10_LeetCode_75", soDung, soCa);
    }

    // ---- 4) LeetCode 50: tính x^n ----
    {
        ofstream f(thuMucDuAn + "output/11_LeetCode_50.txt");
        f << bom << "LeetCode 50 — Pow(x, n)\n";
        int soDung = 0, soCa = 0;
        for (TruongHop t : docFile("input/lc50.txt", 5)) {
            double x, dapAn;
            int n;
            if (!docSoThuc(t.cot[2], x) || !docSoNguyen(t.cot[3], n) || !docSoThuc(t.cot[4], dapAn)) {
                baoLoi("input/lc50.txt", t.soDong, "cần x (số thực), n (số nguyên), đáp án");
                continue;
            }
            Solution50 s;
            double ketQua = s.myPow(x, n);
            ghiTruongHop(f, t, "x = " + inSoThuc(x) + " ; n = " + to_string(n), inSoThuc(ketQua),
                         inSoThuc(dapAn), gan(ketQua, dapAn), soDung);
            soCa++;
        }
        tongKet(tongHop, "LeetCode 50 — Pow(x, n)", "11_LeetCode_50", soDung, soCa);
    }

    // ---- 5) Fibonacci: đệ quy thường, đệ quy có nhớ, quy hoạch động ----
    string tieuDeFib[3] = {"Fibonacci — đệ quy thuần (không nhớ)", "Fibonacci — đệ quy có nhớ",
                           "Fibonacci — quy hoạch động"};
    string fileFib[3] = {"12_Fibonacci_de_quy_thuan", "13_Fibonacci_de_quy_co_nho", "14_Fibonacci_quy_hoach_dong"};
    vector<TruongHop> dsFib = docFile("input/fibonacci.txt", 4);
    for (int cach = 0; cach < 3; cach++) {
        ofstream f(thuMucDuAn + "output/" + fileFib[cach] + ".txt");
        f << bom << tieuDeFib[cach] << "\n";
        int soDung = 0, soCa = 0;
        for (TruongHop t : dsFib) {
            int n, dapAn;
            if (!docSoNguyen(t.cot[2], n) || !docSoNguyen(t.cot[3], dapAn) || n < 0 || n > 46) {
                if (cach == 0) baoLoi("input/fibonacci.txt", t.soDong, "cần n trong 0..46 và đáp án");
                continue;
            }
            if (cach == 0 && n > 30) continue;            // đệ quy thường quá chậm khi n > 30
            vector<int> bang(n + 1, -1);                  // bảng nhớ, -1 = chưa tính
            soLanGoi = 0;
            int ketQua;
            if (cach == 0) ketQua = fibDeQuy(n);
            else if (cach == 1) ketQua = fibCoNho(n, bang);
            else ketQua = fibQuyHoach(n, bang);
            ghiTruongHop(f, t, "n = " + to_string(n), to_string(ketQua), to_string(dapAn), ketQua == dapAn, soDung);
            f << "Số lần gọi hàm: " << soLanGoi << "\n";
            soCa++;
        }
        tongKet(tongHop, tieuDeFib[cach], fileFib[cach], soDung, soCa);
    }

    // ---- 6) Lũy thừa x^n: gọi lại bài con 2 lần, và nhớ bài con ----
    string tieuDeMu[2] = {"Lũy thừa — gọi lại bài con 2 lần (chậm)", "Lũy thừa — nhớ bài con (nhanh)"};
    string fileMu[2] = {"15_Luy_thua_goi_lai_2_lan", "16_Luy_thua_nho_bai_con"};
    vector<TruongHop> dsMu = docFile("input/luy_thua.txt", 5);
    for (int cach = 0; cach < 2; cach++) {
        ofstream f(thuMucDuAn + "output/" + fileMu[cach] + ".txt");
        f << bom << tieuDeMu[cach] << "\n";
        int soDung = 0, soCa = 0;
        for (TruongHop t : dsMu) {
            double x, dapAn;
            int n;
            if (!docSoThuc(t.cot[2], x) || !docSoNguyen(t.cot[3], n) || !docSoThuc(t.cot[4], dapAn) || n < 0) {
                if (cach == 0) baoLoi("input/luy_thua.txt", t.soDong, "cần x, n >= 0 và đáp án");
                continue;
            }
            double ketQua;
            soLanGoi = 0;
            if (cach == 0) ketQua = luyThuaCham(x, n);
            else ketQua = luyThuaNhanh(x, n);
            ghiTruongHop(f, t, "x = " + inSoThuc(x) + " ; n = " + to_string(n), inSoThuc(ketQua),
                         inSoThuc(dapAn), gan(ketQua, dapAn), soDung);
            f << "Số lần gọi hàm: " << soLanGoi << "\n";
            soCa++;
        }
        tongKet(tongHop, tieuDeMu[cach], fileMu[cach], soDung, soCa);
    }

    tongHop << "\nTỔNG: " << tongDung << "/" << tongSo << " trường hợp ĐÚNG\n";
    cout << "\nTỔNG: " << tongDung << "/" << tongSo << " trường hợp ĐÚNG. Xem output/00_TONG_HOP.txt\n";
    if (coLoi) {
        cout << "Có dòng sai định dạng trong input/ (xem thông báo lỗi ở trên)." << endl;
        return 1;
    }
    if (tongDung != tongSo) return 1;
    return 0;
}
