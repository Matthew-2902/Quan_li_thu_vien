#pragma once
#include "../tabulate.hpp"
#include"../../Common/Common_The_Doc_Gia.h"
#include<string>
using namespace tabulate;
using namespace std;


struct Danh_Sach_Muon_Tra;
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
};
#include "table_impl.h"
// void push(strinng Ma_Sach,date ngaymuon,date ngaytra,Trang_Thai_Muon_Tra trangthai);