#pragma once
#include <string>

const int Max_Borrowed = 3;

enum class Trang_Thai_Muon_Tra
{
    DANG_MUON,
    DA_TRA,
    LAM_MAT_SACH
};

struct date
{
    int day = 0, month = 0, year = 0;
};

struct Muon_Tra
{
    std::string Ma_Sach;
    date Ngay_Muon, Ngay_Tra;
    Trang_Thai_Muon_Tra Trang_Thai;
    Muon_Tra* next = nullptr;

    Muon_Tra(std::string Ma_Sach, date Ngay_Muon, date Ngay_Tra = {0, 0, 0},
             Trang_Thai_Muon_Tra Trang_Thai = Trang_Thai_Muon_Tra::DANG_MUON);
    Muon_Tra* get_next();          
};

struct Danh_Sach_Muon_Tra
{
    Muon_Tra* head = nullptr;
    int currently_borrowed = 0;
    int soluong_detienkhiluu = 0; // Tổng số bản ghi (cả đang mượn, đã trả, làm mất) để lưu .bin 1-1

    ~Danh_Sach_Muon_Tra();

    Muon_Tra* get_head();
    Muon_Tra* find(std::string Ma_Sach);
    Muon_Tra* find_dang_muon(std::string Ma_Sach);
    bool push(std::string Ma_Sach, date Ngay_Muon); // Dùng khi độc giả mượn sách mới (có check Max_Borrowed)
    void push_from_file(std::string Ma_Sach, date Ngay_Muon, date Ngay_Tra,
                        Trang_Thai_Muon_Tra tt);    // Dùng khi nạp lịch sử từ file .bin
    bool change_trangthai(Muon_Tra* mt, Trang_Thai_Muon_Tra tt, date Ngay_Tra = {0, 0, 0});
    int get_currently_borrowed();
    int get_soluong_detienkhiluu() { return soluong_detienkhiluu; }
};
// vd: dsmt m;
// for(Muon_Tra* p=m.get_head();p!=nullptr;p->get_next())
#include "MuonTra_impl.h"