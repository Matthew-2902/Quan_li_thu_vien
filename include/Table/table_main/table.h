#pragma once
#include "../tabulate.hpp"
#include "ve.h"
#include<string>
using namespace tabulate;
using namespace std;

struct table_The_Doc_Gia
{
    ve(int) mangstt;
    Table The_Doc_Gia;
    Table title,toolbar,data;
    void set_Dau_Sach();
    void set_title();
    void set_toolbar();
    void set_data();
    void merge();
    table_Dau_Sach();
    void push(int stt,string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban);
};
#include "table_impl.h"
