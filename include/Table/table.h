#pragma once
#include "tabulate.hpp"
#include<string>
using namespace tabulate;

struct table_Dau_Sach
{
    Table Dau_Sach;
    Table title,toolbar,data;
    void set_Dau_Sach();
    void set_title();
    void set_toolbar();
    void set_data();
    void merge();
    table_Dau_Sach();
    void push(string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban,);
};
// tương tác với table_Dau_Sach.
// Chỉ đc dùng để tạo và thêm.
// hàm void push(string ISBN,string Ten_Sach,string Tac_Gia,
//             string The_Loai, int So_Trang,int Nam_Xuat_Ban)
#include "table_impl.h"