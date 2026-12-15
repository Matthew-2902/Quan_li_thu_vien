#pragma once
enum TrangThai{
	CHO_MUON_DUOC,DA_CO_DOC_GIA_MUON,SACH_DA_THANH_LY
};

struct nodedms
{
    string Ma_Sach;
    TrangThai trangthai;
    string vitri;
    nodedms* next;
    nodedms(string Ma_Sach,TrangThai tt,string vitri):Ma_Sach(Ma_Sach),trangthai(tt),vitri(vitri),next(nullptr){}
};

struct Danh_Muc_Sach{
    nodedms*head=nullptr;
    int soluong_detienkhiluu=0;
    ~Danh_Muc_Sach();
    // các hàm chính đc phép thao tác.
    nodedms* find(string Ma_Sach);
    void push(string Ma_Sach,TrangThai tt,string vitri);
    bool change_trangthai(nodedms *ndms,TrangThai tt);
    bool change_vitri(nodedms* ndms,string vitri);
    int get_soluong_detienkhiluu(){return soluong_detienkhiluu;}
};

// Danh Mục Sách là struct duy nhất đc tương tác từ file khác
// với 5 hàm push, find, change_trangthai, change_vitri, get_soluong_detienkhiluu
// cấm tương tác với các struct còn lại
//-----------------------------//
// Tên đối tượng Danh_Muc_Sach
// vd: Danh_Muc_Sach dms;
//-----------------------------//
// Tên hàm và chức năng
// void push(string ; TrangThai ; string) : thêm 1 node vào danh mục sách
// nodedms* find(string) : tìm kiếm node theo mã sách, trả về con trỏ node nếu tìm thấy, trả về nullptr nếu không tìm thấy
// bool change_trangthai(nodedms* ; TrangThai) : thay đổi trạng thái
// bool change_vitri(nodedms* ; string) : thay đổi vị trí
// int get_soluong_detienkhiluu() : lấy số lượng sách đã được lưu
#include "DanhMucSach_impl.h"