#pragma once

static table_Dau_Sach g_initial_tb_backup;
static bool g_ctrl_z_reset_requested = false;

static void cleanup_controller_resources(TableController& ctrl)
{
    ctrl.clear_old_delete_label();
    ctrl.temp_tb = table_Dau_Sach();
    ctrl.has_unsaved_changes = false;
    g_initial_tb_backup = table_Dau_Sach();
    g_ctrl_z_reset_requested = false;
    ctrl.gotoxy(ctrl.origin_x, static_cast<short>(ctrl.last_end_y + 1));
    ctrl.set_cursor_visible(true);
}

static void handle_display_mode_dropdown(TableController& ctrl, table_Dau_Sach& original_tb, short box_left_x, short cell_y, short text_start_x, int max_len)
{
    const vector<string> options = {
        "Tên Sách tăng dần",
        "Theo thể loại",
        "Chọn thể loại",
        "Top 10 mượn nhiều nhất"
    };

    const int option_count = static_cast<int>(options.size());
    const int inner_w = 26;
    const short box_w = inner_w + 2;              // +--------------------------+
    const short box_h = option_count * 2 + 1;     // 4 ô kèm đường kẻ ngang phân cách
    const short top_y = static_cast<short>(cell_y + 1);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    // Lưu lại vùng màn hình bên dưới ô Cách Hiển Thị để khôi phục nguyên vẹn sau khi chọn xong
    vector<CHAR_INFO> saved_buf(box_w * box_h);
    COORD buf_size = {box_w, box_h};
    COORD buf_coord = {0, 0};
    SMALL_RECT read_region = {
        box_left_x,
        top_y,
        static_cast<short>(box_left_x + box_w - 1),
        static_cast<short>(top_y + box_h - 1)
    };
    ReadConsoleOutputW(hOut, saved_buf.data(), buf_size, buf_coord, &read_region);

    // Xác định mục đang được chọn mặc định dựa trên chữ hiện tại trong ô Cách Hiển Thị
    int selected_idx = 0;
    string cur_mode = ctrl.temp_tb.toolbar[0][1].get_text();
    for (int i = 0; i < option_count; ++i)
    {
        if (cur_mode == options[i])
        {
            selected_idx = i;
            break;
        }
    }

    auto render_menu = [&]()
    {
        wstring border_line = L"+" + wstring(inner_w, L'-') + L"+";
        ctrl.set_cursor_visible(false);

        for (int i = 0; i < option_count; ++i)
        {
            short border_y = static_cast<short>(top_y + i * 2);
            short item_y = static_cast<short>(border_y + 1);

            SetConsoleTextAttribute(hOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
            ctrl.gotoxy(box_left_x, border_y);
            ctrl.write_wide_text(border_line);

            wstring prefix = (i == selected_idx) ? L"> " : L"  ";
            wstring w_opt = prefix + ctrl.utf8_to_wstring(options[i]);
            if (static_cast<int>(w_opt.size()) < inner_w)
            {
                w_opt += wstring(inner_w - static_cast<int>(w_opt.size()), L' ');
            }

            ctrl.gotoxy(box_left_x, item_y);
            ctrl.write_wide_text(L"|");

            if (i == selected_idx)
            {
                SetConsoleTextAttribute(hOut, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            }
            else
            {
                SetConsoleTextAttribute(hOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
            }
            ctrl.write_wide_text(w_opt);

            SetConsoleTextAttribute(hOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
            ctrl.write_wide_text(L"|");
        }

        ctrl.gotoxy(box_left_x, static_cast<short>(top_y + option_count * 2));
        ctrl.write_wide_text(border_line);

        short cursor_y = static_cast<short>(top_y + selected_idx * 2 + 1);
        ctrl.gotoxy(static_cast<short>(box_left_x + 1), cursor_y);
        ctrl.set_cursor_visible(true);
    };

    render_menu();

    bool confirmed = false;
    while (true)
    {
        KeyEventData ev = ctrl.read_key_event();

        if ((ev.ctrl_pressed && ev.vk_code == 'Z') || ev.unicode_char == 26)
        {
            WriteConsoleOutputW(hOut, saved_buf.data(), buf_size, buf_coord, &read_region);
            g_ctrl_z_reset_requested = true;
            return;
        }

        if (ev.vk_code == VK_UP)
        {
            selected_idx = (selected_idx - 1 + option_count) % option_count;
            render_menu();
        }
        else if (ev.vk_code == VK_DOWN)
        {
            selected_idx = (selected_idx + 1) % option_count;
            render_menu();
        }
        else if (ev.vk_code == VK_RETURN || ev.unicode_char == L'\r' || ev.unicode_char == L'\n')
        {
            confirmed = true;
            break;
        }
        else if (ev.vk_code == VK_ESCAPE)
        {
            confirmed = false;
            break;
        }
    }

    // Khôi phục lại nguyên trạng phần bảng bên dưới menu
    WriteConsoleOutputW(hOut, saved_buf.data(), buf_size, buf_coord, &read_region);

    if (!confirmed)
    {
        COORD p = ctrl.get_cell_coord(ctrl.temp_tb, 0, 1);
        ctrl.gotoxy(p.X, p.Y);
        ctrl.set_cursor_visible(true);
        return;
    }

    // Cập nhật chữ của lựa chọn vào ô Cách Hiển Thị
    string chosen_text = options[selected_idx];
    ctrl.temp_tb.toolbar[0][1].set_text(chosen_text);
    original_tb.toolbar[0][1].set_text(chosen_text);

    wstring w_chosen = ctrl.utf8_to_wstring(chosen_text);
    if (static_cast<int>(w_chosen.size()) > max_len)
    {
        w_chosen = w_chosen.substr(0, max_len);
    }
    int pad_left = (max_len - static_cast<int>(w_chosen.size())) / 2;
    ctrl.gotoxy(text_start_x, cell_y);
    ctrl.write_wide_text(wstring(max_len, L' '));
    ctrl.gotoxy(static_cast<short>(text_start_x + pad_left), cell_y);
    ctrl.write_wide_text(w_chosen);

    // Lựa chọn đầu tiên (Tên Sách tăng dần) là lựa chọn mặc định -> không ném ngoại lệ
    if (selected_idx == 0)
    {
        ctrl.show_status("[Hiển thị] Đã chọn: Tên Sách tăng dần (Mặc định)", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        COORD p = ctrl.get_cell_coord(ctrl.temp_tb, 0, 1);
        ctrl.gotoxy(p.X, p.Y);
        ctrl.set_cursor_visible(true);
        return;
    }

    // Các lựa chọn còn lại -> dọn dẹp bộ nhớ tạm, dừng kiểm soát và ném ngoại lệ tương ứng
    cleanup_controller_resources(ctrl);
    if (selected_idx == 1)
    {
        throw GroupByCategory{};
    }
    else if (selected_idx == 2)
    {
        throw SelectCategory{};
    }
    else
    {
        throw Top10MostBorrowedBooks{};
    }
}

void TableController::gotoxy(short x, short y)
{
    COORD pos = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void TableController::set_cursor_visible(bool visible)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = visible;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void TableController::write_wide_text(const wstring& text)
{
    if (text.empty()) return;
    DWORD written = 0;
    WriteConsoleW(GetStdHandle(STD_OUTPUT_HANDLE), text.c_str(), static_cast<DWORD>(text.size()), &written, nullptr);
}

KeyEventData TableController::read_key_event()
{
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD ir;
    DWORD events_read = 0;

    while (true)
    {
        if (ReadConsoleInputW(hIn, &ir, 1, &events_read) && events_read > 0)
        {
            if (ir.EventType == KEY_EVENT && ir.Event.KeyEvent.bKeyDown)
            {
                WORD vk = ir.Event.KeyEvent.wVirtualKeyCode;
                wchar_t ch = ir.Event.KeyEvent.uChar.UnicodeChar;
                bool ctrl = (ir.Event.KeyEvent.dwControlKeyState & (LEFT_CTRL_PRESSED | RIGHT_CTRL_PRESSED)) != 0;

                if (vk == VK_SHIFT || vk == VK_CONTROL || vk == VK_MENU ||
                    vk == VK_CAPITAL || vk == VK_NUMLOCK || vk == VK_SCROLL)
                {
                    continue;
                }
                return {vk, ch, ctrl};
            }
        }
    }
}

wstring TableController::utf8_to_wstring(const string& str)
{
    if (str.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), static_cast<int>(str.size()), nullptr, 0);
    wstring wstr(len, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), static_cast<int>(str.size()), &wstr[0], len);
    return wstr;
}

string TableController::wstring_to_utf8(const wstring& wstr)
{
    if (wstr.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), nullptr, 0, nullptr, nullptr);
    string str(len, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), &str[0], len, nullptr, nullptr);
    return str;
}

vector<string> TableController::split_lines(const string& s)
{
    vector<string> lines;
    string current;
    for (size_t i = 0; i < s.size(); ++i)
    {
        if (s[i] == '\n')
        {
            lines.push_back(current);
            current.clear();
        }
        else if (s[i] != '\r')
        {
            current.push_back(s[i]);
        }
    }
    lines.push_back(current);
    return lines;
}

void TableController::copy_table_data(table_Dau_Sach& src, table_Dau_Sach& dst)
{
    dst.title = Table();
    dst.set_title();

    dst.toolbar = Table();
    dst.set_toolbar();
    if (src.toolbar.size() > 0)
    {
        dst.toolbar[0][0].set_text(src.toolbar[0][0].get_text());
        dst.toolbar[0][1].set_text(src.toolbar[0][1].get_text());
    }

    dst.data = Table();
    dst.set_data();
    int total_rows = static_cast<int>(src.data.size());
    for (int r = 1; r < total_rows; ++r)
    {
        dst.data.add_row({
            src.data[r][0].get_text(),
            src.data[r][1].get_text(),
            src.data[r][2].get_text(),
            src.data[r][3].get_text(),
            src.data[r][4].get_text(),
            src.data[r][5].get_text()
        });
    }

    dst.set_Dau_Sach();
    dst.merge();
}

COORD TableController::get_cell_coord(table_Dau_Sach& tb, int row, int col)
{
    int title_lines = static_cast<int>(split_lines(tb.title.str()).size());

    // Hàng toolbar (row == 0): đặt con trỏ ở giữa ô
    if (row == 0)
    {
        short x = origin_x + 3;
        int target_c = (col >= 2) ? 1 : col;
        for (int c = 0; c < target_c; ++c)
        {
            x += toolbar_col_widths[c] + 1;
        }
        x += static_cast<short>((toolbar_col_widths[target_c] - 2) / 2);
        short y = static_cast<short>(origin_y + title_lines + 1);
        return {x, y};
    }

    // Bảng data (row >= 1)
    int toolbar_lines = static_cast<int>(split_lines(tb.toolbar.str()).size());
    vector<string> data_lines = split_lines(tb.data.str());

    vector<int> border_indices;
    for (int i = 0; i < static_cast<int>(data_lines.size()); ++i)
    {
        if (data_lines[i].size() >= 2 && data_lines[i][0] == '+' && data_lines[i][1] == '-')
        {
            border_indices.push_back(i);
        }
    }

    int data_row_offset = (row < static_cast<int>(border_indices.size()))
                          ? (border_indices[row] + 1)
                          : (row * 2 + 1);

    short y = static_cast<short>(origin_y + title_lines + toolbar_lines + data_row_offset);

    if (col >= total_data_cols)
    {
        return {static_cast<short>(origin_x + 110), y};
    }

    short x = origin_x + 3;
    for (int c = 0; c < col; ++c)
    {
        x += data_col_widths[c] + 1;
    }

    return {x, y};
}

int TableController::get_row_content_lines(table_Dau_Sach& tb, int row)
{
    if (row <= 0) return 1;

    vector<string> data_lines = split_lines(tb.data.str());
    vector<int> border_indices;
    for (int i = 0; i < static_cast<int>(data_lines.size()); ++i)
    {
        if (data_lines[i].size() >= 2 && data_lines[i][0] == '+' && data_lines[i][1] == '-')
        {
            border_indices.push_back(i);
        }
    }

    if (row + 1 < static_cast<int>(border_indices.size()))
    {
        int lines = border_indices[row + 1] - border_indices[row] - 1;
        return (lines >= 1) ? lines : 1;
    }

    return 1;
}

void TableController::show_status(const string& msg, WORD color)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    short status_y = static_cast<short>(last_end_y);

    gotoxy(origin_x, status_y);
    cout << string(120, ' ');

    SetConsoleTextAttribute(hConsole, color);
    gotoxy(origin_x + 1, status_y);
    cout << msg;
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void TableController::redraw_table(table_Dau_Sach& tb)
{
    clear_old_delete_label();
    set_cursor_visible(false);

    for (int y = origin_y; y <= last_end_y + 1; ++y)
    {
        gotoxy(origin_x, static_cast<short>(y));
        cout << string(125, ' ');
    }

    tb.set_Dau_Sach();
    tb.merge();

    gotoxy(origin_x, origin_y);
    cout << tb.Dau_Sach << "\n";

    last_end_y = origin_y + static_cast<int>(split_lines(tb.Dau_Sach.str()).size());
}

void TableController::clear_old_delete_label()
{
    if (old_btn_x < 0 || old_btn_y < 0) return;

    gotoxy(old_btn_x, old_btn_y);
    cout << "      ";
    old_btn_x = -1;
    old_btn_y = -1;
}

void TableController::draw_delete_label(int row, bool focused)
{
    clear_old_delete_label();

    int total_rows = static_cast<int>(temp_tb.data.size());
    if (row < 1 || row >= total_rows) return;

    short btn_x = origin_x + 110;
    COORD row_pos = get_cell_coord(temp_tb, row, 0);
    short btn_y = row_pos.Y;

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (focused)
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
    }
    else
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED);
    }

    gotoxy(btn_x, btn_y);
    cout << "Xóa";

    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    old_btn_x = btn_x;
    old_btn_y = btn_y;
}

