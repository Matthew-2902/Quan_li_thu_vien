#include <iostream>
#include <string>
#include <windows.h>

using namespace std;
#include "table.h"
#include "table_controller.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    table_Dau_Sach bangDauSach;

    bangDauSach.push("12BN3", "Truyện doctor", "TS.Trần Kim Trọng", "Truyện", 2053, 2021);
    bangDauSach.push("14BN2", "ký sự vô thường", "Lê Minh Anh Vũ", "Ký", 35, 2022);
    bangDauSach.push("83KN3", "Ma vương đi làm", "Hà Hồ Đậu", "Truyện", 126, 2004);
    bangDauSach.push("978604", "Cấu trúc dữ liệu", "Nguyễn Văn A", "Giáo trình", 320, 2023);

    system("cls");
    cout << bangDauSach.Dau_Sach << endl;

    TableController ctrl;
    ctrl.origin_x = 0;
    ctrl.origin_y = 0;
    ctrl.run(bangDauSach);

    return 0;
}