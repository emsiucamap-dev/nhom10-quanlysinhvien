#define _HAS_STD_BYTE 0
#define NOMINMAX

#include "QuanLySinhVien.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <conio.h>
#include <windows.h>
#include <iomanip>
#include <sstream>
#include <regex>
#include <map>
#include <algorithm>
#include <limits>
#include <cmath>

string trim(string s) {
    while (!s.empty() && isspace((unsigned char)s.front()))
        s.erase(s.begin());
    while (!s.empty() && isspace((unsigned char)s.back()))
        s.pop_back();
    s.erase(remove(s.begin(), s.end(), '\1'), s.end());

    return s;
}



/* =========================================================
   UI helpers
========================================================= */
void QuanLySinhVien::gotoxy(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void QuanLySinhVien::setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)color);
}

void QuanLySinhVien::clearScreen() {
    system("cls");

    // reset mau nen ve den
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 0);
}


void QuanLySinhVien::drawBox(int x, int y, int width, int height) {
    gotoxy(x, y);
    cout << "+";
    for (int i = 1; i < width; i++) cout << "-";
    cout << "+";

    for (int i = 1; i < height; i++) {
        gotoxy(x, y + i);
        cout << "|";
        gotoxy(x + width, y + i);
        cout << "|";
    }

    gotoxy(x, y + height);
    cout << "+";
    for (int i = 1; i < width; i++) cout << "-";
    cout << "+";
}

