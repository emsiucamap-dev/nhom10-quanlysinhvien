#ifndef QUANLYSINHVIEN_H
#define QUANLYSINHVIEN_H

#include <vector>
#include <string>
#include <map>
#include "SinhVien.h"

using namespace std;

class QuanLySinhVien {
private:
    /* ================= DATA ================= */
    vector<SinhVien> danhSach;
    string tenFile;
    int currentPage;
    int itemsPerPage;

    /* ================= UI ================= */
    void gotoxy(int x, int y);
    void setColor(int color);
    void clearScreen();
    void drawBox(int x, int y, int width, int height);
    void showCursor(bool show);

    /* ================= SORT HELPERS ================= */
    string getKeyValue(const SinhVien& sv, int key);
    bool soSanh(const SinhVien& a, const SinhVien& b, int key, bool asc);

    void selectionSort(vector<SinhVien>& ds, int key, bool asc);
    void insertionSort(vector<SinhVien>& ds, int key, bool asc);
    int  partition(vector<SinhVien>& ds, int low, int high, int key, bool asc);
    void quickSort(vector<SinhVien>& ds, int low, int high, int key, bool asc);
    void merge(vector<SinhVien>& ds, int l, int m, int r, int key, bool asc);
    void mergeSort(vector<SinhVien>& ds, int l, int r, int key, bool asc);
    void heapify(vector<SinhVien>& ds, int n, int i, int key, bool asc);
    void heapSort(vector<SinhVien>& ds, int key, bool asc);

    /* ================= SEARCH HELPERS ================= */
    vector<SinhVien> timKiemTuanTu(string keyword, int key);


    /* ================= VALIDATE ================= */
    bool kiemTraMaSV(string maSV);
    bool kiemTraMaSVTrung(string maSV);
    bool kiemTraNgaySinh(string ngaySinh, int& ngay, int& thang, int& nam);
    bool kiemTraDiem(string diem);

    /* ================= UTIL ================= */
    int timTheoMaSV(string maSV);
    string chuanHoaTen(string ten);
    string tachTen(string hoTen);
    string getPhanLoai(float diem);

public:
    /* ================= CORE ================= */
    QuanLySinhVien();

    /* ================= MENU ================= */
    int showMainMenu();
    int showSubMenu(vector<string> options, string title);

    /* ================= CRUD ================= */
    void nhapSinhVien();
    void suaSinhVien(int index);
    void xoaSinhVien(int index);

    /* ================= FORM ================= */
    bool nhapHoSoForm(SinhVien& sv, string title, bool isSearchMode = false);
    string nhapTextBox(int x, int y, int width, string initialValue, bool isNumber = false);

    /* ================= FILE ================= */
    void docFile();
    void ghiFile();
    void ghiFileKhiThoat();
    void chonFile();
    string taoChuoiDuLieu();

    /* ================= DISPLAY ================= */
    void inDanhSach();
    void hienThiBang(vector<SinhVien>& ds, string title = "DANH SACH SINH VIEN");

    /* ================= SORT ================= */
    void sapXep();

    /* ================= SEARCH ================= */
    void timKiem();
    void timKiemTheoForm();

    /* ================= STAT ================= */
    void thongKeSoLuongTheoLop();
    void thongKePhanLoaiKetQua();
    void thongKe();
    void thongKePhanLoai();
    void thongKePhanLoaiTheoLop();
    void thongKePhanLoaiToanBo();

};

#endif