bool TableController::confirm_delete_row()
{
    int total_rows = static_cast<int>(temp_tb.data.size());
    if (cur_row < 1 || cur_row >= total_rows) return false;

    string isbn = temp_tb.data[cur_row][0].get_text();
    string ten_sach = temp_tb.data[cur_row][1].get_text();

    wstring w_title = utf8_to_wstring("Cảnh báo xác nhận xóa");
    wstring w_msg = utf8_to_wstring(
        "Bạn có thật sự muốn xóa đầu sách này không?\n\n"
        "ISBN: " + isbn + "\n"
        "Tên sách: " + ten_sach
    );

    HWND hWnd = GetConsoleWindow();
    int choice = MessageBoxW(
        hWnd,
        w_msg.c_str(),
        w_title.c_str(),
        MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2
    );

    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
    return (choice == IDYES);
}

void TableController::edit_current_cell(table_Dau_Sach& original_tb)
{
    COORD pos = get_cell_coord(temp_tb, cur_row, cur_col);
    int col_w = (cur_row == 0) ? toolbar_col_widths[cur_col] : data_col_widths[cur_col];
    int max_len = col_w - 2;
    int content_lines = get_row_content_lines(temp_tb, cur_row);

    string old_utf8 = (cur_row == 0)
                      ? temp_tb.toolbar[0][cur_col].get_text()
                      : temp_tb.data[cur_row][cur_col].get_text();

    // Tính tọa độ mép trái chuẩn của ô để dò chính xác ký tự '|' trên Console
    short base_left_x = origin_x + 3;
    if (cur_row == 0)
    {
        for (int c = 0; c < cur_col && c < 2; ++c) base_left_x += toolbar_col_widths[c] + 1;
    }
    else
    {
        for (int c = 0; c < cur_col && c < total_data_cols; ++c) base_left_x += data_col_widths[c] + 1;
    }

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    short text_start_x = base_left_x;
    short border_left_x = static_cast<short>(base_left_x - 2);
    short scan_start_x = (base_left_x >= 3) ? static_cast<short>(base_left_x - 3) : 0;
    vector<wchar_t> border_probe(6, L' ');
    DWORD read_cnt = 0;
    if (ReadConsoleOutputCharacterW(hOut, border_probe.data(), 6, {scan_start_x, pos.Y}, &read_cnt))
    {
        for (DWORD i = 0; i < read_cnt; ++i)
        {
            if (border_probe[i] == L'|')
            {
                border_left_x = static_cast<short>(scan_start_x + i);
                text_start_x = static_cast<short>(border_left_x + 2);
                break;
            }
        }
    }

    // Nếu là ô Cách Hiển Thị (cur_row == 0 && cur_col == 1) -> mở danh sách 4 lựa chọn
    if (cur_row == 0 && cur_col == 1)
    {
        handle_display_mode_dropdown(*this, original_tb, border_left_x, pos.Y, text_start_x, max_len);
        return;
    }

    // Trường hợp đặc biệt: Ô Tìm Kiếm (cur_row == 0 && cur_col == 0) -> xóa chữ cũ, nhập căn giữa
    bool is_search_box = (cur_row == 0 && cur_col == 0);
    wstring w_val = L"";

    if (is_search_box)
    {
        gotoxy(text_start_x, pos.Y);
        write_wide_text(wstring(max_len, L' '));
        gotoxy(static_cast<short>(text_start_x + max_len / 2), pos.Y);
        set_cursor_visible(true);
    }
    else
    {
        vector<wchar_t> cell_buf(max_len, L' ');
        ReadConsoleOutputCharacterW(hOut, cell_buf.data(), static_cast<DWORD>(max_len), {text_start_x, pos.Y}, &read_cnt);

        int visual_end = static_cast<int>(read_cnt);
        while (visual_end > 0 && cell_buf[visual_end - 1] == L' ')
        {
            visual_end--;
        }

        w_val.assign(cell_buf.begin(), cell_buf.begin() + visual_end);
        if (w_val.empty() && !old_utf8.empty())
        {
            w_val = utf8_to_wstring(old_utf8);
            if (static_cast<int>(w_val.size()) > max_len)
            {
                w_val = w_val.substr(0, max_len);
            }
        }

        if (content_lines > 1)
        {
            for (int line = 1; line < content_lines; ++line)
            {
                gotoxy(text_start_x, static_cast<short>(pos.Y + line));
                write_wide_text(wstring(max_len, L' '));
            }
        }

        gotoxy(static_cast<short>(text_start_x + w_val.size()), pos.Y);
        set_cursor_visible(true);
    }

    bool cancelled = false;
    bool trigger_save_now = false;

    while (true)
    {
        KeyEventData ev = read_key_event();

        if ((ev.ctrl_pressed && ev.vk_code == 'Z') || ev.unicode_char == 26)
        {
            g_ctrl_z_reset_requested = true;
            return;
        }

        if (!is_search_box && ((ev.ctrl_pressed && (ev.vk_code == 'S' || ev.unicode_char == 19)) || ev.vk_code == VK_F2))
        {
            trigger_save_now = true;
            break;
        }

        if (ev.vk_code == VK_RETURN || ev.unicode_char == L'\r' || ev.unicode_char == L'\n')
        {
            break;
        }
        else if (ev.vk_code == VK_ESCAPE)
        {
            cancelled = true;
            break;
        }
        else if (ev.vk_code == VK_BACK || ev.unicode_char == L'\b')
        {
            if (!w_val.empty())
            {
                w_val.pop_back();
                if (is_search_box)
                {
                    int pad_left = (max_len - static_cast<int>(w_val.size())) / 2;
                    gotoxy(text_start_x, pos.Y);
                    write_wide_text(wstring(max_len, L' '));
                    gotoxy(static_cast<short>(text_start_x + pad_left), pos.Y);
                    write_wide_text(w_val);
                    gotoxy(static_cast<short>(text_start_x + pad_left + w_val.size()), pos.Y);
                }
                else
                {
                    short del_x = static_cast<short>(text_start_x + w_val.size());
                    gotoxy(del_x, pos.Y);
                    write_wide_text(L" ");
                    gotoxy(del_x, pos.Y);
                }
            }
        }
        else if (ev.vk_code == VK_UP || ev.vk_code == VK_DOWN ||
                 ev.vk_code == VK_LEFT || ev.vk_code == VK_RIGHT)
        {
            // Bỏ qua phím mũi tên khi đang nhập chữ
        }
        else if (!ev.ctrl_pressed && ev.unicode_char >= 32)
        {
            if (static_cast<int>(w_val.size()) < max_len)
            {
                w_val.push_back(ev.unicode_char);
                if (is_search_box)
                {
                    int pad_left = (max_len - static_cast<int>(w_val.size())) / 2;
                    gotoxy(text_start_x, pos.Y);
                    write_wide_text(wstring(max_len, L' '));
                    gotoxy(static_cast<short>(text_start_x + pad_left), pos.Y);
                    write_wide_text(w_val);
                    gotoxy(static_cast<short>(text_start_x + pad_left + w_val.size()), pos.Y);
                }
                else
                {
                    short char_x = static_cast<short>(text_start_x + w_val.size() - 1);
                    gotoxy(char_x, pos.Y);
                    write_wide_text(wstring(1, ev.unicode_char));
                }
            }
        }
    }

    if (!cancelled)
    {
        string final_utf8 = wstring_to_utf8(w_val);
        if (is_search_box)
        {
            // Lưu chuỗi tìm kiếm vào bảng cũ (original_tb) trước khi hủy kiểm soát và ném ngoại lệ Search
            original_tb.toolbar[0][0].set_text(final_utf8);

            int pad_left = (max_len - static_cast<int>(w_val.size())) / 2;
            gotoxy(text_start_x, pos.Y);
            write_wide_text(wstring(max_len, L' '));
            gotoxy(static_cast<short>(text_start_x + pad_left), pos.Y);
            write_wide_text(w_val);

            // Hủy toàn bộ bộ nhớ tạm của controller, dừng kiểm soát và ném ngoại lệ Search ngay lập tức
            cleanup_controller_resources(*this);
            throw Search(final_utf8);
        }
        else
        {
            temp_tb.data[cur_row][cur_col].set_text(final_utf8);
        }

        has_unsaved_changes = true;

        if (trigger_save_now)
        {
            commit_to_original(original_tb);
            return;
        }

        show_status("[Bảng tạm] Đã sửa - Ctrl+S/F2: Lưu | Ctrl+Z: Làm lại từ đầu", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    }
    else
    {
        wstring orig_w = utf8_to_wstring(old_utf8);
        if (static_cast<int>(orig_w.size()) > max_len)
        {
            orig_w = orig_w.substr(0, max_len);
        }
        gotoxy(text_start_x, pos.Y);
        write_wide_text(wstring(max_len, L' '));
        if (cur_row == 0)
        {
            int pad_left = (max_len - static_cast<int>(orig_w.size())) / 2;
            gotoxy(static_cast<short>(text_start_x + pad_left), pos.Y);
        }
        else
        {
            gotoxy(text_start_x, pos.Y);
        }
        write_wide_text(orig_w);
    }

    COORD p = get_cell_coord(temp_tb, cur_row, cur_col);
    gotoxy(p.X, p.Y);
    set_cursor_visible(true);
}

void TableController::delete_current_row()
{
    int total_rows = static_cast<int>(temp_tb.data.size());
    if (cur_row < 1 || cur_row >= total_rows) return;

    if (!confirm_delete_row())
    {
        show_status("[Đã hủy] Giữ nguyên đầu sách.", FOREGROUND_INTENSITY);
        if (cur_col == total_data_cols && old_btn_x >= 0)
        {
            gotoxy(old_btn_x, old_btn_y);
        }
        else
        {
            COORD p = get_cell_coord(temp_tb, cur_row, cur_col);
            gotoxy(p.X, p.Y);
        }
        set_cursor_visible(true);
        return;
    }

    vector<vector<string>> remaining;
    for (int r = 1; r < total_rows; ++r)
    {
        if (r == cur_row) continue;
        vector<string> row_cells;
        for (int c = 0; c < total_data_cols; ++c)
        {
            row_cells.push_back(temp_tb.data[r][c].get_text());
        }
        remaining.push_back(row_cells);
    }

    temp_tb.data = Table();
    temp_tb.set_data();
    for (size_t i = 0; i < remaining.size(); ++i)
    {
        temp_tb.data.add_row({
            remaining[i][0], remaining[i][1], remaining[i][2],
            remaining[i][3], remaining[i][4], remaining[i][5]
        });
    }

    redraw_table(temp_tb);

    has_unsaved_changes = true;
    show_status("[Bảng tạm] Đã xóa hàng - Ctrl+S/F2: Lưu | Ctrl+Z: Làm lại từ đầu", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    int new_total = static_cast<int>(temp_tb.data.size());
    if (new_total <= 1)
    {
        cur_row = 0;
        cur_col = 0;
    }
    else
    {
        if (cur_row >= new_total) cur_row = new_total - 1;
        cur_col = 0;
        draw_delete_label(cur_row, false);
    }

    COORD p = get_cell_coord(temp_tb, cur_row, cur_col);
    gotoxy(p.X, p.Y);
    set_cursor_visible(true);
}

void TableController::commit_to_original(table_Dau_Sach& original_tb)
{
    copy_table_data(temp_tb, original_tb);
    has_unsaved_changes = false;

    redraw_table(original_tb);

    show_status("[Đã lưu] Đã xóa bảng cũ, cập nhật và in lại bảng gốc mới!", FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    int total_rows = static_cast<int>(original_tb.data.size());
    if (cur_row >= 1 && total_rows > 1)
    {
        bool focused = (cur_col == total_data_cols);
        draw_delete_label(cur_row, focused);
        if (focused)
        {
            gotoxy(old_btn_x, old_btn_y);
            set_cursor_visible(true);
            return;
        }
    }

    COORD p = get_cell_coord(original_tb, cur_row, cur_col);
    gotoxy(p.X, p.Y);
    set_cursor_visible(true);
}

int TableController::handle_key(table_Dau_Sach& original_tb)
{
    int total_rows = static_cast<int>(temp_tb.data.size());
    KeyEventData ev = read_key_event();

    if ((ev.ctrl_pressed && ev.vk_code == 'Z') || ev.unicode_char == 26)
    {
        return 5;
    }

    // Nhấn Ctrl + F -> Di chuyển thẳng tới ô Tìm Kiếm
    if ((ev.ctrl_pressed && ev.vk_code == 'F') || ev.unicode_char == 6)
    {
        cur_row = 0;
        cur_col = 0;
        clear_old_delete_label();
        COORD p = get_cell_coord(temp_tb, 0, 0);
        gotoxy(p.X, p.Y);
        return 1;
    }

    if ((ev.ctrl_pressed && (ev.vk_code == 'S' || ev.unicode_char == 19)) || ev.vk_code == VK_F2)
    {
        commit_to_original(original_tb);
        return 4;
    }

    if (ev.vk_code == VK_UP)
    {
        if (cur_row > 1)
        {
            cur_row--;
            if (cur_col == total_data_cols) cur_col = total_data_cols - 1;
            draw_delete_label(cur_row, false);
        }
        else if (cur_row == 1)
        {
            cur_row = 0;
            if (cur_col > 1) cur_col = 1;
            clear_old_delete_label();
        }
        COORD p = get_cell_coord(temp_tb, cur_row, cur_col);
        gotoxy(p.X, p.Y);
        return 1;
    }
    else if (ev.vk_code == VK_DOWN)
    {
        if (cur_row == 0 && total_rows > 1)
        {
            cur_row = 1;
            draw_delete_label(cur_row, false);
        }
        else if (cur_row >= 1 && cur_row < total_rows - 1)
        {
            cur_row++;
            if (cur_col == total_data_cols) cur_col = total_data_cols - 1;
            draw_delete_label(cur_row, false);
        }
        COORD p = get_cell_coord(temp_tb, cur_row, cur_col);
        gotoxy(p.X, p.Y);
        return 1;
    }
    else if (ev.vk_code == VK_LEFT)
    {
        if (cur_col > 0)
        {
            bool was_on_delete = (cur_row >= 1 && cur_col == total_data_cols);
            cur_col--;
            if (was_on_delete)
            {
                draw_delete_label(cur_row, false);
            }
        }
        COORD p = get_cell_coord(temp_tb, cur_row, cur_col);
        gotoxy(p.X, p.Y);
        return 1;
    }
    else if (ev.vk_code == VK_RIGHT)
    {
        int max_col = (cur_row == 0) ? 1 : total_data_cols;
        if (cur_col < max_col)
        {
            cur_col++;
        }

        if (cur_row >= 1 && cur_col == total_data_cols)
        {
            draw_delete_label(cur_row, true);
            gotoxy(old_btn_x, old_btn_y);
            return 1;
        }

        COORD p = get_cell_coord(temp_tb, cur_row, cur_col);
        gotoxy(p.X, p.Y);
        return 1;
    }
    else if (ev.vk_code == VK_DELETE)
    {
        if (cur_row >= 1)
        {
            delete_current_row();
            return 3;
        }
    }
    else if (ev.vk_code == VK_RETURN || ev.unicode_char == L'\r' || ev.unicode_char == L'\n')
    {
        if (cur_row >= 1 && cur_col == total_data_cols)
        {
            delete_current_row();
            return 3;
        }
        edit_current_cell(original_tb);
        if (g_ctrl_z_reset_requested)
        {
            g_ctrl_z_reset_requested = false;
            return 5;
        }
        return 2;
    }
    else if (ev.vk_code == VK_ESCAPE)
    {
        return 0;
    }

    return -1;
}

void TableController::run(table_Dau_Sach& original_tb)
{
    copy_table_data(original_tb, g_initial_tb_backup);
    last_end_y = origin_y + static_cast<int>(split_lines(original_tb.Dau_Sach.str()).size());

    bool need_full_reset = false;

    while (true)
    {
        if (need_full_reset)
        {
            copy_table_data(g_initial_tb_backup, original_tb);
            copy_table_data(g_initial_tb_backup, temp_tb);
            has_unsaved_changes = false;
            redraw_table(temp_tb);
        }
        else
        {
            copy_table_data(g_initial_tb_backup, temp_tb);
            has_unsaved_changes = false;
        }

        int total_rows = static_cast<int>(temp_tb.data.size());
        if (total_rows > 1)
        {
            cur_row = 1;
            cur_col = 0;
            draw_delete_label(cur_row, false);
        }
        else
        {
            cur_row = 0;
            cur_col = 0;
            clear_old_delete_label();
        }

        if (need_full_reset)
        {
            show_status("[Ctrl+Z] Đã xóa mọi thao tác cũ, in và quản lý lại bảng từ đầu!", FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        }
        else
        {
            show_status("Mũi tên: Di chuyển | Enter: Sửa/Xóa | Ctrl+F: Tìm | Ctrl+Z: Làm lại | Ctrl+S/F2: Lưu | ESC: Thoát", FOREGROUND_INTENSITY);
        }

        COORD start_pos = get_cell_coord(temp_tb, cur_row, cur_col);
        gotoxy(start_pos.X, start_pos.Y);
        set_cursor_visible(true);
        need_full_reset = false;

        while (true)
        {
            int status = handle_key(original_tb);
            if (status == 0)
            {
                cleanup_controller_resources(*this);
                return;
            }
            if (status == 5)
            {
                need_full_reset = true;
                break;
            }
        }
    }
}