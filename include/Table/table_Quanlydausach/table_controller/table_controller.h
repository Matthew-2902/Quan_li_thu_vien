#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstddef>
#include <iostream>
#include <streambuf>
#include <string>
#include "../ve.h"

#ifdef _MSC_VER
#pragma comment(lib, "user32.lib")
#endif

struct table_Dau_Sach;
extern Danh_Sach_Dau_Sach Dau_Sach_Thu_Vien;

enum class TableAction
{
    Search,
    SortByName,
    GroupByCategory,
    Top10MostBorrowedBooks,
    Save,
    Delete_DS,
    Add_DS,
    Back
};

enum class Du_Lieu_Thay_Doi
{
    Tac_Gia,
    The_Loai,
    So_Trang,
    Nam_Xuat_Ban
};

struct cac_thay_doi
{
    int stt = 0;
    Du_Lieu_Thay_Doi dltd = Du_Lieu_Thay_Doi::Tac_Gia;
    std::string new_data;
};

struct ds_cac_thay_doi
{
    cac_thay_doi* arr = nullptr;
    int sothaydoi = 0;
    int cap = 0;

    ds_cac_thay_doi() {}

    ~ds_cac_thay_doi()
    {
        delete[] arr;
    }

    ds_cac_thay_doi(const ds_cac_thay_doi& other)
        : arr(other.sothaydoi > 0 ? new cac_thay_doi[other.sothaydoi] : nullptr),
          sothaydoi(other.sothaydoi),
          cap(other.sothaydoi)
    {
        for (int i = 0; i < sothaydoi; ++i)
        {
            arr[i] = other.arr[i];
        }
    }

    ds_cac_thay_doi& operator=(const ds_cac_thay_doi& other)
    {
        if (this != &other)
        {
            cac_thay_doi* new_arr = (other.sothaydoi > 0) ? new cac_thay_doi[other.sothaydoi] : nullptr;
            for (int i = 0; i < other.sothaydoi; ++i)
            {
                new_arr[i] = other.arr[i];
            }
            delete[] arr;
            arr = new_arr;
            sothaydoi = other.sothaydoi;
            cap = other.sothaydoi;
        }
        return *this;
    }

    void push(const cac_thay_doi& val)
    {
        if (sothaydoi == cap)
        {
            int new_cap = (cap == 0) ? 4 : cap * 2;
            cac_thay_doi* new_arr = new cac_thay_doi[new_cap];
            for (int i = 0; i < sothaydoi; ++i)
            {
                new_arr[i] = arr[i];
            }
            delete[] arr;
            arr = new_arr;
            cap = new_cap;
        }
        arr[sothaydoi++] = val;
    }

    void pop()
    {
        if (sothaydoi > 0)
        {
            --sothaydoi;
        }
    }

    void erase(int pos)
    {
        if (pos < 0 || pos >= sothaydoi) return;
        for (int i = pos; i + 1 < sothaydoi; ++i)
        {
            arr[i] = arr[i + 1];
        }
        --sothaydoi;
    }

    void clear()
    {
        sothaydoi = 0;
    }

    int size() const
    {
        return sothaydoi;
    }

    cac_thay_doi& operator[](int i)
    {
        return arr[i];
    }

    const cac_thay_doi& operator[](int i) const
    {
        return arr[i];
    }
};

enum class InputEventType
{
    Key,
    MouseWheel,
    MouseLeftDown,
    MouseMove,
    MouseLeftUp,
    Resize
};

struct KeyEventData
{
    InputEventType type = InputEventType::Key;
    WORD vk_code = 0;
    wchar_t unicode_char = 0;
    bool ctrl_pressed = false;
    int mouse_x = 0;
    int mouse_y = 0;
    int wheel_delta = 0;
    bool left_button_down = false;
    bool is_double_click = false;
};

struct TableController
{
    std::string timkiem;
    int stt_delete = -1;
    ds_cac_thay_doi ds_thay_doi;
    ve(int) thay_doi_rows; // Lưu dòng tương ứng trong bảng của từng thay đổi
    ds_cac_thay_doi ds_goc;
    ve(int) goc_rows;

    table_Dau_Sach* original_tb_ptr = nullptr;

    int viewport_left_x = 0;
    int viewport_top_y = 0;
    int view_w = 120;
    int view_h = 30;
    int content_w = 120;
    int buf_w = 120;
    int buf_h = 30;
    int table_max_w = 0;

    int scroll_y = 0;
    int total_visual_rows = 0;
    bool is_dragging_scrollbar = false;
    bool prev_left_btn_down = false;
    int last_click_row = -1;      // <-- THÊM 3 dòng này
    int last_click_col = -1;      // <--
    DWORD last_click_tick = 0;    // <--
    WORD default_attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    // cur_row = 0: hàng toolbar (col 0: Tìm kiếm, col 1: Các Thể Loại / Cách hiển thị)
    // cur_row >= 1: các hàng dữ liệu (col 0..5: dữ liệu, col 6: Xóa, col 7: Thêm, col 8: DMS)
    int cur_row = 1;
    int cur_col = 0;
    int last_drawn_row = -1;
    int last_drawn_col = -1;

