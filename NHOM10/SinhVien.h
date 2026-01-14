#ifndef SINHVIEN_H
#define SINHVIEN_H

#include <string>
#include "NgaySinh.h"

using namespace std;

struct SinhVien {
    string maLop;
    string maSV;
    string hoTen;
    NgaySinh ngaySinh;
    float diemTBTL;

    SinhVien();
    SinhVien(string ml, string msv, string ht, NgaySinh ns, float d);
};

#endif
#pragma once