void QuanLySinhVien::showCursor(bool show) {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = show;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

/* =========================================================
   Constructor
========================================================= */
QuanLySinhVien::QuanLySinhVien() : tenFile("sinhvien.txt"), currentPage(0), itemsPerPage(10) {}

/* =========================================================
   Menu
========================================================= */
int QuanLySinhVien::showMainMenu() {
    vector<string> options = {
        "1. QUAN LY DANH SACH SINH VIEN",
        "2. TIM KIEM THEO TUAN TU",
        "3. TIM KIEM TONG HOP",
        "4. THONG KE",
        "5. THOAT"
    };
    return showSubMenu(options, "CHUONG TRINH QUAN LY SINH VIEN");
}

int QuanLySinhVien::showSubMenu(vector<string> options, string title) {
    clearScreen();
    showCursor(false);

    // ===== TÍNH KÍCH THƯỚC =====
    size_t maxWidth = title.length();
    for (const string& opt : options)
        if (opt.length() > maxWidth) maxWidth = opt.length();

    int boxWidth = (int)maxWidth + 8;
    int boxX = (80 - boxWidth) / 2;

    int titleY = 2;
    int menuStartY = 7;               // DÒNG BẮT ĐẦU MENU
    int boxY = menuStartY - 1;         // VIỀN TRÊN
    int boxHeight = (int)options.size() + 1; // MENU + 2 VIỀN

    // ===== IN TIÊU ĐỀ =====
    gotoxy((80 - (int)title.length()) / 2, titleY);
    setColor(14);
    cout << title;

    // ===== VẼ KHUNG =====
    drawBox(boxX, boxY, boxWidth, boxHeight);

    // ===== HƯỚNG DẪN =====
    string instruction = "Dung phim mui ten de di chuyen, Enter de chon, ESC de thoat";
    gotoxy((80 - (int)instruction.length()) / 2, 22);
    setColor(14);
    cout << instruction;

    int selected = 0;

    // ===== VÒNG LẶP MENU =====
    while (true) {
        for (size_t i = 0; i < options.size(); i++) {
            gotoxy(boxX + 3, menuStartY + (int)i);

            if ((int)i == selected) {
                setColor(112);
                cout << ">> " << left << setw((int)maxWidth) << options[i];
            }
            else {
                setColor(15);
                cout << "   " << left << setw((int)maxWidth) << options[i];
            }
        }

        int key = _getch();

        // PHÍM MŨI TÊN
        if (key == 224) {
            key = _getch();
            if (key == 72) { // UP
                selected = (selected > 0) ? selected - 1 : (int)options.size() - 1;
            }
            else if (key == 80) { // DOWN
                selected = (selected < (int)options.size() - 1) ? selected + 1 : 0;
            }
        }
        // ENTER
        else if (key == 13) {
            showCursor(true);
            setColor(15);
            return selected;
        }
        // ESC
        else if (key == 27) {
            showCursor(true);
            setColor(15);
            return -1;
        }
    }
}


/* =========================================================
   Input textbox (dùng trong chọn file + nhập nhanh)
========================================================= */
string QuanLySinhVien::nhapTextBox(int x, int y, int width, string initialValue, bool isNumber) {
    string input = initialValue;
    int key;
    int cursorPos = (int)input.length();

    do {
        gotoxy(x, y);
        setColor(15);
        cout << left << setw(width) << input;

        gotoxy(x + cursorPos, y);
        showCursor(true);

        key = _getch();

        if (key == 224 || key == 0) {
            key = _getch();
            switch (key) {
            case 75:
                if (cursorPos > 0) cursorPos--;
                break;
            case 77:
                if (cursorPos < (int)input.length()) cursorPos++;
                break;
            }
        }
        else {
            switch (key) {
            case 13:
                showCursor(false);
                return input;
            case 8:
                if (cursorPos > 0) {
                    input.erase(cursorPos - 1, 1);
                    cursorPos--;
                }
                break;
            case 27:
                showCursor(false);
                return initialValue;
            default:
                if (key >= 32 && key <= 126 && (int)input.length() < width) {
                    if (isNumber && (key < '0' || key > '9') && key != '.') break;
                    if (isNumber && key == '.' && input.find('.') != string::npos) break;
                    input.insert(cursorPos, 1, (char)key);
                    cursorPos++;
                }
                break;
            }
        }
    } while (true);
}

/* =========================================================
   Validation + normalize
========================================================= */
bool QuanLySinhVien::kiemTraMaSV(string maSV) {
    regex pattern("^[0-9]{8}$");
    return regex_match(maSV, pattern);
}

bool QuanLySinhVien::kiemTraNgaySinh(string ngaySinh, int& ngay, int& thang, int& nam) {
    regex pattern("^(0[1-9]|[12][0-9]|3[01])/(0[1-9]|1[0-2])/([0-9]{4})$");
    if (!regex_match(ngaySinh, pattern)) return false;

    try {
        ngay = stoi(ngaySinh.substr(0, 2));
        thang = stoi(ngaySinh.substr(3, 2));
        nam = stoi(ngaySinh.substr(6, 4));
    }
    catch (...) { return false; }

    if (nam < 1900 || nam > 2025 || thang < 1 || thang > 12) return false;

    int ngayTrongThang[] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    bool laNamNhuan = (nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0);
    if (laNamNhuan) ngayTrongThang[2] = 29;

    if (ngay < 1 || ngay > ngayTrongThang[thang]) return false;
    return true;
}

bool QuanLySinhVien::kiemTraDiem(string diem) {
    try {
        float d = stof(diem);
        return d >= 0 && d <= 10;
    }
    catch (...) { return false; }
}

bool QuanLySinhVien::kiemTraMaSVTrung(string maSV) {
    for (const auto& sv : danhSach) {
        if (sv.maSV == maSV) return true;
    }
    return false;
}

string QuanLySinhVien::chuanHoaTen(string ten) {
    ten.erase(0, ten.find_first_not_of(" \t"));
    ten.erase(ten.find_last_not_of(" \t") + 1);

    string result;
    bool lastWasSpace = false;
    for (char c : ten) {
        if (c == ' ' || c == '\t') {
            if (!lastWasSpace) {
                result += ' ';
                lastWasSpace = true;
            }
        }
        else {
            result += c;
            lastWasSpace = false;
        }
    }

    transform(result.begin(), result.end(), result.begin(), ::tolower);

    bool cap = true;
    for (char& c : result) {
        if (c == ' ') cap = true;
        else if (cap) { c = (char)toupper(c); cap = false; }
    }
    return result;
}

string QuanLySinhVien::tachTen(string hoTen) {
    size_t lastSpace = hoTen.find_last_of(" ");
    if (lastSpace != string::npos) return hoTen.substr(lastSpace + 1);
    return hoTen;
}

/* =========================================================
   Form nhập hồ sơ (FULL)
========================================================= */
bool QuanLySinhVien::nhapHoSoForm(SinhVien& sv, string title, bool isSearchMode) {
    vector<string> fields(5);

    if (!isSearchMode) {
        fields[0] = sv.maLop;
        fields[1] = sv.maSV;
        fields[2] = sv.hoTen;
        fields[3] = sv.ngaySinh.toString();

        if (sv.diemTBTL > 0) {
            stringstream ss;
            ss << fixed << setprecision(1) << sv.diemTBTL;
            fields[4] = ss.str();
        }
        else fields[4] = "0.0";
    }

    int active_field = 0;
    bool is_editing = false;
    int cursor_pos = 0;

    bool isEditMode = !sv.maSV.empty() && !isSearchMode;
    if (isEditMode) active_field = 0;

    clearScreen();
    showCursor(false);
    setColor(14); gotoxy(25, 2); cout << title;

    vector<string> labels = { "Ma lop:", "Ma sinh vien:", "Ho va ten:", "Ngay sinh (dd/mm/yyyy):", "Diem TBTL:" };
    for (int i = 0; i < 5; ++i) {
        gotoxy(10, 5 + i * 3); cout << labels[i];
        drawBox(35, 4 + i * 3, 30, 2);
    }

    string button1_text = isSearchMode ? "[ TIM KIEM ]" : "[ LUU THAY DOI ]";
    gotoxy(25, 21); cout << button1_text;
    gotoxy(45, 21); cout << "[    HUY BO    ]";

    int prev_active_field = -1;
    bool prev_is_editing = false;
    string prev_error_message;

    int key;
    while (true) {
        bool need_redraw = (active_field != prev_active_field) || (is_editing != prev_is_editing);

        if (need_redraw) {
            for (int i = 0; i < 5; ++i) {
                int label_color = (i == active_field) ? 14 : 7;
                int text_color = (i == active_field) ? 15 : 7;

                if (isEditMode && i == 1) {
                    label_color = 8;
                    text_color = 8;
                }

                setColor(label_color);
                gotoxy(10, 5 + i * 3);
                cout << labels[i];

                drawBox(35, 4 + i * 3, 30, 2);

                setColor(text_color);
                gotoxy(37, 5 + i * 3);
                cout << left << setw(28) << fields[i];
            }

            setColor(active_field == 5 ? 14 : 7);
            gotoxy(25, 21); cout << button1_text;

            setColor(active_field == 6 ? 14 : 7);
            gotoxy(45, 21); cout << "[    HUY BO    ]";
        }

        string current_error;
        if (is_editing && !isSearchMode) {
            int n, t, na;
            if (active_field == 1 && !kiemTraMaSV(fields[1])) {
                current_error = "Ma sinh vien phai co dung 8 chu so!";
            }
            else if (active_field == 1 && !isEditMode && kiemTraMaSVTrung(fields[1])) {
                current_error = "Ma sinh vien nay da ton tai!";
            }
            else if (active_field == 3 && !kiemTraNgaySinh(fields[3], n, t, na)) {
                current_error = "Ngay sinh khong hop le!";
            }
            else if (active_field == 4 && !kiemTraDiem(fields[4])) {
                current_error = "Diem phai tu 0 den 10!";
            }
        }

        if (current_error != prev_error_message) {
            gotoxy(10, 23);
            setColor(7);
            cout << string(60, ' ');
            if (!current_error.empty()) {
                gotoxy(10, 23);
                setColor(12);
                cout << current_error;
            }
            prev_error_message = current_error;
        }

        if (is_editing) {
            cursor_pos = max(0, min(cursor_pos, (int)fields[active_field].length()));
            showCursor(true);
            gotoxy(37 + cursor_pos, 5 + active_field * 3);
        }
        else showCursor(false);

        prev_active_field = active_field;
        prev_is_editing = is_editing;

        key = _getch();

        if (is_editing) {
            if (key == 224 || key == 0) {
                key = _getch();
                switch (key) {
                case 75: if (cursor_pos > 0) cursor_pos--; break;
                case 77: if (cursor_pos < (int)fields[active_field].length()) cursor_pos++; break;
                }
            }
            else {
                switch (key) {
                case 13: {
                    if (!isSearchMode) {
                        if (active_field == 1) {
                            if (!kiemTraMaSV(fields[1])) { gotoxy(10, 23); setColor(12); cout << "Ma sinh vien phai co dung 8 chu so!"; _getch(); continue; }
                            if (!isEditMode && kiemTraMaSVTrung(fields[1])) { gotoxy(10, 23); setColor(12); cout << "Ma sinh vien nay da ton tai!"; _getch(); continue; }
                        }
                        else if (active_field == 2) {
                            fields[2] = chuanHoaTen(fields[2]);
                        }
                        else if (active_field == 3) {
                            int n, t, na;
                            if (!kiemTraNgaySinh(fields[3], n, t, na)) { gotoxy(10, 23); setColor(12); cout << "Ngay sinh khong hop le!"; _getch(); continue; }
                        }
                        else if (active_field == 4) {
                            if (!kiemTraDiem(fields[4])) { gotoxy(10, 23); setColor(12); cout << "Diem phai tu 0 den 10!"; _getch(); continue; }
                        }
                    }

                    is_editing = false;
                    active_field++;

                    if (isEditMode && active_field == 1) active_field++;
                    if (active_field > 4) active_field = 5;
                } break;

                case 27: is_editing = false; break;
                case 8:
                    if (cursor_pos > 0) {
                        fields[active_field].erase(cursor_pos - 1, 1);
                        cursor_pos--;
                        setColor(15);
                        gotoxy(37, 5 + active_field * 3);
                        cout << left << setw(28) << fields[active_field];
                    }
                    break;

                default:
                    if (key >= 32 && key <= 126 && (int)fields[active_field].length() < 28) {
                        if (active_field == 1) {
                            if (!(key >= '0' && key <= '9')) break;
                        }
                        else if (active_field == 4) {
                            if (!((key >= '0' && key <= '9') || key == '.')) break;
                            if (key == '.' && fields[4].find('.') != string::npos) break;
                        }
                        fields[active_field].insert(cursor_pos, 1, (char)key);
                        cursor_pos++;
                        setColor(15);
                        gotoxy(37, 5 + active_field * 3);
                        cout << left << setw(28) << fields[active_field];
                    }
                    break;
                }
            }
        }
        else {
            if (key == 224) {
                key = _getch();
                switch (key) {
                case 72:
                    active_field = (active_field == 0) ? 6 : active_field - 1;
                    if (isEditMode && active_field == 1) active_field--;
                    break;
                case 80:
                    active_field = (active_field == 6) ? 0 : active_field + 1;
                    if (isEditMode && active_field == 1) active_field++;
                    break;
                case 75:
                    if (active_field == 6) active_field = 5;
                    break;
                case 77:
                    if (active_field == 5) active_field = 6;
                    break;
                }
            }
            else if (key == 13) {
                if (active_field <= 4) {
                    if (!(isEditMode && active_field == 1)) {
                        is_editing = true;
                        cursor_pos = (int)fields[active_field].length();
                    }
                }
                else if (active_field == 5) {
                    if (isSearchMode) {
                        sv.maLop = fields[0];
                        sv.maSV = fields[1];
                        sv.hoTen = fields[2];
                        sv.maLop += "\1" + fields[3] + "\1" + fields[4];
                    }
                    else {
                        if (fields[0].empty() || fields[1].empty() || fields[2].empty()) {
                            gotoxy(10, 23); setColor(12);
                            cout << "Loi: Ma lop, Ma SV, Ho ten khong duoc de trong!";
                            _getch(); continue;
                        }
                        int n, t, na;
                        if (!kiemTraNgaySinh(fields[3], n, t, na)) { gotoxy(10, 23); setColor(12); cout << "Ngay sinh khong hop le!"; _getch(); continue; }
                        if (!kiemTraDiem(fields[4])) { gotoxy(10, 23); setColor(12); cout << "Diem phai tu 0 den 10!"; _getch(); continue; }

                        sv.maLop = fields[0];
                        sv.maSV = fields[1];
                        sv.hoTen = chuanHoaTen(fields[2]);
                        sv.ngaySinh = NgaySinh(n, t, na);
                        sv.diemTBTL = stof(fields[4]);
                    }
                    return true;
                }
                else return false;
            }
            else if (key == 27) return false;
        }
    }
}

/* =========================================================
   File: hash + read/write (giữ nguyên như bản gốc)
========================================================= */
string QuanLySinhVien::taoChuoiDuLieu() {
    stringstream ss;
    vector<SinhVien> temp = danhSach;
    sort(temp.begin(), temp.end(), [](const SinhVien& a, const SinhVien& b) { return a.maSV < b.maSV; });

    for (const auto& sv : temp) {
        ss << sv.maLop << "|" << sv.maSV << "|" << sv.hoTen << "|"
            << sv.ngaySinh.toString() << "|" << sv.diemTBTL << ";";
    }
    return ss.str();
}

void QuanLySinhVien::docFile() {
    ifstream file(tenFile);
    if (!file.is_open()) return;

    danhSach.clear();
    string line;
    vector<string> allLines;

    while (getline(file, line)) {
        if (!line.empty()) allLines.push_back(line);
    }
    file.close();

    if (allLines.empty()) return;

    string hashLine = allLines.back();
    allLines.pop_back();

    size_t maBamDaLuu = 0;
    try { maBamDaLuu = stoull(hashLine); }
    catch (...) {
        allLines.push_back(hashLine);
        maBamDaLuu = 0;
    }

    for (const auto& dataLine : allLines) {
        stringstream ss(dataLine);
        string maLop, maSV, hoTen, ngaySinhStr, diemStr;

        if (getline(ss, maLop, '|') &&
            getline(ss, maSV, '|') &&
            getline(ss, hoTen, '|') &&
            getline(ss, ngaySinhStr, '|') &&
            getline(ss, diemStr)) {

            int ngay, thang, nam;
            if (kiemTraNgaySinh(ngaySinhStr, ngay, thang, nam)) {

                maLop = trim(maLop);
                maSV = trim(maSV);
                hoTen = trim(hoTen);

                danhSach.push_back(
                    SinhVien(maLop, maSV, hoTen,
                        NgaySinh(ngay, thang, nam),
                        stof(diemStr))
                );
            }

        }
    }

    string chuoiDuLieuHienTai = taoChuoiDuLieu();
    hash<string> hasher;
    size_t maBamMoi = hasher(chuoiDuLieuHienTai);

    if (!danhSach.empty() && maBamMoi != maBamDaLuu) {
        clearScreen();
        gotoxy(10, 10);
        setColor(12);
        cout << "CANH BAO: Du lieu trong file co the da bi thay doi hoac khong toan ven!";
        _getch();
    }
}

void QuanLySinhVien::ghiFile() {
    ofstream file(tenFile);
    if (!file.is_open()) return;

    for (const auto& sv : danhSach) {
        file << sv.maLop << "|" << sv.maSV << "|" << sv.hoTen << "|"
            << sv.ngaySinh.toString() << "|" << sv.diemTBTL << endl;
    }

    string chuoiDuLieu = taoChuoiDuLieu();
    hash<string> hasher;
    size_t maBam = hasher(chuoiDuLieu);
    file << maBam << endl;
    file.close();
}

void QuanLySinhVien::ghiFileKhiThoat() {
    ofstream file(tenFile);
    if (!file.is_open()) return;

    sort(danhSach.begin(), danhSach.end(),
        [](const SinhVien& a, const SinhVien& b) { return a.maSV < b.maSV; });

    for (const auto& sv : danhSach) {
        file << sv.maLop << "|" << sv.maSV << "|" << sv.hoTen << "|"
            << sv.ngaySinh.toString() << "|" << sv.diemTBTL << endl;
    }

    string chuoiDuLieu = taoChuoiDuLieu();
    hash<string> hasher;
    size_t maBam = hasher(chuoiDuLieu);
    file << maBam << endl;

    file.close();
}

void QuanLySinhVien::chonFile() {
    clearScreen();
    tenFile = nhapTextBox(10, 5, 30, "Nhap ten file du lieu");
    if (!tenFile.empty()) {
        docFile();
        gotoxy(10, 7);
        setColor(10);
        cout << "Doc file thanh cong!";
        _getch();
    }
}

/* =========================================================
   CRUD: thêm/sửa/xóa
========================================================= */
int QuanLySinhVien::timTheoMaSV(string maSV) {
    for (size_t i = 0; i < danhSach.size(); ++i) {
        if (danhSach[i].maSV == maSV) return (int)i;
    }
    return -1;
}

void QuanLySinhVien::nhapSinhVien() {
    SinhVien sv_moi;
    bool saved = nhapHoSoForm(sv_moi, "THEM MOI HO SO SINH VIEN");

    if (saved) {
        if (kiemTraMaSVTrung(sv_moi.maSV)) {
            gotoxy(10, 23); setColor(12);
            cout << "Loi: Ma sinh vien " << sv_moi.maSV << " da ton tai!";
            _getch();
            return;
        }

        danhSach.push_back(sv_moi);
        ghiFile();
        gotoxy(10, 23); setColor(10);
        cout << "Them sinh vien moi thanh cong! Nhan phim bat ky de tiep tuc...";
        _getch();
    }
    else {
        clearScreen();
        gotoxy(10, 5); setColor(11);
        cout << "Thao tac them moi da duoc huy bo.";
        _getch();
    }
}

void QuanLySinhVien::suaSinhVien(int index) {
    if (index < 0 || index >= (int)danhSach.size()) return;

    SinhVien& sv_canSua = danhSach[index];
    bool saved = nhapHoSoForm(sv_canSua, "CHINH SUA THONG TIN SINH VIEN");

    if (saved) {
        ghiFile();
        gotoxy(10, 23); setColor(10);
        cout << "Cap nhat thong tin thanh cong! Nhan phim bat ky...";
        _getch();
    }
    else {
        gotoxy(10, 23); setColor(11);
        cout << "Thao tac sua da duoc huy bo.";
        _getch();
    }
}

void QuanLySinhVien::xoaSinhVien(int index) {
    if (index < 0 || index >= (int)danhSach.size()) return;

    clearScreen();
    gotoxy(5, 8); setColor(14);
    cout << "Ban co chac chan muon xoa sinh vien: "
        << danhSach[index].hoTen
        << " (Ma SV: " << danhSach[index].maSV << ") ? (y/n): ";

    char confirm;
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        danhSach.erase(danhSach.begin() + index);
        ghiFile();
        gotoxy(10, 10); setColor(10);
        cout << "Da xoa sinh vien thanh cong.";
    }
    else {
        gotoxy(10, 10); setColor(11);
        cout << "Thao tac xoa da duoc huy bo.";
    }

    cout << "\nNhan phim bat ky de tiep tuc...";
    _getch();
}

