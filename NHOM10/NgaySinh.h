#ifndef NGAYSINH_H
#define NGAYSINH_H

#include <string>
using namespace std;

struct NgaySinh {
    int ngay, thang, nam;

    NgaySinh();
    NgaySinh(int d, int m, int y);

    string toString() const;
};

#endif

