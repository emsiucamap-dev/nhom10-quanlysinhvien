#include "NgaySinh.h"
#include <sstream>
#include <iomanip>

NgaySinh::NgaySinh() : ngay(1), thang(1), nam(1900) {}

NgaySinh::NgaySinh(int d, int m, int y)
    : ngay(d), thang(m), nam(y) {
}

string NgaySinh::toString() const {
    stringstream ss;
    ss << setfill('0') << setw(2) << ngay << "/"
        << setfill('0') << setw(2) << thang << "/" << nam;
    return ss.str();
}