/* =========================================================
   Hiển thị bảng + phím tắt (FULL như bản gốc)
========================================================= */
void QuanLySinhVien::hienThiBang(vector<SinhVien>& ds, string title) {
    vector<SinhVien>* p_ds = &ds;
    string current_title = title;

    if (ds.empty()) {
        clearScreen();
        gotoxy(10, 5); setColor(14);
        cout << "Danh sach sinh vien hien dang trong.";
        gotoxy(10, 6);
        cout << "Ban co muon them moi ho so khong? (y/n)";
        if (_getch() == 'y') { nhapSinhVien(); }
        return;
    }

    int totalPages = ((int)ds.size() + itemsPerPage - 1) / itemsPerPage;
    if (currentPage >= totalPages) currentPage = totalPages > 0 ? totalPages - 1 : 0;

    int selectedRowOnPage = 0;
    int key;
    bool needFullRedraw = true;
    int lastSelectedRow = -1;
    int lastPage = -1;

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);

    do {
        int start = currentPage * itemsPerPage;
        int end = min(start + itemsPerPage, (int)p_ds->size());
        int numItemsOnPage = end - start;

        if (selectedRowOnPage >= numItemsOnPage) {
            selectedRowOnPage = max(0, numItemsOnPage - 1);
        }

        if (needFullRedraw || currentPage != lastPage) {
            clearScreen();

            setColor(15);
            int titleX = (80 - (int)current_title.length()) / 2;
            gotoxy(titleX, 1);
            cout << current_title << " (Trang " << currentPage + 1 << "/" << totalPages << ")";

            gotoxy(2, 3); setColor(14);
            cout << left << setw(8) << "Ma Lop" << setw(10) << "Ma SV" << setw(20) << "Ho Ten"
                << setw(15) << "Ngay Sinh" << setw(8) << "Diem";
            gotoxy(2, 4);
            cout << string(63, '-');

            for (int i = 0; i < numItemsOnPage; i++) {
                gotoxy(2, 5 + i);

                ostringstream oss;
                oss << left << setw(8) << (*p_ds)[start + i].maLop
                    << setw(10) << (*p_ds)[start + i].maSV
                    << setw(20) << (*p_ds)[start + i].hoTen
                    << setw(15) << (*p_ds)[start + i].ngaySinh.toString()
                    << fixed << setprecision(2) << (*p_ds)[start + i].diemTBTL;

                string content = oss.str();

                if (i == selectedRowOnPage) {
                    setColor(112);
                    cout << content;
                    setColor(15);
                }
                else {
                    setColor(15);
                    cout << content;
                }

                cout << string(max(0, 78 - (int)content.length()), ' ');
            }

            for (int i = numItemsOnPage; i < itemsPerPage; i++) {
                gotoxy(2, 5 + i);
                cout << string(78, ' ');
            }

            gotoxy(2, 17);
            setColor(14);
            cout << "Tong so sinh vien trong danh sach: " << p_ds->size();
            cout << string(20, ' ');

            gotoxy(24, 21);
            setColor(14);
            cout << "Nhan cac phim chuc nang tuong ung";

            gotoxy(2, 23);
            setColor(11);
            cout << "Trai/Phai: Lat trang | Len/Xuong: Chon | T: Them | S: Sua | X: Xoa | F: Sap xep| ESC: Quay lai";

            needFullRedraw = false;
            lastPage = currentPage;
            lastSelectedRow = selectedRowOnPage;
        }
        else if (selectedRowOnPage != lastSelectedRow) {
            if (lastSelectedRow >= 0 && lastSelectedRow < numItemsOnPage) {
                gotoxy(2, 5 + lastSelectedRow);
                setColor(15);

                ostringstream oss_old;
                oss_old << left << setw(8) << (*p_ds)[start + lastSelectedRow].maLop
                    << setw(10) << (*p_ds)[start + lastSelectedRow].maSV
                    << setw(20) << (*p_ds)[start + lastSelectedRow].hoTen
                    << setw(15) << (*p_ds)[start + lastSelectedRow].ngaySinh.toString()
                    << fixed << setprecision(2) << (*p_ds)[start + lastSelectedRow].diemTBTL;

                string old_content = oss_old.str();
                cout << old_content;
                cout << string(max(0, 78 - (int)old_content.length()), ' ');
            }

            gotoxy(2, 5 + selectedRowOnPage);
            setColor(112);

            ostringstream oss_new;
            oss_new << left << setw(8) << (*p_ds)[start + selectedRowOnPage].maLop
                << setw(10) << (*p_ds)[start + selectedRowOnPage].maSV
                << setw(20) << (*p_ds)[start + selectedRowOnPage].hoTen
                << setw(15) << (*p_ds)[start + selectedRowOnPage].ngaySinh.toString()
                << fixed << setprecision(2) << (*p_ds)[start + selectedRowOnPage].diemTBTL;

            cout << oss_new.str();
            setColor(15);

            lastSelectedRow = selectedRowOnPage;
        }

        setColor(15);
        key = _getch();

        switch (key) {
        case 't': case 'T':
            nhapSinhVien();
            totalPages = ((int)p_ds->size() + itemsPerPage - 1) / itemsPerPage;
            needFullRedraw = true;
            break;

        case 's': case 'S':
            if (!p_ds->empty()) {
                string maSvCanSua = (*p_ds)[start + selectedRowOnPage].maSV;
                int realIndex = timTheoMaSV(maSvCanSua);
                if (realIndex != -1) {
                    suaSinhVien(realIndex);
                    if (p_ds != &danhSach) {
                        p_ds = &danhSach;
                        current_title = "DANH SACH SINH VIEN";
                        totalPages = ((int)p_ds->size() + itemsPerPage - 1) / itemsPerPage;
                        currentPage = realIndex / itemsPerPage;
                        selectedRowOnPage = realIndex % itemsPerPage;
                    }
                    needFullRedraw = true;
                }
            }
            break;

        case 'x': case 'X':
            if (!p_ds->empty()) {
                string maSvCanXoa = (*p_ds)[start + selectedRowOnPage].maSV;
                int realIndex = timTheoMaSV(maSvCanXoa);
                if (realIndex != -1) {
                    xoaSinhVien(realIndex);
                    if (p_ds != &danhSach) {
                        p_ds = &danhSach;
                        current_title = "DANH SACH SINH VIEN";
                    }
                    totalPages = ((int)p_ds->size() + itemsPerPage - 1) / itemsPerPage;
                    if (currentPage >= totalPages && totalPages > 0) currentPage = totalPages - 1;
                    selectedRowOnPage = 0;
                    needFullRedraw = true;
                }
            }
            break;

        case 'f': case 'F':
            sapXep();
            totalPages = ((int)p_ds->size() + itemsPerPage - 1) / itemsPerPage;
            needFullRedraw = true;
            break;

        case 72:
            if (selectedRowOnPage > 0) selectedRowOnPage--;
            break;

        case 80:
            if (selectedRowOnPage < numItemsOnPage - 1) selectedRowOnPage++;
            break;

        case 75:
            if (currentPage > 0) {
                currentPage--;
                selectedRowOnPage = 0;
                needFullRedraw = true;
            }
            break;

        case 77:
            if (currentPage < totalPages - 1) {
                currentPage++;
                selectedRowOnPage = 0;
                needFullRedraw = true;
            }
            break;

        case 27:
            cursorInfo.bVisible = true;
            SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
            return;
        }
    } while (true);
}

