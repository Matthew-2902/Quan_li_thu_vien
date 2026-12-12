#pragma once
#include<string>
using namespace std;
// bang can so luong hang va cot
struct coordinate
{
	int x=0,y=0;
};
struct table
{
	int col,row;// row: hàng,col: cột
	string **data=nullptr;	// có kích thước rowxcol/dữ liệu trong các ô/ cấp phát động.
	int *col_widths=nullptr;	//mảng kích thước col// chiều rộng của một cột.
	string *headers=nullptr;	//mảng kích thước col // tiêu đề của từng cột.
	coordinate origin_xy;	// lát cần khởi tạo cả 2
	int current_row,current_col;// vi tri con tro hien tai
	
	// hàm khởi tạo và hàm hủy.
	// 1 khởi tạo và giải phóng
	table(int col,int row,coordinate origin_xy,int current_row,int current_col);
	~table();
	
	// 2 thay đổi bảng.
	void set_header(int c,string title);
	void set_data(int col,int rol, string val);
	void is_legal(int col,row);
	void get_data();
	
	// 3 thay đổi hiển thị.
	void in();
	void clr();
	void di_chuyen_o_dang_chon();
	void set_1_o();// chỉ thay đổi hiển thị trước khi đưa thay đổi vào data.
	void them_hang();// tương tự
	void xoa_hang();// tương tự
	

};
#include"table_src.h"