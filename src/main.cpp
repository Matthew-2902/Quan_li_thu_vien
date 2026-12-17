#include<iostream>
#include<windows.h>
using namespace std;

#include "../include/DauSach/DauSach.h"
#include "../include/TheDocGia/TheDocGia.h"
// trong DauSach.h và DocGia.h đã include Danh_Muc_Sach.h và MuonTra.h
void Man_Hinh_QuanLyDauSach();
void Man_Hinh_QuanLyTheDocGia();
void Man_Hinh_Chinh();
int main()
{
    // Thiết lập bảng mã UTF-8 cho đầu vào và đầu ra
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}