#pragma once
#include "../tabulate.hpp"
#include<vector>
#include<string>
using namespace tabulate;
using namespace std;

struct table_Dau_Sach
{
    vector<int> mangstt;
    Table Dau_Sach;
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
// tương tác với table_Dau_Sach.
// Chỉ đc dùng để tạo và thêm.
// hàm void push(string ISBN,string Ten_Sach,string Tac_Gia,
//             string The_Loai, int So_Trang,int Nam_Xuat_Ban)
#include "table_impl.h"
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