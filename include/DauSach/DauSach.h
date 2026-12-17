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
             string The_Loai, int So_Trang,int Nam_Xuat_Ban,int soluong);// sau khi thêm đầu sách tự động tạo danh mục sách. mã sách đánh như quy chuẩn Tên viết tăt-ISBN-stt. nhớ cấp phát luôn dms.
    // hàm testing
    // void in();
    //-----------//
};

struct Danh_Sach_Dau_Sach
{
    Dau_Sach* node[MAX_DAUSACH]={nullptr};
    int n=0;
    setll theloai;

    ~Danh_Sach_Dau_Sach();
    bool delete_Dau_Sach(Dau_Sach*& ds);
    bool delete_Dau_Sach(int stt);
    void sort();
    void push(string ISBN,string Ten_Sach,string Tac_Gia,
             string The_Loai, int So_Trang,int Nam_Xuat_Ban,int soluong);
    
    Dau_Sach* get_ptr_Dau_Sach(int stt);
    string get_ISBN(int stt);
    string get_Ten_Sach(int stt);
    string get_Tac_Gia(int stt);
    string get_The_Loai(int stt);
    string get_So_Trang(int stt);
    string get_Nam_Xuat_Ban(int stt);
    string get_soluong(int stt);
    string get_soluongmuon(int stt);
    Danh_Muc_Sach* get_ptr_Danh_Muc_Sach(int stt);
    
    void find(string timkiem,int*& p_int,int& n);
    bool delete_Darray_find(int*& p_int);

    // thêm mới có thể xóa khi sai.
    void push_DSDS_to_table(table_Dau_Sach& tDS);
    void GroupByCategory_to_table(table_Dau_Sach& tBGC);
//---------------------- sửa đầu sách ----------------//
//---------------------- đề ko yêu cầu --------------//
};
// Danh Sách Đầu Sách gồm các đôi tượng đc phép tương tác từ bên ngoài.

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
//------------------------------------------------//

// Các Hàm của Đầu Sách được phép tương tác.
// Các Hàm của Đầu Sách được phép tương tác.
// Danh Sách Đầu Sách là struct duy nhất đc tương tác từ file khác
// cấm tương tác trực tiếp với các struct còn lại (Nodell, setll, Dau_Sach)
//-----------------------------//
// Tên đối tượng Danh_Sach_Dau_Sach
// vd: Danh_Sach_Dau_Sach dsds;
//-----------------------------//
// Tên hàm và chức năng
// void push(string ISBN, string Ten_Sach, string Tac_Gia, string The_Loai, int So_Trang, int Nam_Xuat_Ban, int soluong) : thêm 1 đầu sách mới (tự sinh danh mục sách và tự sắp xếp theo tên sách)
// bool delete_Dau_Sach(Dau_Sach*& ds) : xóa 1 đầu sách (chỉ xóa được khi soluongmuon == 0), trả về true nếu xóa thành công, false nếu thất bại
// bool delete_Dau_Sach(int stt) : xóa 1 đầu sách theo chỉ số stt (chỉ xóa được khi stt hợp lệ và soluongmuon == 0), trả về true nếu xóa thành công, false nếu thất bại
// void sort() : sắp xếp danh sách đầu sách tăng dần theo tên sách
// Dau_Sach* get_ptr_Dau_Sach(int stt) : lấy con trỏ đầu sách tại vị trí stt (trả về nullptr nếu stt không hợp lệ)
// Danh_Muc_Sach* get_ptr_Danh_Muc_Sach(int stt) : lấy con trỏ danh mục sách của đầu sách tại vị trí stt (trả về nullptr nếu không hợp lệ)
// string get_ISBN(int stt) : lấy mã ISBN tại vị trí stt (trả về "" nếu không hợp lệ)
// string get_Ten_Sach(int stt) : lấy tên sách tại vị trí stt
// string get_Tac_Gia(int stt) : lấy tác giả tại vị trí stt
// string get_The_Loai(int stt) : lấy thể loại tại vị trí stt
// string get_So_Trang(int stt) : lấy số trang (dạng string) tại vị trí stt
// string get_Nam_Xuat_Ban(int stt) : lấy năm xuất bản (dạng string) tại vị trí stt
// string get_soluong(int stt) : lấy tổng số lượng sách (dạng string) tại vị trí stt
// string get_soluongmuon(int stt) : lấy số lượng sách đang mượn (dạng string) tại vị trí stt
// void find(string timkiem, int*& p_int, int& n) : tìm kiếm đầu sách theo mã sách / tên sách / ISBN / thể loại; trả về mảng động chứa các chỉ số stt qua p_int và số lượng kết quả qua n
// bool delete_Darray_find(int*& p_int) : giải phóng mảng động p_int sau khi dùng xong hàm find
//------------------------------------------------//