#pragma once
#include "../tabulate.hpp"
#include<string>
using namespace tabulate;
using namespace std;


// để tạm để test.
struct Danh_Sach_Muon_Tra;
enum class Trang_Thai_The
{
    CON_HOAT_DONG,BI_KHOA
};
struct date
{
    int day = 0, month = 0, year = 0;
};
enum class Trang_Thai_Muon_Tra
{
    DANG_MUON,
    DA_TRA,
    LAM_MAT_SACH
};
//----------------------------//
struct table_Muon_Tra
{
    int Ma_The;
    string Ho;
    string Ten;
    string Gioi_Tinh;
    Trang_Thai_The trangthaithe;
    Danh_Sach_Muon_Tra* dsmt; 
    Table Muon_Tra;
    Table title,info,toolbar,data;
    void set_Muon_Tra();
    void set_title();
    void set_info();
    void set_toolbar();
    void set_data();
    void merge();
    table_Muon_Tra(int Ma_The,string Ho,string Ten,string Gioi_Tinh,Danh_Sach_Muon_Tra* dsmt);
    void push(string Ma_Sach,date ngaymuon,date ngaytra,Trang_Thai_Muon_Tra trangthai);
};// có các nút ở bên ngoài bên phải hàng nào sách đang mượn để làm nút "mất sách"
#include "table_impl.h"