void QuanLySinhVien::inDanhSach() {
    hienThiBang(danhSach);
}
/* =========================================================
   SO SÁNH & LẤY GIÁ TRỊ THEO CỘT
========================================================= */
string QuanLySinhVien::getKeyValue(const SinhVien& sv, int key) {
    switch (key) {
    case 0: return sv.maLop;
    case 1: return sv.maSV;
    case 2: return sv.hoTen;
    case 3: return sv.ngaySinh.toString();
    case 4: {
        stringstream ss;
        ss << fixed << setprecision(2) << sv.diemTBTL;
        return ss.str();
    }
    }
    return "";
}

bool QuanLySinhVien::soSanh(const SinhVien& a, const SinhVien& b, int key, bool asc) {
    if (key == 4) {
        return asc ? (a.diemTBTL < b.diemTBTL) : (a.diemTBTL > b.diemTBTL);
    }
    return asc ? (getKeyValue(a, key) < getKeyValue(b, key))
        : (getKeyValue(a, key) > getKeyValue(b, key));
}

/* =========================================================
   SELECTION SORT
========================================================= */
void QuanLySinhVien::selectionSort(vector<SinhVien>& ds, int key, bool asc) {
    int n = (int)ds.size();
    for (int i = 0; i < n - 1; i++) {
        int idx = i;
        for (int j = i + 1; j < n; j++) {
            if (soSanh(ds[j], ds[idx], key, asc)) {
                idx = j;
            }
        }
        if (idx != i) swap(ds[i], ds[idx]);
    }
}

