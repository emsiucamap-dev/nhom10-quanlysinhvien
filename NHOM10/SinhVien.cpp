#include "SinhVien.h"

SinhVien::SinhVien() : diemTBTL(0.0f) {}

SinhVien::SinhVien(string ml, string msv, string ht, NgaySinh ns, float d)
    : maLop(ml), maSV(msv), hoTen(ht), ngaySinh(ns), diemTBTL(d) {
}
