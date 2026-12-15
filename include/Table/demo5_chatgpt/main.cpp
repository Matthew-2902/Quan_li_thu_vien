#include "table_control.h"

#include <iostream>

int main()
{
    table_Dau_Sach bang;

    // Du lieu mau
    bang.push("ISBN001", "Lap trinh C++", "Nguyen Van A",
              "Cong nghe thong tin", 350, 2024);

    bang.push("ISBN002", "Cau truc du lieu", "Tran Van B",
              "Cong nghe thong tin", 280, 2023);

    bang.push("ISBN003", "Giai thuat", "Le Van C",
              "Cong nghe thong tin", 320, 2022);

    bang.push("ISBN004", "He dieu hanh", "Pham Van D",
              "Cong nghe thong tin", 400, 2021);

    // Bat dau dieu khien
    Dieu_Khien_Table_Dau_Sach dieu_khien(bang);
    dieu_khien.run();

    return 0;
}