/* =========================================================
   INSERTION SORT
========================================================= */
void QuanLySinhVien::insertionSort(vector<SinhVien>& ds, int key, bool asc) {
    int n = (int)ds.size();
    for (int i = 1; i < n; i++) {
        SinhVien x = ds[i];
        int j = i - 1;
        while (j >= 0 && soSanh(x, ds[j], key, asc)) {
            ds[j + 1] = ds[j];
            j--;
        }
        ds[j + 1] = x;
    }
}

/* =========================================================
   QUICK SORT
========================================================= */
int QuanLySinhVien::partition(vector<SinhVien>& ds, int l, int r, int key, bool asc) {
    SinhVien pivot = ds[r];
    int i = l - 1;
    for (int j = l; j < r; j++) {
        if (soSanh(ds[j], pivot, key, asc)) {
            i++;
            swap(ds[i], ds[j]);
        }
    }
    swap(ds[i + 1], ds[r]);
    return i + 1;
}

void QuanLySinhVien::quickSort(vector<SinhVien>& ds, int l, int r, int key, bool asc) {
    if (l < r) {
        int p = partition(ds, l, r, key, asc);
        quickSort(ds, l, p - 1, key, asc);
        quickSort(ds, p + 1, r, key, asc);
    }
}

/* =========================================================
   MERGE SORT
========================================================= */
void QuanLySinhVien::merge(vector<SinhVien>& ds, int l, int m, int r, int key, bool asc) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<SinhVien> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = ds[l + i];
    for (int i = 0; i < n2; i++) R[i] = ds[m + 1 + i];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (soSanh(L[i], R[j], key, asc)) {
            ds[k++] = L[i++];
        }
        else {
            ds[k++] = R[j++];
        }
    }
    while (i < n1) ds[k++] = L[i++];
    while (j < n2) ds[k++] = R[j++];
}

