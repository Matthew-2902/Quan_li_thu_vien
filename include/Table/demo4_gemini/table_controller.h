#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;
#include "table.h"

// Các ngoại lệ ném ra ngoài khi dừng kiểm soát bảng
struct Search
{
    string keyword;
    Search(const string& kw = "") : keyword(kw) {}
};

struct GroupByCategory {};
struct SelectCategory {};
struct Top10MostBorrowedBooks {};

struct KeyEventData
{
    WORD vk_code = 0;
    wchar_t unicode_char = 0;
    bool ctrl_pressed = false;
};

struct TableController
{
    short origin_x = 0;
    short origin_y = 0;

    // Bảng tạm lưu mọi thay đổi trước khi bấm Ctrl+S hoặc F2 để lưu vào bảng gốc
    table_Dau_Sach temp_tb;
    bool has_unsaved_changes = false;

    // cur_row = 0: hàng toolbar (col 0: Tìm Kiếm, col 1: Cách Hiển Thị)
    // cur_row >= 1: các hàng dữ liệu trong data (col 0..5: 6 cột, col 6: chữ Xóa)
    int cur_row = 1;
    int cur_col = 0;

    short old_btn_x = -1;
    short old_btn_y = -1;
    int last_end_y = 0;

    const int data_col_widths[6] = {15, 25, 20, 15, 10, 15};
    const int toolbar_col_widths[2] = {25, 25};
    const int total_data_cols = 6;

    // Tiện ích Console, bàn phím & UTF-8
    void gotoxy(short x, short y);
    void set_cursor_visible(bool visible);
    void write_wide_text(const wstring& text);
    KeyEventData read_key_event();
    wstring utf8_to_wstring(const string& str);
    string wstring_to_utf8(const wstring& wstr);
    vector<string> split_lines(const string& s);

    // Sao chép dữ liệu độc lập giữa bảng gốc và bảng tạm
    void copy_table_data(table_Dau_Sach& src, table_Dau_Sach& dst);

    // Tính tọa độ màn hình và chiều cao nội dung chính xác của ô (row, col)
    COORD get_cell_coord(table_Dau_Sach& tb, int row, int col);
    int get_row_content_lines(table_Dau_Sach& tb, int row);

    // Xóa sạch bảng cũ, in lại bảng mới và hiển thị dòng trạng thái dưới đáy
    void redraw_table(table_Dau_Sach& tb);
    void show_status(const string& msg, WORD color);

    // Hiển thị / Xóa chữ "Xóa" bên phải hàng đang chọn
    void draw_delete_label(int row, bool focused = false);
    void clear_old_delete_label();

    // Hộp thoại Windows xác nhận xóa, sửa trực tiếp tại chỗ, xóa hàng và lưu bảng tạm -> bảng gốc
    bool confirm_delete_row();
    void edit_current_cell(table_Dau_Sach& original_tb);
    void delete_current_row();
    void commit_to_original(table_Dau_Sach& original_tb);

    // Bắt phím điều hướng & thao tác
    int handle_key(table_Dau_Sach& original_tb);
    void run(table_Dau_Sach& original_tb);
};

#include "table_controller_impl.h"