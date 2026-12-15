#pragma once
#include <iostream>
#include <string>
using namespace std;

#include "../DanhMucSach/DanhMucSach.h"

const int MAX_DAUSACH=10000;
struct Nodell
{
    string data;
    Nodell* next;
    Nodell(string val):data(val)
    {
        next=nullptr;
    }
};

struct setll{
    Nodell*head=nullptr;
    void push(string val)
    {
        if(head == nullptr)
        {
            head = new Nodell(val);
            return ;
        }
        Nodell* current = head;
        while(current!=nullptr)
        {
            if(current->data==val)
            {return;}
            if(current->next == nullptr)
            {break;}
            current=current->next;
        }
        current->next=new Nodell(val);
    }
    string pop()
    {
        if(head==nullptr)
        {return"";}
        string val=head->data;
        Nodell*temp=head;
        head=head->next;
        delete temp;
        return val;
    }
    ~setll(){
        while(head!=nullptr)
    {
        pop();
    } 
    }

};
struct Dau_Sach
{
    string ISBN,Ten_Sach,Tac_Gia,The_Loai;
    int So_Trang,Nam_Xuat_Ban;
    int soluong=0,soluongmuon=0;
    Danh_Muc_Sach dms;
    string Ma_Sach_coban;

    Dau_Sach(string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban);
    void in();
    void nap_vao_table(table_Dau_Sach& tDS);// ch hoàn thành
    //----------------------//
    // tương tác với danh mục sách.
	void danhapsoluongsach(int n,string vitri);

};

struct Danh_Sach_Dau_Sach
{
    Dau_Sach* node[MAX_DAUSACH]={nullptr};
    int n=0;
    setll theloai;

    ~Danh_Sach_Dau_Sach();
    void sort();
    void push(string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban);
    void Nap_Danh_Sach_Dau_Sach_Vao_Table(table_Dau_Sach& tDS);
    void Nhan_Lai_Danh_Sach_Tu_Table(table_Dau_Sach& tDS );
    void nhaplientuc();

    void inds();
    void find(string Ten_Sach);

//---------------------- sửa đầu sách ----------------//
//---------------------- đề ko yêu cầu --------------//
};

#include "DauSach_impl.h"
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