void QuanLySinhVien::mergeSort(vector<SinhVien>& ds, int l, int r, int key, bool asc) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(ds, l, m, key, asc);
        mergeSort(ds, m + 1, r, key, asc);
        merge(ds, l, m, r, key, asc);
    }
}

/* =========================================================
   HEAP SORT
========================================================= */
void QuanLySinhVien::heapify(vector<SinhVien>& ds, int n, int i, int key, bool asc) {
    int best = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && soSanh(ds[l], ds[best], key, asc)) best = l;
    if (r < n && soSanh(ds[r], ds[best], key, asc)) best = r;

    if (best != i) {
        swap(ds[i], ds[best]);
        heapify(ds, n, best, key, asc);
    }
}

void QuanLySinhVien::heapSort(vector<SinhVien>& ds, int key, bool asc) {
    int n = (int)ds.size();
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(ds, n, i, key, asc);
    }
    for (int i = n - 1; i >= 0; i--) {
        swap(ds[0], ds[i]);
        heapify(ds, i, 0, key, asc);
    }
}

/* =========================================================
   MENU SẮP XẾP (PHÍM F)
========================================================= */
void QuanLySinhVien::sapXep() {
    vector<string> algo = {
        "Selection Sort",
        "Insertion Sort",
        "Quick Sort",
        "Merge Sort",
        "Heap Sort"
    };

    int chonAlgo = showSubMenu(algo, "CHON THUAT TOAN SAP XEP");
    if (chonAlgo < 0) return;

    vector<string> keys = {
        "Ma lop",
        "Ma sinh vien",
        "Ho ten",
        "Ngay sinh",
        "Diem"
    };

    int chonKey = showSubMenu(keys, "CHON TIEU CHI SAP XEP");
    if (chonKey < 0) return;

    vector<string> order = {
        "Tang dan",
        "Giam dan"
    };

    int chonOrder = showSubMenu(order, "CHON THU TU SAP XEP");
    if (chonOrder < 0) return;

    bool asc = (chonOrder == 0);

    switch (chonAlgo) {
    case 0: selectionSort(danhSach, chonKey, asc); break;
    case 1: insertionSort(danhSach, chonKey, asc); break;
    case 2: quickSort(danhSach, 0, (int)danhSach.size() - 1, chonKey, asc); break;
    case 3: mergeSort(danhSach, 0, (int)danhSach.size() - 1, chonKey, asc); break;
    case 4: heapSort(danhSach, chonKey, asc); break;
    }

    ghiFile();
}
/* =========================================================
   TÌM KIẾM TUẦN TỰ
========================================================= */
vector<SinhVien> QuanLySinhVien::timKiemTuanTu(string keyword, int key) {
    vector<SinhVien> result;

    for (const auto& sv : danhSach) {
        if (key == 4) {
            try {
                float d = stof(keyword);

                float diemSV = round(sv.diemTBTL * 100) / 100;
                float diemNhap = round(d * 100) / 100;

                if (diemSV == diemNhap)
                    result.push_back(sv);
            }
            catch (...) {}
        }
        else {
            if (getKeyValue(sv, key).find(keyword) != string::npos) {
                result.push_back(sv);
            }
        }
    }
    return result;
}



