#include <iostream>
#include <windows.h>
#include "QuanLySinhVien.h"

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    QuanLySinhVien ql;
    ql.docFile();

    while (true) {
        int chon = ql.showMainMenu();

        if (chon == -1 || chon == 4) {
            ql.ghiFileKhiThoat();
            break;
        }

        switch (chon) {
        case 0:
            ql.inDanhSach();
            break;
        case 1:
            ql.timKiem();
            break;
        case 2:
            ql.timKiemTheoForm();
            break;
        case 3:
            ql.thongKe();
            break;
        default:
            break;
        }
    }
    return 0;
}
