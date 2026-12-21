#pragma once
#include<string>
#include "../MuonTra/MuonTra.h"
using namespace std;
enum class Trang_Thai_The
{
    CON_HOAT_DONG,BI_KHOA
};
struct The_Doc_Gia {
    int Ma_The;
    string Ho;
    string Ten;
    string Gioi_Tinh;
    Trang_Thai_The TrangThai;
    Danh_Sach_Muon_Tra dsmt;
    int height=1;// chiều cao cây.

    The_Doc_Gia* left;
    The_Doc_Gia* right;
};
struct Tree_The_Doc_Gia
{
    The_Doc_Gia *root = nullptr;
    push();
    find();
    delete_node();
    balanceTree();
};

#include "TheDocGia_impl.h"