/* =========================================================
   MENU TÌM KIẾM THEO THUẬT TOÁN (MỤC 2)
========================================================= */
void QuanLySinhVien::timKiem() {
    vector<string> keys = {
        "Ma lop",
        "Ma sinh vien",
        "Ho ten",
        "Ngay sinh",
        "Diem"
    };

    int chonKey = showSubMenu(keys, "CHON TRUONG TIM KIEM");
    if (chonKey < 0) return;

    clearScreen();
    gotoxy(10, 5);
    setColor(14);
    cout << "Nhap gia tri can tim:";
    string keyword = nhapTextBox(10, 7, 30, "", chonKey == 4);

    vector<SinhVien> result = timKiemTuanTu(keyword, chonKey);

    if (result.empty()) {
        gotoxy(10, 9);
        setColor(12);
        cout << "Khong tim thay ket qua nao!";
        _getch();
        return;
    }

    currentPage = 0;
    hienThiBang(result, "KET QUA TIM KIEM TUAN TU");
}

/* =========================================================
   TÌM KIẾM TỔNG HỢP (FORM) – MỤC 3
========================================================= */
void QuanLySinhVien::timKiemTheoForm() {
    SinhVien dieuKien;
    bool ok = nhapHoSoForm(dieuKien, "TIM KIEM TONG HOP", true);
    if (!ok) return;

    vector<SinhVien> result;

    for (const auto& sv : danhSach) {
        bool match = true;

        auto toLower = [](string s) {
            for (char& c : s) c = tolower((unsigned char)c);
            return s;
            };

        string raw = dieuKien.maLop;
        string dkMaLop;
        size_t pos = raw.find('\1');
        if (pos != string::npos)
            dkMaLop = raw.substr(0, pos);
        else
            dkMaLop = raw;

        dkMaLop = toLower(trim(dkMaLop));

        string dkMaSV = toLower(trim(dieuKien.maSV));
        string dkHoTen = toLower(trim(dieuKien.hoTen));

        string svMaLop = toLower(trim(sv.maLop));
        string svMaSV = toLower(trim(sv.maSV));
        string svHoTen = toLower(trim(sv.hoTen));

        if (!dkMaLop.empty() &&
            svMaLop.find(dkMaLop) == string::npos)
            match = false;

        if (!dkMaSV.empty() &&
            svMaSV.find(dkMaSV) == string::npos)
            match = false;

        if (!dkHoTen.empty() &&
            svHoTen.find(dkHoTen) == string::npos)
            match = false;
        size_t p1 = dieuKien.maLop.find('\1');
        if (p1 != string::npos) {
            vector<string> extra;
            stringstream ss(dieuKien.maLop);
            string tmp;
            while (getline(ss, tmp, '\1')) extra.push_back(tmp);

            if (extra.size() >= 2 && !extra[1].empty()) {
                if (sv.ngaySinh.toString() != extra[1]) match = false;
            }
            if (extra.size() >= 3 && !extra[2].empty()) {
                float diemNhap = stof(extra[2]);
                if (fabs(sv.diemTBTL - diemNhap) > 0.001f)
                    match = false;

            }
        }

        if (match) result.push_back(sv);
    }

    if (result.empty()) {
        clearScreen();
        gotoxy(10, 10);
        setColor(12);
        cout << "Khong tim thay ket qua nao!";
        _getch();
        return;
    }

    currentPage = 0;
    hienThiBang(result, "KET QUA TIM KIEM TONG HOP");
}