    const int data_col_widths[6] = {15, 25, 20, 15, 10, 15};
    const int toolbar_col_widths[2] = {25, 25};
    const int total_data_cols = 6;

    // Nội dung bảng đã giữ màu (chỉ dùng ve(int) và std::wstring)
    std::wstring parsed_text;
    ve(int) parsed_attrs;
    ve(int) parsed_line_start;
    ve(int) parsed_line_len;

    // Ánh xạ các dòng hiển thị sau khi wrap theo bề rộng console
    ve(int) visual_src_start;
    ve(int) visual_src_len;
    ve(int) line_visual_start;

    // Bản đồ tọa độ thực tế của toolbar và từng hàng dữ liệu
    int toolbar_line = -1;
    ve(int) toolbar_bars;
    ve(int) data_row_lines;
    ve(int) data_row_heights;
    ve(int) data_row_bars_flat;

    // Tiện ích Console, UTF-8 & đếm dòng
    void gotoxy(int x, int y);
    void set_cursor_visible(bool visible);
    KeyEventData read_input_event();
    KeyEventData read_key_event();
    std::wstring utf8_to_wstring(const std::string& str) const;
    std::string wstring_to_utf8(const std::wstring& wstr) const;
    int count_lines(const std::string& s) const;

    // Chụp nội dung + màu gốc từ std::cout << tb.Dau_Sach và dựng bản đồ ô
    void capture_and_build_layout(table_Dau_Sach& tb);
    void build_visual_lines(int wrap_width);
    void refresh_layout_for_viewport();
    bool need_scrollbar() const;
    void get_scrollbar_metrics(int h, int& track_len, int& thumb_h, int& thumb_top, int& max_thumb_pos, int& max_scroll) const;
    void scroll_viewport_to(table_Dau_Sach& tb, int new_scroll);
    void scroll_from_track_y(table_Dau_Sach& tb, int rel_y);

    // Tọa độ & bắt sự kiện click cho các ô dữ liệu và 3 nút Xóa / Thêm / DMS
    int get_row_stt(table_Dau_Sach& tb, int row) const;
    bool get_row_buttons_pos(int row, int draw_content_w, int& out_btn_x, int& out_screen_y) const;
    int hit_test_row_buttons(int rel_x, int rel_y) const;
    bool hit_test_cell(table_Dau_Sach& tb, int rel_x, int rel_y, int& out_row, int& out_col) const;

    bool get_cell_bounds(int row, int col, int& line_idx, int& row_h, int& text_start_x, int& max_len) const;
    WORD sample_cell_attr(int line_idx, int text_start_x, int max_len) const;
    COORD get_cell_virtual_coord(table_Dau_Sach& tb, int row, int col) const;
    void write_virtual_span(int line_idx, int start_x, const std::wstring& text, WORD attr);
    void render_viewport();
    void focus_current_cell(table_Dau_Sach& tb, bool force_redraw = false);

    // Quản lý thay đổi tạm, hộp thoại Save? và đồng bộ khi Ctrl+S
    void record_change(table_Dau_Sach& tb, int row, int col, const std::string& old_utf8, const std::string& new_utf8);
    void discard_changes(table_Dau_Sach& temp_tb);
    bool restore_original_if_aliased(table_Dau_Sach& original_tb, bool rebuild = true);
    bool apply_changes_to_original(table_Dau_Sach& original_tb, bool rebuild = true);
    int ask_save_dialog(); // 1: OK (Lưu), 2: Xóa thay đổi, 0: Hủy
    bool ask_delete_dialog();
    void show_readonly_warning();

    // Bảng Danh Mục Sách (DMS) cho hàng đang chọn
    void show_dms_table(table_Dau_Sach& tb);

    // Menu xổ xuống ở ô Các Thể Loại (cur_row == 0, cur_col == 1)
    bool show_category_dropdown(table_Dau_Sach& tb, TableAction& out_action);

    // Chỉnh sửa ô tại chỗ
    bool edit_current_cell(table_Dau_Sach& tb, TableAction& out_action);

    // Xử lý phím/chuột; trả về true nếu phát sinh TableAction cần kết thúc run()
    bool handle_key_event(table_Dau_Sach& tb, const KeyEventData& ev, TableAction& out_action);
    bool handle_key(table_Dau_Sach& tb, TableAction& out_action);
    bool handle_input(table_Dau_Sach& tb, TableAction& out_action);
    TableAction run(table_Dau_Sach& original_tb);
};

#include "table_controller_impl.h"