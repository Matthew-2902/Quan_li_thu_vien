#pragma once

#include "table.h"
#include <conio.h>
#include <cstdlib>
#include <cstddef>
#include <iostream>
#include <string>

// Phim dieu khien trong giao dien bang.
enum class Phim_Bang
{
    LEN,
    XUONG,
    TRAI,
    PHAI,
    ENTER,
    ESC,
    KHAC
};

// Doi tuong doc cac phim mui ten, Enter va Esc.
class Bat_Phim
{
public:
    Phim_Bang doc();
};

// Doi tuong dieu khien truc tiep bang table_Dau_Sach.
// - Mui ten: di chuyen giua cac o.
// - Enter: sua o dang chon.
// - Neu dang chon o [ X ] ngoai cung ben phai: xoa hang.
// - Esc: ket thuc che do tuong tac.
class Dieu_Khien_Table_Dau_Sach
{
private:
    table_Dau_Sach* bang;
    Bat_Phim bat_phim;
    std::size_t dong_dang_chon;
    std::size_t cot_dang_chon;

    void ve_lai();
    void di_chuyen(Phim_Bang phim);
    void chinh_sua_o();
    void xoa_dong_dang_chon();
    void dong_bo_bang_goc();

public:
    explicit Dieu_Khien_Table_Dau_Sach(table_Dau_Sach& bang);
    void run();
};

#include "table_control_impl.h"