/* =========================================================
   THỐNG KÊ – MỤC 4
========================================================= */
string QuanLySinhVien::getPhanLoai(float diem) {
    if (diem >= 8.0) return "Gioi";
    if (diem >= 7.0) return "Kha";
    if (diem >= 5.0) return "Trung binh";
    return "Yeu";
}

void QuanLySinhVien::thongKeSoLuongTheoLop() {
    map<string, int> mp;
    for (const auto& sv : danhSach) {
        mp[sv.maLop]++;
    }

    clearScreen();
    drawBox(20, 4, 40, (int)mp.size() + 5);
    gotoxy(28, 5);
    setColor(14);
    cout << "THONG KE THEO LOP";

    int y = 7;
    for (const auto& p : mp) {
        gotoxy(24, y++);
        setColor(15);
        cout << p.first << " : " << p.second;
    }

    gotoxy(24, y + 1);
    setColor(11);
    cout << "Nhan phim bat ky de quay lai...";
    _getch();
}

void QuanLySinhVien::thongKePhanLoaiKetQua() {
    map<string, int> mp;
    for (const auto& sv : danhSach) {
        mp[getPhanLoai(sv.diemTBTL)]++;
    }

    clearScreen();
    drawBox(20, 4, 40, (int)mp.size() + 3);
    gotoxy(26, 5);
    setColor(14);
    cout << "THONG KE KET QUA HOC TAP";

    int y = 7;
    for (const auto& p : mp) {
        gotoxy(24, y++);
        setColor(15);
        cout << p.first << " : " << p.second;
    }

    gotoxy(24, y + 1);
    setColor(11);
    cout << "Nhan phim bat ky de quay lai...";
    _getch();
}
void QuanLySinhVien::thongKe() {
    vector<string> menu = {
        "Thong ke so luong sinh vien theo lop",
        "Thong ke phan loai hoc tap"
    };

    int chon = showSubMenu(menu, "CHON NOI DUNG THONG KE");
    if (chon == -1) return;

    switch (chon) {
    case 0:
        thongKeSoLuongTheoLop();
        break;
    case 1:
        thongKePhanLoai();
        break;
    }
}
void QuanLySinhVien::thongKePhanLoai() {
    vector<string> menu = {
        "Thong ke phan loai theo tung lop",
        "Thong ke phan loai toan bo sinh vien"
    };

    int chon = showSubMenu(menu, "CHON KIEU THONG KE PHAN LOAI");
    if (chon == -1) return;

    if (chon == 0) thongKePhanLoaiTheoLop();
    else if (chon == 1) thongKePhanLoaiToanBo();
}
void QuanLySinhVien::thongKePhanLoaiTheoLop() {
    map<string, vector<SinhVien>> lopMap;
    for (const auto& sv : danhSach)
        lopMap[sv.maLop].push_back(sv);

    clearScreen();
    int y = 3;

    for (auto& lop : lopMap) {

        int startY = y;

        map<string, int> mp;
        for (auto& sv : lop.second)
            mp[getPhanLoai(sv.diemTBTL)]++;

        int tong = lop.second.size();

        gotoxy(14, y + 1);
        setColor(14);
        cout << "LOP " << lop.first;

        int yy = y + 3;

        for (auto& p : mp) {
            float percent = (float)p.second * 100 / tong;
            gotoxy(16, yy++);
            setColor(15);
            cout << p.first << " : " << p.second
                << " (" << fixed << setprecision(1) << percent << "%)";
        }

        int endY = yy;
        int boxHeight = endY - startY + 1;

        drawBox(10, startY, 60, boxHeight);

        y = endY + 2;
    }


    gotoxy(14, y);
    setColor(11);
    cout << "Nhan phim bat ky de quay lai...";
    _getch();
}
void QuanLySinhVien::thongKePhanLoaiToanBo() {
    map<string, int> mp;
    for (const auto& sv : danhSach)
        mp[getPhanLoai(sv.diemTBTL)]++;

    int tong = danhSach.size();

    clearScreen();
    setColor(15);
    drawBox(18, 4, 45, mp.size() + 5);
    gotoxy(22, 5);
    setColor(14);
    cout << "THONG KE KET QUA HOC TAP (TOAN BO)";

    int y = 7;
    for (auto& p : mp) {
        float percent = tong > 0 ? (p.second * 100.0f / tong) : 0;
        gotoxy(22, y++);
        cout << p.first << " : " << p.second
            << " (" << fixed << setprecision(1) << percent << "%)";
    }

    gotoxy(22, y + 1);
    setColor(11);
    cout << "Nhan phim bat ky de quay lai...";
    _getch();
}