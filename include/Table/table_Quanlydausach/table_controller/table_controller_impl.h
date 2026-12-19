#pragma once

inline int tc_min(int a, int b)
{
    return (a < b) ? a : b;
}

inline int tc_max(int a, int b)
{
    return (a > b) ? a : b;
}

inline bool tc_col_to_dltd(int col, Du_Lieu_Thay_Doi& out_dltd)
{
    switch (col)
    {
    case 2: out_dltd = Du_Lieu_Thay_Doi::Tac_Gia; return true;
    case 3: out_dltd = Du_Lieu_Thay_Doi::The_Loai; return true;
    case 4: out_dltd = Du_Lieu_Thay_Doi::So_Trang; return true;
    case 5: out_dltd = Du_Lieu_Thay_Doi::Nam_Xuat_Ban; return true;
    default: return false;
    }
}

inline int tc_dltd_to_col(Du_Lieu_Thay_Doi dltd)
{
    switch (dltd)
    {
    case Du_Lieu_Thay_Doi::Tac_Gia: return 2;
    case Du_Lieu_Thay_Doi::The_Loai: return 3;
    case Du_Lieu_Thay_Doi::So_Trang: return 4;
    case Du_Lieu_Thay_Doi::Nam_Xuat_Ban: return 5;
    }
    return -1;
}

inline bool tc_is_ctrl_s(const KeyEventData& ev)
{
    return ev.type == InputEventType::Key &&
           ((ev.ctrl_pressed && (ev.vk_code == 'S' || ev.vk_code == 's')) ||
            ev.unicode_char == 19);
}

inline bool tc_is_ctrl_f(const KeyEventData& ev)
{
    return ev.type == InputEventType::Key &&
           ((ev.ctrl_pressed && (ev.vk_code == 'F' || ev.vk_code == 'f')) ||
            ev.unicode_char == 6);
}

inline std::string tc_trangthai_to_utf8(TrangThai tt)
{
    switch (tt)
    {
    case CHO_MUON_DUOC: return "Cho mượn được";
    case DA_CO_DOC_GIA_MUON: return "Đã có độc giả mượn";
    case SACH_DA_THANH_LY: return "Sách đã thanh lý";
    }
    return "Không rõ";
}

inline std::wstring tc_fit_wstring(const std::wstring& s, int width)
{
    if (width <= 0) return L"";
    if (static_cast<int>(s.size()) == width) return s;
    if (static_cast<int>(s.size()) < width)
    {
        return s + std::wstring(static_cast<std::size_t>(width - static_cast<int>(s.size())), L' ');
    }
    if (width <= 3)
    {
        return s.substr(0, static_cast<std::size_t>(width));
    }
    return s.substr(0, static_cast<std::size_t>(width - 3)) + L"...";
}

inline HHOOK& tc_get_save_msgbox_hook()
{
    static HHOOK hHook = nullptr;
    return hHook;
}

inline LRESULT CALLBACK tc_save_msgbox_cbt_proc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode == HCBT_ACTIVATE)
    {
        HWND hwnd = reinterpret_cast<HWND>(wParam);
        SetDlgItemTextW(hwnd, IDYES, L"OK");
        SetDlgItemTextW(hwnd, IDNO, L"X\u00F3a thay \u0111\u1ED5i");
        SetDlgItemTextW(hwnd, IDCANCEL, L"H\u1EE7y");

        HHOOK& hHook = tc_get_save_msgbox_hook();
        if (hHook != nullptr)
        {
            UnhookWindowsHookEx(hHook);
            hHook = nullptr;
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

struct tc_ConsoleCaptureBuf : public std::streambuf
{
    HANDLE hOut = INVALID_HANDLE_VALUE;
    std::string raw_bytes;
    ve(int) byte_attrs;
    WORD fallback_attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    tc_ConsoleCaptureBuf(HANDLE h, WORD default_attr)
        : hOut(h), fallback_attr(default_attr) {}

    WORD current_console_attr() const
    {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi))
        {
            return csbi.wAttributes;
        }
        return fallback_attr;
    }

    void append_bytes(const char* s, std::size_t n)
    {
        if (n == 0) return;
        int attr = static_cast<int>(current_console_attr());
        raw_bytes.append(s, n);
        for (std::size_t i = 0; i < n; ++i)
        {
            byte_attrs.push_back(attr);
        }
    }

protected:
    int_type overflow(int_type ch) override
    {
        if (traits_type::eq_int_type(ch, traits_type::eof()))
        {
            return traits_type::not_eof(ch);
        }
        char c = traits_type::to_char_type(ch);
        append_bytes(&c, 1);
        return ch;
    }

    std::streamsize xsputn(const char* s, std::streamsize count) override
    {
        if (count > 0)
        {
            append_bytes(s, static_cast<std::size_t>(count));
        }
        return count;
    }

    int sync() override
    {
        return 0;
    }
};

inline void tc_xterm256_to_rgb(int idx, int& r, int& g, int& b)
{
    static const int base16[16][3] = {
        {0, 0, 0},       {128, 0, 0},     {0, 128, 0},     {128, 128, 0},
        {0, 0, 128},     {128, 0, 128},   {0, 128, 128},   {192, 192, 192},
        {128, 128, 128}, {255, 0, 0},     {0, 255, 0},     {255, 255, 0},
        {0, 0, 255},     {255, 0, 255},   {0, 255, 255},   {255, 255, 255}
    };
    if (idx >= 0 && idx < 16)
    {
        r = base16[idx][0];
        g = base16[idx][1];
        b = base16[idx][2];
    }
    else if (idx >= 16 && idx < 232)
    {
        static const int levels[6] = {0, 95, 135, 175, 215, 255};
        int c = idx - 16;
        r = levels[(c / 36) % 6];
        g = levels[(c / 6) % 6];
        b = levels[c % 6];
    }
    else
    {
        int gray = (idx >= 232 && idx <= 255) ? (8 + (idx - 232) * 10) : 128;
        r = g = b = gray;
    }
}

inline WORD tc_rgb_to_win16(int r, int g, int b, bool is_bg)
{
    int max_c = tc_max(r, tc_max(g, b));
    int min_c = tc_min(r, tc_min(g, b));
    WORD bits = 0;

    if (max_c - min_c < 32)
    {
        if (max_c >= 192) bits = 0x0F;
        else if (max_c >= 120) bits = 0x07;
        else if (max_c >= 50) bits = 0x08;
        else bits = 0x00;
    }
    else
    {
        if (r >= max_c * 0.55) bits |= 0x04;
        if (g >= max_c * 0.55) bits |= 0x02;
        if (b >= max_c * 0.55) bits |= 0x01;
        if (max_c >= 170) bits |= 0x08;
    }

    return is_bg ? static_cast<WORD>(bits << 4) : bits;
}

inline void tc_decode_captured_lines(
    const std::string& raw_bytes,
    const ve(int)& byte_attrs,
    WORD default_attr,
    std::wstring& out_text,
    ve(int)& out_attrs,
    ve(int)& out_line_start,
    ve(int)& out_line_len)
{
    static const WORD ansi_fg[8] = {
        0,
        FOREGROUND_RED,
        FOREGROUND_GREEN,
        FOREGROUND_RED | FOREGROUND_GREEN,
        FOREGROUND_BLUE,
        FOREGROUND_RED | FOREGROUND_BLUE,
        FOREGROUND_GREEN | FOREGROUND_BLUE,
        FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE
    };
    static const WORD ansi_bg[8] = {
        0,
        BACKGROUND_RED,
        BACKGROUND_GREEN,
        BACKGROUND_RED | BACKGROUND_GREEN,
        BACKGROUND_BLUE,
        BACKGROUND_RED | BACKGROUND_BLUE,
        BACKGROUND_GREEN | BACKGROUND_BLUE,
        BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE
    };

    out_text.clear();
    out_attrs.clear();
    out_line_start.clear();
    out_line_len.clear();

    WORD default_fg = static_cast<WORD>(default_attr & 0x0F);
    WORD default_bg = static_cast<WORD>(default_attr & 0xF0);

    int fg_idx = -1;
    int bg_idx = -1;
    bool fg_bright = false;
    bool bg_bright = false;
    bool bold = false;
    bool dim = false;
    bool reverse = false;
    bool custom_fg = false;
    bool custom_bg = false;
    WORD custom_fg_bits = 0;
    WORD custom_bg_bits = 0;

    auto reset_ansi_state = [&]() {
        fg_idx = -1;
        bg_idx = -1;
        fg_bright = false;
        bg_bright = false;
        bold = false;
        dim = false;
        reverse = false;
        custom_fg = false;
        custom_bg = false;
        custom_fg_bits = 0;
        custom_bg_bits = 0;
    };

    auto build_sgr_attr = [&]() -> WORD {
        WORD fg = 0;
        WORD bg = 0;

        if (custom_fg)
        {
            fg = custom_fg_bits;
        }
        else if (fg_idx >= 0 && fg_idx < 8)
        {
            fg = ansi_fg[fg_idx];
            if (fg_bright || bold) fg |= FOREGROUND_INTENSITY;
            if (dim && !bold && !fg_bright) fg &= static_cast<WORD>(~FOREGROUND_INTENSITY);
        }
        else
        {
            fg = default_fg;
            if (bold) fg |= FOREGROUND_INTENSITY;
            if (dim && !bold) fg &= static_cast<WORD>(~FOREGROUND_INTENSITY);
        }

        if (custom_bg)
        {
            bg = custom_bg_bits;
        }
        else if (bg_idx >= 0 && bg_idx < 8)
        {
            bg = ansi_bg[bg_idx];
            if (bg_bright) bg |= BACKGROUND_INTENSITY;
        }
        else
        {
            bg = default_bg;
        }

        if (reverse)
        {
            WORD new_fg = static_cast<WORD>((bg >> 4) & 0x0F);
            WORD new_bg = static_cast<WORD>((fg << 4) & 0xF0);
            return static_cast<WORD>(new_fg | new_bg);
        }
        return static_cast<WORD>(fg | bg);
    };

    auto apply_sgr = [&](const std::string& seq) {
        ve(int) params;
        int val = 0;
        bool has_digit = false;
        for (std::size_t k = 0; k < seq.size(); ++k)
        {
            char ch = seq[k];
            if (ch >= '0' && ch <= '9')
            {
                val = val * 10 + (ch - '0');
                has_digit = true;
            }
            else if (ch == ';')
            {
                params.push_back(has_digit ? val : 0);
                val = 0;
                has_digit = false;
            }
        }
        params.push_back(has_digit ? val : 0);

        for (std::size_t p = 0; p < params.size(); ++p)
        {
            int code = params[p];
            if (code == 0)
            {
                reset_ansi_state();
            }
            else if (code == 1)
            {
                bold = true;
                dim = false;
            }
            else if (code == 2)
            {
                dim = true;
            }
            else if (code == 7)
            {
                reverse = true;
            }
            else if (code == 22)
            {
                bold = false;
                dim = false;
            }
            else if (code == 27)
            {
                reverse = false;
            }
            else if (code >= 30 && code <= 37)
            {
                custom_fg = false;
                fg_idx = code - 30;
                fg_bright = false;
            }
            else if (code == 39)
            {
                custom_fg = false;
                fg_idx = -1;
                fg_bright = false;
            }
            else if (code >= 90 && code <= 97)
            {
                custom_fg = false;
                fg_idx = code - 90;
                fg_bright = true;
            }
            else if (code >= 40 && code <= 47)
            {
                custom_bg = false;
                bg_idx = code - 40;
                bg_bright = false;
            }
            else if (code == 49)
            {
                custom_bg = false;
                bg_idx = -1;
                bg_bright = false;
            }
            else if (code >= 100 && code <= 107)
            {
                custom_bg = false;
                bg_idx = code - 100;
                bg_bright = true;
            }
            else if ((code == 38 || code == 48) && p + 1 < params.size())
            {
                bool is_bg = (code == 48);
                int mode = params[p + 1];
                if (mode == 5 && p + 2 < params.size())
                {
                    int r = 0, g = 0, b = 0;
                    tc_xterm256_to_rgb(params[p + 2], r, g, b);
                    if (is_bg)
                    {
                        custom_bg = true;
                        custom_bg_bits = tc_rgb_to_win16(r, g, b, true);
                    }
                    else
                    {
                        custom_fg = true;
                        custom_fg_bits = tc_rgb_to_win16(r, g, b, false);
                    }
                    p += 2;
                }
                else if (mode == 2 && p + 4 < params.size())
                {
                    int r = params[p + 2];
                    int g = params[p + 3];
                    int b = params[p + 4];
                    if (is_bg)
                    {
                        custom_bg = true;
                        custom_bg_bits = tc_rgb_to_win16(r, g, b, true);
                    }
                    else
                    {
                        custom_fg = true;
                        custom_fg_bits = tc_rgb_to_win16(r, g, b, false);
                    }
                    p += 4;
                }
            }
        }
    };

    std::size_t cur_start = 0;
    std::size_t cur_len = 0;
    WORD last_win_attr = byte_attrs.empty() ? default_attr : static_cast<WORD>(byte_attrs[0]);
    WORD cur_attr = last_win_attr;

    std::size_t i = 0;
    const std::size_t n = raw_bytes.size();
    while (i < n)
    {
        WORD win_attr = (i < byte_attrs.size()) ? static_cast<WORD>(byte_attrs[i]) : default_attr;
        if (win_attr != last_win_attr)
        {
            last_win_attr = win_attr;
            cur_attr = win_attr;
            reset_ansi_state();
        }

        unsigned char uc = static_cast<unsigned char>(raw_bytes[i]);

        // Xử lý mã thoát ANSI CSI (\x1b[...letter)
        if (uc == 0x1B && i + 1 < n && raw_bytes[i + 1] == '[')
        {
            std::size_t j = i + 2;
            while (j < n)
            {
                char c = raw_bytes[j];
                if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
                {
                    break;
                }
                ++j;
            }
            if (j < n && raw_bytes[j] == 'm')
            {
                apply_sgr(raw_bytes.substr(i + 2, j - (i + 2)));
                cur_attr = build_sgr_attr();
            }
            i = (j < n) ? (j + 1) : n;
            continue;
        }

        if (uc == '\r')
        {
            ++i;
            continue;
        }
        if (uc == '\n')
        {
            out_line_start.push_back(static_cast<int>(cur_start));
            out_line_len.push_back(static_cast<int>(cur_len));
            cur_start = out_text.size();
            cur_len = 0;
            ++i;
            continue;
        }

        // Giải mã 1 ký tự UTF-8 đầy đủ sang UTF-16
        std::size_t seq_len = 1;
        if (uc < 0x80) seq_len = 1;
        else if ((uc & 0xE0) == 0xC0) seq_len = 2;
        else if ((uc & 0xF0) == 0xE0) seq_len = 3;
        else if ((uc & 0xF8) == 0xF0) seq_len = 4;
        if (i + seq_len > n) seq_len = n - i;

        wchar_t wbuf[4];
        int wlen = MultiByteToWideChar(
            CP_UTF8, 0, raw_bytes.data() + i, static_cast<int>(seq_len), wbuf, 4);
        if (wlen > 0)
        {
            for (int k = 0; k < wlen; ++k)
            {
                out_text.push_back(wbuf[k]);
                out_attrs.push_back(static_cast<int>(cur_attr));
                ++cur_len;
            }
        }
        i += seq_len;
    }

    if (cur_len > 0 || out_line_start.empty())
    {
        out_line_start.push_back(static_cast<int>(cur_start));
        out_line_len.push_back(static_cast<int>(cur_len));
    }

    while (!out_line_len.empty() && out_line_len.back() == 0)
    {
        out_line_start.pop_back();
        out_line_len.pop_back();
    }
}

inline void TableController::gotoxy(int x, int y)
{
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (buf_w > 0 && x >= buf_w) x = buf_w - 1;
    if (buf_h > 0 && y >= buf_h) y = buf_h - 1;

    COORD pos = {static_cast<short>(x), static_cast<short>(y)};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

inline void TableController::set_cursor_visible(bool visible)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    if (GetConsoleCursorInfo(hConsole, &cursorInfo))
    {
        cursorInfo.bVisible = visible;
        SetConsoleCursorInfo(hConsole, &cursorInfo);
    }
}

inline KeyEventData TableController::read_input_event()
{
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD ir;
    DWORD events_read = 0;

    while (true)
    {
        if (!ReadConsoleInputW(hIn, &ir, 1, &events_read) || events_read == 0)
        {
            continue;
        }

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

            KeyEventData out;
            out.type = InputEventType::Key;
            out.vk_code = vk;
            out.unicode_char = ch;
            out.ctrl_pressed = ctrl;
            return out;
        }

        if (ir.EventType == MOUSE_EVENT)
        {
            const MOUSE_EVENT_RECORD& me = ir.Event.MouseEvent;
            bool left_now = (me.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) != 0;

            if (me.dwEventFlags == MOUSE_WHEELED)
            {
                short delta = static_cast<short>(HIWORD(me.dwButtonState));
                if (delta != 0)
                {
                    KeyEventData out;
                    out.type = InputEventType::MouseWheel;
                    out.mouse_x = me.dwMousePosition.X;
                    out.mouse_y = me.dwMousePosition.Y;
                    out.wheel_delta = static_cast<int>(delta);
                    out.left_button_down = left_now;
                    return out;
                }
            }
            else if (me.dwEventFlags == MOUSE_MOVED)
            {
                prev_left_btn_down = left_now;
                if (is_dragging_scrollbar)
                {
                    KeyEventData out;
                    out.type = InputEventType::MouseMove;
                    out.mouse_x = me.dwMousePosition.X;
                    out.mouse_y = me.dwMousePosition.Y;
                    out.left_button_down = left_now;
                    return out;
                }
            }
            else if (me.dwEventFlags == 0 || (me.dwEventFlags & DOUBLE_CLICK) != 0)
            {
                bool is_dbl = (me.dwEventFlags & DOUBLE_CLICK) != 0;
                if (left_now && (!prev_left_btn_down || is_dbl))
                {
                    prev_left_btn_down = true;
                    KeyEventData out;
                    out.type = InputEventType::MouseLeftDown;
                    out.mouse_x = me.dwMousePosition.X;
                    out.mouse_y = me.dwMousePosition.Y;
                    out.left_button_down = true;
                    out.is_double_click = is_dbl;
                    return out;
                }
                if (!left_now && prev_left_btn_down)
                {
                    prev_left_btn_down = false;
                    KeyEventData out;
                    out.type = InputEventType::MouseLeftUp;
                    out.mouse_x = me.dwMousePosition.X;
                    out.mouse_y = me.dwMousePosition.Y;
                    out.left_button_down = false;
                    return out;
                }
            }
        }
        else if (ir.EventType == WINDOW_BUFFER_SIZE_EVENT)
        {
            KeyEventData out;
            out.type = InputEventType::Resize;
            return out;
        }
    }
}

inline KeyEventData TableController::read_key_event()
{
    while (true)
    {
        KeyEventData ev = read_input_event();
        if (ev.type == InputEventType::Key)
        {
            return ev;
        }
    }
}

inline std::wstring TableController::utf8_to_wstring(const std::string& str) const
{
    if (str.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), static_cast<int>(str.size()), nullptr, 0);
    if (len <= 0) return L"";
    std::wstring wstr(static_cast<std::size_t>(len), 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), static_cast<int>(str.size()), &wstr[0], len);
    return wstr;
}

inline std::string TableController::wstring_to_utf8(const std::wstring& wstr) const
{
    if (wstr.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), nullptr, 0, nullptr, nullptr);
    if (len <= 0) return "";
    std::string str(static_cast<std::size_t>(len), 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), &str[0], len, nullptr, nullptr);
    return str;
}

inline int TableController::count_lines(const std::string& s) const
{
    int count = 1;
    for (std::size_t i = 0; i < s.size(); ++i)
    {
        if (s[i] == '\n') ++count;
    }
    return count;
}

inline bool TableController::need_scrollbar() const
{
    return (total_visual_rows > view_h) && (view_w > 10);
}

inline void TableController::get_scrollbar_metrics(
    int h, int& track_len, int& thumb_h, int& thumb_top, int& max_thumb_pos, int& max_scroll) const
{
    max_scroll = tc_max(0, total_visual_rows - h);
    track_len = tc_max(0, h - 2);
    if (track_len <= 0 || total_visual_rows <= 0)
    {
        thumb_h = 0;
        thumb_top = 0;
        max_thumb_pos = 0;
        return;
    }

    thumb_h = tc_max(1, (h * track_len) / total_visual_rows);
    if (thumb_h > track_len) thumb_h = track_len;
    max_thumb_pos = track_len - thumb_h;

    if (max_scroll > 0 && max_thumb_pos > 0)
    {
        long long num = static_cast<long long>(scroll_y) * max_thumb_pos + (max_scroll / 2);
        thumb_top = 1 + static_cast<int>(num / max_scroll);
        if (thumb_top < 1) thumb_top = 1;
        if (thumb_top > 1 + max_thumb_pos) thumb_top = 1 + max_thumb_pos;
    }
    else
    {
        thumb_top = 1;
    }
}

inline void TableController::build_visual_lines(int wrap_width)
{
    visual_src_start.clear();
    visual_src_len.clear();
    line_visual_start.clear();
    line_visual_start.reserve(parsed_line_len.size());
    int safe_w = (wrap_width > 0) ? wrap_width : 120;

    for (std::size_t i = 0; i < parsed_line_len.size(); ++i)
    {
        line_visual_start.push_back(static_cast<int>(visual_src_len.size()));
        int start = parsed_line_start[i];
        int len = parsed_line_len[i];
        if (len <= 0)
        {
            visual_src_start.push_back(start);
            visual_src_len.push_back(0);
            continue;
        }
        for (int pos = 0; pos < len; pos += safe_w)
        {
            int chunk_len = tc_min(safe_w, len - pos);
            visual_src_start.push_back(start + pos);
            visual_src_len.push_back(chunk_len);
        }
    }

    total_visual_rows = static_cast<int>(visual_src_len.size());
}

inline void TableController::refresh_layout_for_viewport()
{
    build_visual_lines(view_w);
    content_w = view_w;
    if (total_visual_rows > view_h && view_w > 10)
    {
        content_w = view_w - 1;
        build_visual_lines(content_w);
    }
}

inline void TableController::scroll_viewport_to(table_Dau_Sach& tb, int new_scroll)
{
    int max_scroll = tc_max(0, total_visual_rows - view_h);
    new_scroll = tc_min(tc_max(new_scroll, 0), max_scroll);
    if (new_scroll != scroll_y)
    {
        scroll_y = new_scroll;
        set_cursor_visible(false);
        render_viewport();
    }

    if (cur_row >= 1 && cur_col >= total_data_cols)
    {
        set_cursor_visible(false);
        return;
    }

    COORD vpos = get_cell_virtual_coord(tb, cur_row, cur_col);
    int screen_x = viewport_left_x + vpos.X;
    int screen_y = viewport_top_y + (vpos.Y - scroll_y);
    if (screen_y >= viewport_top_y && screen_y < viewport_top_y + view_h &&
        screen_x >= viewport_left_x && screen_x < viewport_left_x + content_w)
    {
        gotoxy(screen_x, screen_y);
        set_cursor_visible(true);
    }
    else
    {
        set_cursor_visible(false);
    }
}

inline void TableController::scroll_from_track_y(table_Dau_Sach& tb, int rel_y)
{
    int track_len = 0, thumb_h = 0, thumb_top = 0, max_thumb_pos = 0, max_scroll = 0;
    get_scrollbar_metrics(view_h, track_len, thumb_h, thumb_top, max_thumb_pos, max_scroll);
    if (max_scroll <= 0 || track_len <= 0) return;

    int target_scroll = scroll_y;
    if (max_thumb_pos > 0)
    {
        int target_offset = rel_y - 1 - (thumb_h / 2);
        if (target_offset < 0) target_offset = 0;
        if (target_offset > max_thumb_pos) target_offset = max_thumb_pos;
        long long num = static_cast<long long>(target_offset) * max_scroll + (max_thumb_pos / 2);
        target_scroll = static_cast<int>(num / max_thumb_pos);
    }
    else
    {
        target_scroll = (rel_y <= view_h / 2) ? 0 : max_scroll;
    }

    scroll_viewport_to(tb, target_scroll);
}

inline int TableController::get_row_stt(table_Dau_Sach& tb, int row) const
{
    if (row < 1) return -1;
    std::size_t data_cnt = tb.data.size();
    std::size_t stt_cnt = tb.mangstt.size();
    if (stt_cnt == 0) return row - 1;

    if (data_cnt > 0 && stt_cnt + 1 == data_cnt)
    {
        std::size_t idx = static_cast<std::size_t>(row - 1);
        if (idx < stt_cnt) return tb.mangstt[idx];
    }
    else if (stt_cnt == data_cnt)
    {
        std::size_t idx = static_cast<std::size_t>(row);
        if (idx < stt_cnt) return tb.mangstt[idx];
    }
    else if (static_cast<std::size_t>(row - 1) < stt_cnt)
    {
        return tb.mangstt[static_cast<std::size_t>(row - 1)];
    }
    return row - 1;
}

inline bool TableController::get_row_buttons_pos(int row, int draw_content_w, int& out_btn_x, int& out_screen_y) const
{
    if (row < 1 || row - 1 >= static_cast<int>(data_row_lines.size())) return false;
    int line_idx = data_row_lines[static_cast<std::size_t>(row - 1)];
    if (line_idx < 0 || line_idx >= static_cast<int>(line_visual_start.size())) return false;

    int vy = line_visual_start[static_cast<std::size_t>(line_idx)];
    out_screen_y = vy - scroll_y;

    const int buttons_total_w = 24; // "[ Xóa ] [ Thêm ] [ DMS ]"
    int line_l = parsed_line_len[static_cast<std::size_t>(line_idx)];
    int ideal_x = tc_max(line_l, table_max_w) + 1;
    if (ideal_x + buttons_total_w > draw_content_w)
    {
        ideal_x = tc_max(0, draw_content_w - buttons_total_w);
    }
    out_btn_x = ideal_x;
    return true;
}

inline int TableController::hit_test_row_buttons(int rel_x, int rel_y) const
{
    if (cur_row < 1) return -1;
    int w = view_w;
    int h = view_h;
    if (viewport_left_x + w > buf_w) w = buf_w - viewport_left_x;
    if (viewport_top_y + h > buf_h) h = buf_h - viewport_top_y;
    bool has_sb = (total_visual_rows > h) && (w > 10);
    int draw_content_w = has_sb ? (w - 1) : w;

    int btn_x = 0;
    int btn_y = 0;
    if (!get_row_buttons_pos(cur_row, draw_content_w, btn_x, btn_y)) return -1;
    if (rel_y != btn_y) return -1;

    // "[ Xóa ]" -> [0..6], "[ Thêm ]" -> [8..15], "[ DMS ]" -> [17..23]
    int off = rel_x - btn_x;
    if (off >= 0 && off < 7) return 0;   // Xóa
    if (off >= 8 && off < 16) return 1;  // Thêm
    if (off >= 17 && off < 24) return 2; // DMS
    return -1;
}

inline bool TableController::hit_test_cell(table_Dau_Sach& tb, int rel_x, int rel_y, int& out_row, int& out_col) const
{
    if (rel_x < 0 || rel_x >= content_w || rel_y < 0 || rel_y >= view_h) return false;
    int safe_w = (content_w > 0) ? content_w : 120;
    int target_vy = scroll_y + rel_y;
    int line_cnt = static_cast<int>(line_visual_start.size());

    // Kiểm tra hàng toolbar (cur_row == 0)
    if (toolbar_line >= 0 && toolbar_line < line_cnt && toolbar_bars.size() == 3)
    {
        int v_start = line_visual_start[static_cast<std::size_t>(toolbar_line)];
        int v_end = (toolbar_line + 1 < line_cnt)
                    ? line_visual_start[static_cast<std::size_t>(toolbar_line + 1)]
                    : total_visual_rows;
        if (target_vy >= v_start && target_vy < v_end)
        {
            int raw_x = (target_vy - v_start) * safe_w + rel_x;
            for (int c = 0; c < 2; ++c)
            {
                int bar_l = toolbar_bars[static_cast<std::size_t>(c)];
                int bar_r = toolbar_bars[static_cast<std::size_t>(c + 1)];
                if (raw_x > bar_l && raw_x < bar_r)
                {
                    out_row = 0;
                    out_col = c;
                    return true;
                }
            }
        }
    }

    // Kiểm tra các hàng dữ liệu (cur_row >= 1)
    int max_data_rows = static_cast<int>(tb.data.size()) - 1;
    int mapped_rows = static_cast<int>(data_row_lines.size());
    int check_rows = tc_min(max_data_rows, mapped_rows);
    const int stride = total_data_cols + 1;

    for (int r = 0; r < check_rows; ++r)
    {
        std::size_t idx = static_cast<std::size_t>(r);
        if (static_cast<int>(data_row_bars_flat.size()) < (r + 1) * stride) break;

        int start_l = data_row_lines[idx];
        int row_h = data_row_heights[idx];
        for (int l = start_l; l < start_l + row_h && l < line_cnt; ++l)
        {
            int v_start = line_visual_start[static_cast<std::size_t>(l)];
            int v_end = (l + 1 < line_cnt)
                        ? line_visual_start[static_cast<std::size_t>(l + 1)]
                        : total_visual_rows;
            if (target_vy >= v_start && target_vy < v_end)
            {
                int raw_x = (target_vy - v_start) * safe_w + rel_x;
                std::size_t base = idx * static_cast<std::size_t>(stride);
                for (int c = 0; c < total_data_cols; ++c)
                {
                    int bar_l = data_row_bars_flat[base + static_cast<std::size_t>(c)];
                    int bar_r = data_row_bars_flat[base + static_cast<std::size_t>(c + 1)];
                    if (raw_x > bar_l && raw_x < bar_r)
                    {
                        out_row = r + 1;
                        out_col = c;
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

inline void TableController::capture_and_build_layout(table_Dau_Sach& tb)
{
    parsed_text.clear();
    parsed_attrs.clear();
    parsed_line_start.clear();
    parsed_line_len.clear();
    visual_src_start.clear();
    visual_src_len.clear();
    line_visual_start.clear();
    toolbar_line = -1;
    toolbar_bars.clear();
    data_row_lines.clear();
    data_row_heights.clear();
    data_row_bars_flat.clear();
    total_visual_rows = 0;
    table_max_w = 0;

    tb.set_Dau_Sach();
    tb.merge();

    std::cout.flush();
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    WORD orig_attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    if (GetConsoleScreenBufferInfo(hOut, &csbi))
    {
        orig_attr = csbi.wAttributes;
    }
    default_attr = orig_attr;

    tc_ConsoleCaptureBuf cap(hOut, orig_attr);
    std::streambuf* old_buf = std::cout.rdbuf(&cap);
    std::cout << tb.Dau_Sach;
    std::cout.rdbuf(old_buf);
    if (hOut != INVALID_HANDLE_VALUE)
    {
        SetConsoleTextAttribute(hOut, orig_attr);
    }

    tc_decode_captured_lines(
        cap.raw_bytes, cap.byte_attrs, default_attr,
        parsed_text, parsed_attrs, parsed_line_start, parsed_line_len);

    if (parsed_line_len.empty()) return;

    for (std::size_t i = 0; i < parsed_line_len.size(); ++i)
    {
        if (parsed_line_len[i] > table_max_w)
        {
            table_max_w = parsed_line_len[i];
        }
    }

    refresh_layout_for_viewport();

    auto is_border_segment = [](const std::wstring& ln, int l, int r) -> bool {
        while (l < r && ln[static_cast<std::size_t>(l)] == L' ') ++l;
        while (r > l && ln[static_cast<std::size_t>(r - 1)] == L' ') --r;
        if (r - l < 2 || ln[static_cast<std::size_t>(l)] != L'+') return false;
        bool has_dash = false;
        for (int i = l; i < r; ++i)
        {
            wchar_t ch = ln[static_cast<std::size_t>(i)];
            if (ch == L'-' || ch == L'=')
            {
                has_dash = true;
            }
            else if (ch != L'+')
            {
                return false;
            }
        }
        return has_dash;
    };

    int line_cnt = static_cast<int>(parsed_line_len.size());
    bool has_outer_frame = false;
    if (line_cnt >= 3)
    {
        int s0 = parsed_line_start[0];
        int l0 = parsed_line_len[0];
        int sl = parsed_line_start[static_cast<std::size_t>(line_cnt - 1)];
        int ll = parsed_line_len[static_cast<std::size_t>(line_cnt - 1)];
        if (is_border_segment(parsed_text, s0, s0 + l0) &&
            is_border_segment(parsed_text, sl, sl + ll))
        {
            int s1 = parsed_line_start[1];
            int l1 = parsed_line_len[1];
            int first_bar = -1;
            int last_bar = -1;
            for (int k = 0; k < l1; ++k)
            {
                if (parsed_text[static_cast<std::size_t>(s1 + k)] == L'|')
                {
                    if (first_bar < 0) first_bar = k;
                    last_bar = k;
                }
            }
            if (first_bar >= 0 && last_bar > first_bar + 1)
            {
                has_outer_frame = is_border_segment(parsed_text, s1 + first_bar + 1, s1 + last_bar);
            }
        }
    }

    bool has_toolbar = false;
    bool after_border = false;
    bool skipped_header = false;

    for (int i = 0; i < line_cnt; ++i)
    {
        int line_s = parsed_line_start[static_cast<std::size_t>(i)];
        int line_l = parsed_line_len[static_cast<std::size_t>(i)];
        int start_col = 0;
        int end_col = line_l;

        if (has_outer_frame)
        {
            if (i == 0 || i + 1 == line_cnt) continue;
            int first_bar = -1;
            int last_bar = -1;
            for (int k = 0; k < line_l; ++k)
            {
                if (parsed_text[static_cast<std::size_t>(line_s + k)] == L'|')
                {
                    if (first_bar < 0) first_bar = k;
                    last_bar = k;
                }
            }
            if (first_bar >= 0 && last_bar > first_bar)
            {
                start_col = first_bar + 1;
                end_col = last_bar;
            }
        }

        if (is_border_segment(parsed_text, line_s + start_col, line_s + end_col))
        {
            after_border = true;
            continue;
        }

        ve(int) bars;
        for (int k = start_col; k < end_col; ++k)
        {
            if (parsed_text[static_cast<std::size_t>(line_s + k)] == L'|')
            {
                bars.push_back(k);
            }
        }

        if (!has_toolbar && bars.size() == 3)
        {
            toolbar_line = i;
            toolbar_bars = bars;
            has_toolbar = true;
            after_border = false;
        }
        else if (static_cast<int>(bars.size()) == total_data_cols + 1)
        {
            if (after_border)
            {
                if (!skipped_header)
                {
                    skipped_header = true;
                }
                else
                {
                    data_row_lines.push_back(i);
                    data_row_heights.push_back(1);
                    for (std::size_t b = 0; b < bars.size(); ++b)
                    {
                        data_row_bars_flat.push_back(bars[b]);
                    }
                }
                after_border = false;
            }
            else if (skipped_header && !data_row_heights.empty())
            {
                data_row_heights.back()++;
            }
        }
    }
}

inline bool TableController::get_cell_bounds(int row, int col, int& line_idx, int& row_h, int& text_start_x, int& max_len) const
{
    if (row == 0 && toolbar_line >= 0 && toolbar_bars.size() == 3)
    {
        int target_c = (col < 0) ? 0 : ((col >= 2) ? 1 : col);
        int bar_l = toolbar_bars[static_cast<std::size_t>(target_c)];
        int bar_r = toolbar_bars[static_cast<std::size_t>(target_c + 1)];
        line_idx = toolbar_line;
        row_h = 1;
        if (bar_r - bar_l >= 4)
        {
            text_start_x = bar_l + 2;
            max_len = bar_r - bar_l - 3;
        }
        else
        {
            text_start_x = bar_l + 1;
            max_len = tc_max(1, bar_r - bar_l - 1);
        }
        return true;
    }

    const int stride = total_data_cols + 1;
    if (row >= 1 &&
        row - 1 < static_cast<int>(data_row_lines.size()) &&
        static_cast<int>(data_row_bars_flat.size()) >= row * stride)
    {
        int target_c = (col < 0) ? 0 : ((col >= total_data_cols) ? (total_data_cols - 1) : col);
        std::size_t base = static_cast<std::size_t>(row - 1) * static_cast<std::size_t>(stride);
        int bar_l = data_row_bars_flat[base + static_cast<std::size_t>(target_c)];
        int bar_r = data_row_bars_flat[base + static_cast<std::size_t>(target_c + 1)];
        line_idx = data_row_lines[static_cast<std::size_t>(row - 1)];
        row_h = data_row_heights[static_cast<std::size_t>(row - 1)];
        if (bar_r - bar_l >= 4)
        {
            text_start_x = bar_l + 2;
            max_len = bar_r - bar_l - 3;
        }
        else
        {
            text_start_x = bar_l + 1;
            max_len = tc_max(1, bar_r - bar_l - 1);
        }
        return true;
    }

    return false;
}

inline WORD TableController::sample_cell_attr(int line_idx, int text_start_x, int max_len) const
{
    if (line_idx < 0 || line_idx >= static_cast<int>(parsed_line_len.size()))
    {
        return default_attr;
    }
    int line_s = parsed_line_start[static_cast<std::size_t>(line_idx)];
    int line_l = parsed_line_len[static_cast<std::size_t>(line_idx)];
    int end_x = tc_min(line_l, text_start_x + max_len);
    for (int x = text_start_x; x < end_x; ++x)
    {
        if (x >= 0 && parsed_text[static_cast<std::size_t>(line_s + x)] != L' ')
        {
            return static_cast<WORD>(parsed_attrs[static_cast<std::size_t>(line_s + x)]);
        }
    }
    if (text_start_x >= 0 && text_start_x < line_l)
    {
        return static_cast<WORD>(parsed_attrs[static_cast<std::size_t>(line_s + text_start_x)]);
    }
    return default_attr;
}

inline COORD TableController::get_cell_virtual_coord(table_Dau_Sach& tb, int row, int col) const
{
    int safe_w = (content_w > 0) ? content_w : 120;
    int line_idx = -1;
    int row_h = 1;
    int text_start_x = 0;
    int max_len = 1;

    if (get_cell_bounds(row, col, line_idx, row_h, text_start_x, max_len) &&
        line_idx >= 0 && line_idx < static_cast<int>(line_visual_start.size()))
    {
        int raw_x = (row == 0) ? (text_start_x + max_len / 2) : text_start_x;
        int vy = line_visual_start[static_cast<std::size_t>(line_idx)] + (raw_x / safe_w);
        int vx = raw_x % safe_w;
        return {static_cast<short>(vx), static_cast<short>(vy)};
    }

    // Fallback nếu không dò được vị trí dấu '|'
    int title_lines = count_lines(tb.title.str());
    if (row == 0)
    {
        int target_c = (col < 0) ? 0 : ((col >= 2) ? 1 : col);
        int x = 3;
        for (int c = 0; c < target_c; ++c) x += toolbar_col_widths[c] + 1;
        x += (toolbar_col_widths[target_c] - 2) / 2;
        int y = title_lines + 1;
        return {static_cast<short>(x % safe_w), static_cast<short>(y + x / safe_w)};
    }

    int toolbar_lines = count_lines(tb.toolbar.str());
    std::string data_str = tb.data.str();
    ve(int) border_indices;
    int line_no = 0;
    std::string cur;
    for (std::size_t i = 0; i <= data_str.size(); ++i)
    {
        if (i == data_str.size() || data_str[i] == '\n')
        {
            if (cur.size() >= 2 && cur[0] == '+' && cur[1] == '-')
            {
                border_indices.push_back(line_no);
            }
            cur.clear();
            ++line_no;
        }
        else if (data_str[i] != '\r')
        {
            cur.push_back(data_str[i]);
        }
    }

    int data_row_offset = (row < static_cast<int>(border_indices.size()))
                          ? (border_indices[static_cast<std::size_t>(row)] + 1)
                          : (row * 2 + 1);
    int target_c = (col < 0) ? 0 : ((col >= total_data_cols) ? (total_data_cols - 1) : col);
    int x = 3;
    for (int c = 0; c < target_c; ++c) x += data_col_widths[c] + 1;
    int y = title_lines + toolbar_lines + data_row_offset;
    return {static_cast<short>(x % safe_w), static_cast<short>(y + x / safe_w)};
}

inline void TableController::write_virtual_span(int line_idx, int start_x, const std::wstring& text, WORD attr)
{
    if (line_idx < 0 || line_idx >= static_cast<int>(line_visual_start.size())) return;
    int safe_w = (content_w > 0) ? content_w : 120;
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    for (std::size_t i = 0; i < text.size(); ++i)
    {
        int raw_x = start_x + static_cast<int>(i);
        int vy = line_visual_start[static_cast<std::size_t>(line_idx)] + (raw_x / safe_w);
        int vx = raw_x % safe_w;

        int screen_y = viewport_top_y + (vy - scroll_y);
        int screen_x = viewport_left_x + vx;
        if (screen_y < viewport_top_y || screen_y >= viewport_top_y + view_h || screen_y >= buf_h) continue;
        if (screen_x < viewport_left_x || screen_x >= viewport_left_x + content_w || screen_x >= buf_w) continue;

        CHAR_INFO ci;
        ci.Char.UnicodeChar = text[i];
        ci.Attributes = attr;
        COORD sz = {1, 1};
        COORD orig = {0, 0};
        SMALL_RECT rect = {
            static_cast<short>(screen_x),
            static_cast<short>(screen_y),
            static_cast<short>(screen_x),
            static_cast<short>(screen_y)
        };
        WriteConsoleOutputW(hOut, &ci, sz, orig, &rect);
    }
}

inline void TableController::render_viewport()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    int w = view_w;
    int h = view_h;
    if (viewport_left_x + w > buf_w) w = buf_w - viewport_left_x;
    if (viewport_top_y + h > buf_h) h = buf_h - viewport_top_y;
    if (w <= 0 || h <= 0) return;

    bool has_sb = (total_visual_rows > h) && (w > 10);
    int draw_content_w = has_sb ? (w - 1) : w;

    std::size_t total_cells = static_cast<std::size_t>(w) * static_cast<std::size_t>(h);
    CHAR_INFO* buf = new CHAR_INFO[total_cells];

    WORD bg_bits = static_cast<WORD>(default_attr & 0xF0);
    bool light_bg = ((bg_bits >> 4) & 0x07) == 0x07;
    WORD sb_track_attr = static_cast<WORD>(FOREGROUND_INTENSITY | bg_bits);
    WORD sb_thumb_attr = light_bg
        ? bg_bits
        : static_cast<WORD>((FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY) | bg_bits);

    int track_len = 0, thumb_h = 0, thumb_top = 0, max_thumb_pos = 0, max_scroll = 0;
    if (has_sb)
    {
        get_scrollbar_metrics(h, track_len, thumb_h, thumb_top, max_thumb_pos, max_scroll);
    }

    for (int r = 0; r < h; ++r)
    {
        int v_idx = scroll_y + r;
        int src_s = 0;
        int src_l = 0;
        if (v_idx >= 0 && v_idx < static_cast<int>(visual_src_len.size()))
        {
            src_s = visual_src_start[static_cast<std::size_t>(v_idx)];
            src_l = visual_src_len[static_cast<std::size_t>(v_idx)];
        }

        std::size_t row_off = static_cast<std::size_t>(r) * static_cast<std::size_t>(w);
        for (int c = 0; c < draw_content_w; ++c)
        {
            CHAR_INFO& ci = buf[row_off + static_cast<std::size_t>(c)];
            if (c < src_l)
            {
                std::size_t idx = static_cast<std::size_t>(src_s + c);
                ci.Char.UnicodeChar = parsed_text[idx];
                ci.Attributes = static_cast<WORD>(parsed_attrs[idx]);
            }
            else
            {
                ci.Char.UnicodeChar = L' ';
                ci.Attributes = default_attr;
            }
        }

        if (has_sb)
        {
            CHAR_INFO& sb = buf[row_off + static_cast<std::size_t>(w - 1)];
            if (h <= 2)
            {
                sb.Char.UnicodeChar = L'\u2588';
                sb.Attributes = sb_thumb_attr;
            }
            else if (r == 0)
            {
                sb.Char.UnicodeChar = L'\u25B2';
                sb.Attributes = sb_thumb_attr;
            }
            else if (r == h - 1)
            {
                sb.Char.UnicodeChar = L'\u25BC';
                sb.Attributes = sb_thumb_attr;
            }
            else if (r >= thumb_top && r < thumb_top + thumb_h)
            {
                sb.Char.UnicodeChar = L'\u2588';
                sb.Attributes = sb_thumb_attr;
            }
            else
            {
                sb.Char.UnicodeChar = L'\u2502';
                sb.Attributes = sb_track_attr;
            }
        }
    }

    // 1. Vẽ hộp danh sách tổ hợp phím hỗ trợ phía bên phải đầu bảng
    {
        static const char* const help_lines_utf8[6] = {
            "+-----------------------+",
            "|   PHÍM TẮT HỖ TRỢ     |",
            "| Enter/BS: Sửa nội dung|",
            "| Ctrl+S : Lưu thay đổi |",
            "| Ctrl+F : Ô tìm kiếm   |",
            "+-----------------------+"
        };
        const int help_h = 6;
        const int help_w = 25;
        int help_x = (table_max_w + 2 + help_w <= draw_content_w)
                     ? (table_max_w + 2)
                     : tc_max(0, draw_content_w - help_w);

        WORD help_border_attr = static_cast<WORD>((FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY) | bg_bits);
        WORD help_text_attr = static_cast<WORD>((FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY) | bg_bits);

        for (int hr = 0; hr < help_h; ++hr)
        {
            int screen_r = hr - scroll_y;
            if (screen_r < 0 || screen_r >= h) continue;
            std::wstring wline = utf8_to_wstring(help_lines_utf8[hr]);
            WORD line_attr = (hr == 0 || hr == 1 || hr == help_h - 1) ? help_border_attr : help_text_attr;
            std::size_t row_off = static_cast<std::size_t>(screen_r) * static_cast<std::size_t>(w);
            for (int c = 0; c < static_cast<int>(wline.size()) && help_x + c < draw_content_w; ++c)
            {
                CHAR_INFO& ci = buf[row_off + static_cast<std::size_t>(help_x + c)];
                ci.Char.UnicodeChar = wline[static_cast<std::size_t>(c)];
                ci.Attributes = (c == 0 || c == static_cast<int>(wline.size()) - 1) ? help_border_attr : line_attr;
            }
        }
    }

    // 2. Vẽ 3 nút [ Xóa ] [ Thêm ] [ DMS ] ở ngoài cùng bên phải hàng dữ liệu đang chọn
    if (cur_row >= 1)
    {
        int btn_x = 0;
        int btn_y = 0;
        if (get_row_buttons_pos(cur_row, draw_content_w, btn_x, btn_y) &&
            btn_y >= 0 && btn_y < h)
        {
            std::wstring b_del = utf8_to_wstring("[ Xóa ]");
            std::wstring b_add = utf8_to_wstring("[ Thêm ]");
            std::wstring b_dms = utf8_to_wstring("[ DMS ]");

            WORD del_norm = static_cast<WORD>((FOREGROUND_RED | FOREGROUND_INTENSITY) | bg_bits);
            WORD del_sel  = static_cast<WORD>(BACKGROUND_RED | BACKGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

            WORD add_norm = static_cast<WORD>((FOREGROUND_GREEN | FOREGROUND_INTENSITY) | bg_bits);
            WORD add_sel  = static_cast<WORD>(BACKGROUND_GREEN | BACKGROUND_INTENSITY);

            WORD dms_norm = static_cast<WORD>((FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY) | bg_bits);
            WORD dms_sel  = static_cast<WORD>(BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY);

            std::size_t row_off = static_cast<std::size_t>(btn_y) * static_cast<std::size_t>(w);

            // Xóa nền vùng 24 ký tự của cụm nút trước khi vẽ
            for (int c = 0; c < 24 && btn_x + c < draw_content_w; ++c)
            {
                CHAR_INFO& ci = buf[row_off + static_cast<std::size_t>(btn_x + c)];
                ci.Char.UnicodeChar = L' ';
                ci.Attributes = default_attr;
            }

            auto draw_btn = [&](int off_x, const std::wstring& txt, WORD attr) {
                for (int c = 0; c < static_cast<int>(txt.size()) && btn_x + off_x + c < draw_content_w; ++c)
                {
                    CHAR_INFO& ci = buf[row_off + static_cast<std::size_t>(btn_x + off_x + c)];
                    ci.Char.UnicodeChar = txt[static_cast<std::size_t>(c)];
                    ci.Attributes = attr;
                }
            };

            draw_btn(0,  b_del, (cur_col == 6) ? del_sel : del_norm);
            draw_btn(8,  b_add, (cur_col == 7) ? add_sel : add_norm);
            draw_btn(17, b_dms, (cur_col == 8) ? dms_sel : dms_norm);
        }
    }

    COORD buf_size = {static_cast<short>(w), static_cast<short>(h)};
    COORD buf_coord = {0, 0};
    SMALL_RECT write_region = {
        static_cast<short>(viewport_left_x),
        static_cast<short>(viewport_top_y),
        static_cast<short>(viewport_left_x + w - 1),
        static_cast<short>(viewport_top_y + h - 1)
    };
    WriteConsoleOutputW(hOut, buf, buf_size, buf_coord, &write_region);
    delete[] buf;

    last_drawn_row = cur_row;
    last_drawn_col = cur_col;
}

inline void TableController::focus_current_cell(table_Dau_Sach& tb, bool force_redraw)
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hOut, &csbi))
    {
        int new_buf_w = (csbi.dwSize.X > 0) ? csbi.dwSize.X : 120;
        int new_buf_h = (csbi.dwSize.Y > 0) ? csbi.dwSize.Y : 30;
        int new_view_w = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        int new_view_h = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        if (new_view_w <= 0) new_view_w = new_buf_w;
        if (new_view_h <= 0) new_view_h = new_buf_h;

        buf_w = new_buf_w;
        buf_h = new_buf_h;

        if (new_view_w != view_w || new_view_h != view_h)
        {
            view_w = new_view_w;
            view_h = new_view_h;
            if (viewport_left_x + view_w > buf_w) viewport_left_x = tc_max(0, buf_w - view_w);
            if (viewport_top_y + view_h > buf_h) viewport_top_y = tc_max(0, buf_h - view_h);
            refresh_layout_for_viewport();
            force_redraw = true;
        }
    }

    COORD vpos = get_cell_virtual_coord(tb, cur_row, (cur_col >= total_data_cols) ? (total_data_cols - 1) : cur_col);
    int max_scroll = tc_max(0, total_visual_rows - view_h);
    int new_scroll = tc_min(tc_max(scroll_y, 0), max_scroll);
    int total_rows = static_cast<int>(tb.data.size());

    if (cur_row == 0)
    {
        new_scroll = 0;
    }
    else
    {
        int top_pad = (cur_row == 1) ? 3 : 1;
        int bottom_pad = (cur_row == total_rows - 1) ? 2 : 1;

        if (vpos.Y - top_pad < new_scroll)
        {
            new_scroll = vpos.Y - top_pad;
        }
        if (vpos.Y + bottom_pad >= new_scroll + view_h)
        {
            new_scroll = vpos.Y + bottom_pad - view_h + 1;
        }

        if (new_scroll > vpos.Y) new_scroll = vpos.Y;
        if (vpos.Y >= new_scroll + view_h) new_scroll = vpos.Y - view_h + 1;
    }

    new_scroll = tc_min(tc_max(new_scroll, 0), max_scroll);

    bool need_buttons_redraw = (cur_row != last_drawn_row) ||
                               (cur_col >= total_data_cols) ||
                               (last_drawn_col >= total_data_cols);

    if (force_redraw || new_scroll != scroll_y || need_buttons_redraw)
    {
        scroll_y = new_scroll;
        set_cursor_visible(false);
        render_viewport();
    }

    if (cur_row >= 1 && cur_col >= total_data_cols)
    {
        set_cursor_visible(false);
        return;
    }

    int screen_x = viewport_left_x + vpos.X;
    int screen_y = viewport_top_y + (vpos.Y - scroll_y);
    gotoxy(screen_x, screen_y);
    set_cursor_visible(true);
}

inline void TableController::record_change(table_Dau_Sach& tb, int row, int col, const std::string& old_utf8, const std::string& new_utf8)
{
    Du_Lieu_Thay_Doi dltd;
    if (!tc_col_to_dltd(col, dltd)) return;
    int stt = get_row_stt(tb, row);

    // Lưu giá trị ban đầu lần đầu tiên ô này bị sửa
    std::string orig_utf8 = old_utf8;
    bool found_backup = false;
    for (int i = 0; i < ds_goc.sothaydoi; ++i)
    {
        if (goc_rows[static_cast<std::size_t>(i)] == row && ds_goc[i].dltd == dltd)
        {
            orig_utf8 = ds_goc[i].new_data;
            found_backup = true;
            break;
        }
    }
    if (!found_backup)
    {
        ds_goc.push({stt, dltd, old_utf8});
        goc_rows.push_back(row);
    }

    int change_idx = -1;
    for (int i = 0; i < ds_thay_doi.sothaydoi; ++i)
    {
        if (thay_doi_rows[static_cast<std::size_t>(i)] == row && ds_thay_doi[i].dltd == dltd)
        {
            change_idx = i;
            break;
        }
    }

    // Nếu sửa ngược về đúng giá trị ban đầu thì xóa khỏi ds_thay_doi
    if (new_utf8 == orig_utf8)
    {
        if (change_idx >= 0)
        {
            ds_thay_doi.erase(change_idx);
            thay_doi_rows.erase(static_cast<std::size_t>(change_idx));
        }
        return;
    }

    if (change_idx >= 0)
    {
        ds_thay_doi[change_idx].stt = stt;
        ds_thay_doi[change_idx].new_data = new_utf8;
    }
    else
    {
        ds_thay_doi.push({stt, dltd, new_utf8});
        thay_doi_rows.push_back(row);
    }
}

inline void TableController::discard_changes(table_Dau_Sach& temp_tb)
{
    for (int i = 0; i < ds_goc.sothaydoi; ++i)
    {
        int row_idx = goc_rows[static_cast<std::size_t>(i)];
        int col_idx = tc_dltd_to_col(ds_goc[i].dltd);
        if (row_idx >= 1 && row_idx < static_cast<int>(temp_tb.data.size()) && col_idx >= 2)
        {
            temp_tb.data[row_idx][col_idx].set_text(ds_goc[i].new_data);
        }
        if (original_tb_ptr != nullptr &&
            row_idx >= 1 && row_idx < static_cast<int>(original_tb_ptr->data.size()) && col_idx >= 2)
        {
            if (original_tb_ptr->data[row_idx][col_idx].get_text() != ds_goc[i].new_data)
            {
                original_tb_ptr->data[row_idx][col_idx].set_text(ds_goc[i].new_data);
            }
        }
    }

    ds_thay_doi.clear();
    thay_doi_rows.clear();
    ds_goc.clear();
    goc_rows.clear();

    capture_and_build_layout(temp_tb);
    focus_current_cell(temp_tb, true);
}

inline bool TableController::restore_original_if_aliased(table_Dau_Sach& original_tb, bool rebuild)
{
    bool touched = false;
    for (int i = 0; i < ds_goc.sothaydoi; ++i)
    {
        int row_idx = goc_rows[static_cast<std::size_t>(i)];
        int col_idx = tc_dltd_to_col(ds_goc[i].dltd);
        if (row_idx >= 1 && row_idx < static_cast<int>(original_tb.data.size()) && col_idx >= 2)
        {
            if (original_tb.data[row_idx][col_idx].get_text() != ds_goc[i].new_data)
            {
                original_tb.data[row_idx][col_idx].set_text(ds_goc[i].new_data);
                touched = true;
            }
        }
    }
    if (touched && rebuild)
    {
        original_tb.set_Dau_Sach();
        original_tb.merge();
    }
    return touched;
}

inline bool TableController::apply_changes_to_original(table_Dau_Sach& original_tb, bool rebuild)
{
    bool applied = false;
    for (int i = 0; i < ds_thay_doi.sothaydoi; ++i)
    {
        int row_idx = thay_doi_rows[static_cast<std::size_t>(i)];
        int col_idx = tc_dltd_to_col(ds_thay_doi[i].dltd);
        if (row_idx >= 1 && row_idx < static_cast<int>(original_tb.data.size()) && col_idx >= 2)
        {
            original_tb.data[row_idx][col_idx].set_text(ds_thay_doi[i].new_data);
            applied = true;
        }
    }
    if (applied && rebuild)
    {
        original_tb.set_Dau_Sach();
        original_tb.merge();
    }
    return applied;
}

inline int TableController::ask_save_dialog()
{
    is_dragging_scrollbar = false;
    HHOOK& hHook = tc_get_save_msgbox_hook();
    hHook = SetWindowsHookExW(WH_CBT, tc_save_msgbox_cbt_proc, nullptr, GetCurrentThreadId());

    int res = MessageBoxW(
        GetConsoleWindow(),
        L"Save?",
        L"Save?",
        MB_YESNOCANCEL | MB_ICONQUESTION | MB_SETFOREGROUND | MB_TOPMOST);
    prev_left_btn_down = false;

    if (hHook != nullptr)
    {
        UnhookWindowsHookEx(hHook);
        hHook = nullptr;
    }

    if (res == IDYES) return 1; // OK
    if (res == IDNO) return 2;  // Xóa thay đổi
    return 0;                   // Hủy
}

inline bool TableController::ask_delete_dialog()
{
    is_dragging_scrollbar = false;
    int res = MessageBoxW(
        GetConsoleWindow(),
        L"X\u00F3a?",
        L"X\u00F3a?",
        MB_YESNO | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST);
    prev_left_btn_down = false;
    return (res == IDYES); // Đổi thành MB_OKCANCEL và IDOK nếu thích nút OK/Cancel
}

inline void TableController::show_readonly_warning()
{
    is_dragging_scrollbar = false;
    MessageBoxW(
        GetConsoleWindow(),
        L"C\u1EA5m S\u1EEDa ISBN v\u00E0 T\u00EAn S\u00E1ch",
        L"Th\u00F4ng b\u00E1o",
        MB_OK | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST);
    prev_left_btn_down = false;
}

inline void TableController::show_dms_table(table_Dau_Sach& tb)
{
    if (cur_row < 1) return;

    int stt = get_row_stt(tb, cur_row);
    Danh_Muc_Sach* dms = Dau_Sach_Thu_Vien.get_ptr_Danh_Muc_Sach(stt);
    if (dms == nullptr)
    {
        is_dragging_scrollbar = false;
        MessageBoxW(
            GetConsoleWindow(),
            L"Kh\u00F4ng t\u00ECm th\u1EA5y Danh M\u1EE5c S\u00E1ch!",
            L"Th\u00F4ng b\u00E1o",
            MB_OK | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST);
        prev_left_btn_down = false;
        focus_current_cell(tb, true);
        return;
    }

    // Đếm và gom toàn bộ node trong Danh_Muc_Sach theo thứ tự từ đầu (đảo ngược lại do push thêm ở head)
    int n_nodes = 0;
    for (nodedms* p = dms->head; p != nullptr; p = p->next)
    {
        ++n_nodes;
    }

    nodedms** nodes = (n_nodes > 0) ? new nodedms*[n_nodes] : nullptr;
    {
        int idx = n_nodes - 1;
        for (nodedms* p = dms->head; p != nullptr && idx >= 0; p = p->next)
        {
            nodes[idx--] = p;
        }
    }

    std::wstring h_ma = utf8_to_wstring("Mã Sách");
    std::wstring h_tt = utf8_to_wstring("Trạng Thái");
    std::wstring h_vt = utf8_to_wstring("Vị Trí");
    std::wstring empty_vt = utf8_to_wstring("Chưa xếp");

    int w0 = tc_max(14, static_cast<int>(h_ma.size()));
    int w1 = tc_max(20, static_cast<int>(h_tt.size()));
    int w2 = tc_max(18, static_cast<int>(h_vt.size()));

    for (int i = 0; i < n_nodes; ++i)
    {
        std::wstring s0 = utf8_to_wstring(nodes[i]->Ma_Sach);
        std::wstring s1 = utf8_to_wstring(tc_trangthai_to_utf8(nodes[i]->trangthai));
        std::wstring s2 = nodes[i]->vitri.empty() ? empty_vt : utf8_to_wstring(nodes[i]->vitri);
        if (static_cast<int>(s0.size()) > w0) w0 = static_cast<int>(s0.size());
        if (static_cast<int>(s1.size()) > w1) w1 = static_cast<int>(s1.size());
        if (static_cast<int>(s2.size()) > w2) w2 = static_cast<int>(s2.size());
    }

    int max_avail_w = tc_min(view_w, buf_w - viewport_left_x);
    int max_avail_h = tc_min(view_h, buf_h - viewport_top_y);
    if (max_avail_w < 24 || max_avail_h < 8)
    {
        delete[] nodes;
        focus_current_cell(tb, true);
        return;
    }

    // Mỗi cột có thêm 2 dấu cách lề trái/phải: | <col0> | <col1> | <col2> |
    int box_w = (w0 + 2) + (w1 + 2) + (w2 + 2) + 4;
    if (box_w > max_avail_w)
    {
        int over = box_w - max_avail_w;
        int cut2 = tc_min(over, tc_max(0, w2 - 8));
        w2 -= cut2; over -= cut2;
        int cut0 = tc_min(over, tc_max(0, w0 - 10));
        w0 -= cut0; over -= cut0;
        int cut1 = tc_min(over, tc_max(0, w1 - 12));
        w1 -= cut1; over -= cut1;
        box_w = (w0 + 2) + (w1 + 2) + (w2 + 2) + 4;
        if (box_w > max_avail_w) box_w = max_avail_w;
    }

    int bar_x[4] = {0, w0 + 3, w0 + w1 + 6, tc_min(box_w - 1, w0 + w1 + w2 + 9)};
    int col_x[3] = {2, w0 + 5, w0 + w1 + 8};
    int col_w[3] = {w0, w1, tc_max(1, tc_min(w2, bar_x[3] - col_x[2] - 1))};

    int inner_total_w = box_w - 2;
    int display_rows = (n_nodes > 0) ? n_nodes : 1;
    // Cấu trúc: 5 dòng đầu (viền + tiêu đề + viền + header + viền) + display_rows*2 dòng dữ liệu + 2 dòng footer (hướng dẫn + viền)
    int full_box_h = 5 + display_rows * 2 + 2;
    int box_h = tc_min(full_box_h, max_avail_h);
    int visible_data_rows = tc_max(1, (box_h - 7) / 2);
    if (visible_data_rows > display_rows) visible_data_rows = display_rows;
    box_h = 5 + visible_data_rows * 2 + 2;
    if (box_h > max_avail_h) box_h = max_avail_h;

    int box_left_x = viewport_left_x + tc_max(0, (max_avail_w - box_w) / 2);
    int box_top_y = viewport_top_y + tc_max(0, (max_avail_h - box_h) / 2);

    std::string title_utf8 = "DANH MỤC SÁCH: " + Dau_Sach_Thu_Vien.get_Ten_Sach(stt) +
                             " (" + Dau_Sach_Thu_Vien.get_ISBN(stt) + ") - " +
                             std::to_string(n_nodes) + " bản";
    std::wstring w_title = tc_fit_wstring(utf8_to_wstring(title_utf8), inner_total_w - 2);
    std::wstring w_footer_nav = tc_fit_wstring(
        utf8_to_wstring("[↑↓←→] Chọn ô  [Enter/DblClick] Đổi TT/Sửa VT  [ESC] Đóng"),
        inner_total_w - 2);
    std::wstring w_footer_edit = tc_fit_wstring(
        utf8_to_wstring("[Nhập Vị Trí]  [Enter] Lưu  [ESC] Hủy sửa"),
        inner_total_w - 2);

    std::wstring border_full = L"+" + std::wstring(static_cast<std::size_t>(inner_total_w), L'-') + L"+";
    std::wstring border_cols = L"+" + std::wstring(static_cast<std::size_t>(w0 + 2), L'-') +
                               L"+" + std::wstring(static_cast<std::size_t>(w1 + 2), L'-') +
                               L"+" + std::wstring(static_cast<std::size_t>(w2 + 2), L'-') + L"+";

    WORD bg_bits     = static_cast<WORD>(default_attr & 0xF0);
    WORD border_attr = static_cast<WORD>((FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY) | bg_bits);
    WORD title_attr  = static_cast<WORD>((FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY) | bg_bits);
    WORD head_attr   = static_cast<WORD>((FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY) | bg_bits);
    WORD text_attr   = static_cast<WORD>((FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE) | bg_bits);
    WORD foot_attr   = static_cast<WORD>((FOREGROUND_GREEN | FOREGROUND_INTENSITY) | bg_bits);
    WORD tt_ok_attr  = static_cast<WORD>((FOREGROUND_GREEN | FOREGROUND_INTENSITY) | bg_bits);
    WORD tt_br_attr  = static_cast<WORD>((FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY) | bg_bits);
    WORD tt_tl_attr  = static_cast<WORD>((FOREGROUND_RED | FOREGROUND_INTENSITY) | bg_bits);
    WORD sel_attr    = static_cast<WORD>(BACKGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    WORD edit_attr   = static_cast<WORD>(BACKGROUND_GREEN | BACKGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CHAR_INFO* dms_buf = new CHAR_INFO[static_cast<std::size_t>(box_w) * static_cast<std::size_t>(box_h)];

    int dms_scroll = 0;
    int max_dms_scroll = tc_max(0, display_rows - visible_data_rows);
    int sel_row = 0;
    int sel_col = 1; // Mặc định chọn cột Trạng Thái

    bool is_editing_vitri = false;
    std::wstring edit_w;
    int edit_cursor = 0;
    int edit_scroll_x = 0;

    int last_dms_row = -1;
    int last_dms_col = -1;
    DWORD last_dms_tick = 0;

    auto ensure_sel_visible = [&]() {
        if (n_nodes <= 0) return;
        if (sel_row < 0) sel_row = 0;
        if (sel_row >= n_nodes) sel_row = n_nodes - 1;
        if (sel_row < dms_scroll) dms_scroll = sel_row;
        if (sel_row >= dms_scroll + visible_data_rows)
        {
            dms_scroll = sel_row - visible_data_rows + 1;
        }
        dms_scroll = tc_min(tc_max(dms_scroll, 0), max_dms_scroll);
    };

    auto put_line = [&](int row_idx, const std::wstring& line, WORD attr) {
        if (row_idx < 0 || row_idx >= box_h) return;
        std::size_t row_off = static_cast<std::size_t>(row_idx) * static_cast<std::size_t>(box_w);
        for (int c = 0; c < box_w; ++c)
        {
            CHAR_INFO& ci = dms_buf[row_off + static_cast<std::size_t>(c)];
            wchar_t ch = (c < static_cast<int>(line.size())) ? line[static_cast<std::size_t>(c)] : L' ';
            ci.Char.UnicodeChar = ch;
            ci.Attributes = (ch == L'+' || ch == L'-' || ch == L'|') ? border_attr : attr;
        }
    };

    auto fill_cell_attr = [&](int row_idx, int col_idx, WORD attr) {
        if (row_idx < 0 || row_idx >= box_h || col_idx < 0 || col_idx > 2) return;
        std::size_t row_off = static_cast<std::size_t>(row_idx) * static_cast<std::size_t>(box_w);
        int x1 = bar_x[col_idx] + 1;
        int x2 = tc_min(bar_x[col_idx + 1], box_w);
        for (int x = x1; x < x2; ++x)
        {
            dms_buf[row_off + static_cast<std::size_t>(x)].Attributes = attr;
        }
    };

    auto render_dms = [&]() {
        set_cursor_visible(false);

        put_line(0, border_full, border_attr);
        put_line(1, L"| " + w_title + L" |", title_attr);
        put_line(2, border_cols, border_attr);
        put_line(3, L"| " + tc_fit_wstring(h_ma, w0) + L" | " +
                    tc_fit_wstring(h_tt, w1) + L" | " +
                    tc_fit_wstring(h_vt, w2) + L" |", head_attr);
        put_line(4, border_cols, border_attr);

        int r_cur = 5;
        for (int k = 0; k < visible_data_rows && r_cur + 1 < box_h - 2; ++k)
        {
            int idx = dms_scroll + k;
            if (n_nodes == 0)
            {
                std::wstring empty_msg = tc_fit_wstring(utf8_to_wstring("(Danh mục sách trống)"), inner_total_w - 2);
                put_line(r_cur, L"| " + empty_msg + L" |", text_attr);
            }
            else if (idx < n_nodes)
            {
                std::wstring s0 = utf8_to_wstring(nodes[idx]->Ma_Sach);
                std::wstring s1 = utf8_to_wstring(tc_trangthai_to_utf8(nodes[idx]->trangthai));
                std::wstring s2 = nodes[idx]->vitri.empty() ? empty_vt : utf8_to_wstring(nodes[idx]->vitri);

                std::wstring row_str = L"| " + tc_fit_wstring(s0, w0) +
                                       L" | " + tc_fit_wstring(s1, w1) +
                                       L" | " + tc_fit_wstring(s2, w2) + L" |";
                put_line(r_cur, row_str, text_attr);

                // Tô màu theo trạng thái bản sao
                WORD st_attr = text_attr;
                if (nodes[idx]->trangthai == CHO_MUON_DUOC) st_attr = tt_ok_attr;
                else if (nodes[idx]->trangthai == DA_CO_DOC_GIA_MUON) st_attr = tt_br_attr;
                else if (nodes[idx]->trangthai == SACH_DA_THANH_LY) st_attr = tt_tl_attr;
                fill_cell_attr(r_cur, 1, st_attr);

                // Nếu là hàng đang chọn thì tô nổi ô đang focus (hoặc vẽ vùng nhập ô Vị Trí)
                if (idx == sel_row)
                {
                    if (is_editing_vitri && sel_col == 2)
                    {
                        int vw = col_w[2];
                        if (edit_cursor < edit_scroll_x) edit_scroll_x = edit_cursor;
                        if (edit_cursor >= edit_scroll_x + vw) edit_scroll_x = edit_cursor - vw + 1;
                        if (edit_scroll_x > 0 && static_cast<int>(edit_w.size()) < edit_scroll_x + vw - 1)
                        {
                            edit_scroll_x = tc_max(0, static_cast<int>(edit_w.size()) - vw + 1);
                        }

                        std::wstring vis;
                        if (edit_scroll_x < static_cast<int>(edit_w.size()))
                        {
                            vis = edit_w.substr(static_cast<std::size_t>(edit_scroll_x), static_cast<std::size_t>(vw));
                        }

                        std::size_t row_off = static_cast<std::size_t>(r_cur) * static_cast<std::size_t>(box_w);
                        fill_cell_attr(r_cur, 2, edit_attr);
                        for (int c = 0; c < vw && col_x[2] + c < bar_x[3]; ++c)
                        {
                            CHAR_INFO& ci = dms_buf[row_off + static_cast<std::size_t>(col_x[2] + c)];
                            ci.Char.UnicodeChar = (c < static_cast<int>(vis.size())) ? vis[static_cast<std::size_t>(c)] : L' ';
                            ci.Attributes = edit_attr;
                        }
                    }
                    else
                    {
                        fill_cell_attr(r_cur, sel_col, sel_attr);
                    }
                }
            }
            put_line(r_cur + 1, (k == visible_data_rows - 1) ? border_full : border_cols, border_attr);
            r_cur += 2;
        }

        if (box_h >= 2)
        {
            put_line(box_h - 2, L"| " + (is_editing_vitri ? w_footer_edit : w_footer_nav) + L" |", foot_attr);
            put_line(box_h - 1, border_full, border_attr);
        }

        COORD buf_size = {static_cast<short>(box_w), static_cast<short>(box_h)};
        COORD buf_coord = {0, 0};
        SMALL_RECT write_region = {
            static_cast<short>(box_left_x),
            static_cast<short>(box_top_y),
            static_cast<short>(box_left_x + box_w - 1),
            static_cast<short>(box_top_y + box_h - 1)
        };
        WriteConsoleOutputW(hOut, dms_buf, buf_size, buf_coord, &write_region);

        // Đặt con trỏ vào đúng ô đang chọn / vị trí đang gõ
        if (n_nodes > 0 && sel_row >= dms_scroll && sel_row < dms_scroll + visible_data_rows)
        {
            int cy = box_top_y + 5 + (sel_row - dms_scroll) * 2;
            int cx = box_left_x + col_x[sel_col];
            if (is_editing_vitri && sel_col == 2)
            {
                cx = box_left_x + col_x[2] + (edit_cursor - edit_scroll_x);
            }
            if (cx >= box_left_x && cx < box_left_x + box_w && cx < buf_w &&
                cy >= box_top_y && cy < box_top_y + box_h && cy < buf_h)
            {
                gotoxy(cx, cy);
                set_cursor_visible(true);
            }
        }
    };

    auto toggle_trang_thai = [&]() {
        if (n_nodes <= 0 || sel_row < 0 || sel_row >= n_nodes) return;
        ensure_sel_visible();
        if (nodes[sel_row]->trangthai == CHO_MUON_DUOC)
        {
            nodes[sel_row]->trangthai = SACH_DA_THANH_LY;
            render_dms();
        }
        else if (nodes[sel_row]->trangthai == SACH_DA_THANH_LY)
        {
            nodes[sel_row]->trangthai = CHO_MUON_DUOC;
            render_dms();
        }
        else
        {
            is_dragging_scrollbar = false;
            MessageBoxW(
                GetConsoleWindow(),
                utf8_to_wstring("Sách đang có độc giả mượn, không thể đổi trạng thái!").c_str(),
                utf8_to_wstring("Thông báo").c_str(),
                MB_OK | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST);
            prev_left_btn_down = false;
            render_dms();
        }
    };

    auto begin_edit_vitri = [&]() {
        if (n_nodes <= 0 || sel_row < 0 || sel_row >= n_nodes) return;
        ensure_sel_visible();
        sel_col = 2;
        edit_w.clear();
        std::wstring raw_w = utf8_to_wstring(nodes[sel_row]->vitri);
        for (std::size_t i = 0; i < raw_w.size(); ++i)
        {
            if (raw_w[i] == L'\r') continue;
            edit_w.push_back(raw_w[i] == L'\n' ? L' ' : raw_w[i]);
        }
        edit_cursor = static_cast<int>(edit_w.size());
        edit_scroll_x = 0;
        is_editing_vitri = true;
        render_dms();
    };

    auto commit_edit_vitri = [&]() {
        if (n_nodes > 0 && sel_row >= 0 && sel_row < n_nodes)
        {
            std::string final_utf8 = wstring_to_utf8(edit_w);
            if (final_utf8.find_first_not_of(" \t\r\n") == std::string::npos)
            {
                nodes[sel_row]->vitri = "";
            }
            else
            {
                nodes[sel_row]->vitri = final_utf8;
            }
        }
        is_editing_vitri = false;
    };

    auto warn_readonly_masach = [&]() {
        is_dragging_scrollbar = false;
        MessageBoxW(
            GetConsoleWindow(),
            utf8_to_wstring("Cấm sửa Mã Sách!").c_str(),
            utf8_to_wstring("Thông báo").c_str(),
            MB_OK | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST);
        prev_left_btn_down = false;
        render_dms();
    };

    render_dms();

    while (true)
    {
        KeyEventData ev = read_input_event();

        if (is_editing_vitri)
        {
            if (ev.type == InputEventType::Key)
            {
                if (ev.vk_code == VK_RETURN || ev.unicode_char == L'\r' || ev.unicode_char == L'\n')
                {
                    commit_edit_vitri();
                    render_dms();
                }
                else if (ev.vk_code == VK_ESCAPE)
                {
                    is_editing_vitri = false;
                    render_dms();
                }
                else if (ev.vk_code == VK_BACK || ev.unicode_char == L'\b')
                {
                    if (edit_cursor > 0)
                    {
                        edit_w.erase(static_cast<std::size_t>(edit_cursor - 1), 1);
                        --edit_cursor;
                        render_dms();
                    }
                }
                else if (ev.vk_code == VK_DELETE)
                {
                    if (edit_cursor < static_cast<int>(edit_w.size()))
                    {
                        edit_w.erase(static_cast<std::size_t>(edit_cursor), 1);
                        render_dms();
                    }
                }
                else if (ev.vk_code == VK_LEFT)
                {
                    if (edit_cursor > 0)
                    {
                        --edit_cursor;
                        render_dms();
                    }
                }
                else if (ev.vk_code == VK_RIGHT)
                {
                    if (edit_cursor < static_cast<int>(edit_w.size()))
                    {
                        ++edit_cursor;
                        render_dms();
                    }
                }
                else if (ev.vk_code == VK_HOME)
                {
                    edit_cursor = 0;
                    render_dms();
                }
                else if (ev.vk_code == VK_END)
                {
                    edit_cursor = static_cast<int>(edit_w.size());
                    render_dms();
                }
                else if (!ev.ctrl_pressed && ev.unicode_char >= 32 && ev.unicode_char != 127)
                {
                    edit_w.insert(static_cast<std::size_t>(edit_cursor), 1, ev.unicode_char);
                    ++edit_cursor;
                    render_dms();
                }
            }
            else if (ev.type == InputEventType::MouseLeftDown)
            {
                int rel_x = ev.mouse_x - box_left_x;
                int rel_y = ev.mouse_y - box_top_y;
                int editing_rel_y = 5 + (sel_row - dms_scroll) * 2;
                bool inside_same_cell = (rel_y == editing_rel_y && rel_x > bar_x[2] && rel_x < bar_x[3]);
                if (inside_same_cell)
                {
                    continue;
                }

                // Click ra ngoài ô Vị Trí đang nhập -> lưu lại giống Enter
                commit_edit_vitri();

                // Nếu click trúng ô dữ liệu khác trong khung DMS thì chuyển focus sang ô đó
                if (rel_x >= 0 && rel_x < box_w && rel_y >= 5 &&
                    rel_y < 5 + visible_data_rows * 2 && ((rel_y - 5) % 2 == 0))
                {
                    int hit_r = dms_scroll + (rel_y - 5) / 2;
                    int hit_c = -1;
                    for (int c = 0; c < 3; ++c)
                    {
                        if (rel_x > bar_x[c] && rel_x < bar_x[c + 1])
                        {
                            hit_c = c;
                            break;
                        }
                    }
                    if (hit_r >= 0 && hit_r < n_nodes && hit_c >= 0)
                    {
                        sel_row = hit_r;
                        sel_col = hit_c;
                        last_dms_row = hit_r;
                        last_dms_col = hit_c;
                        last_dms_tick = GetTickCount();
                    }
                }
                render_dms();
            }
            else if (ev.type == InputEventType::Resize)
            {
                commit_edit_vitri();
                break;
            }
            continue;
        }

        if (ev.type == InputEventType::Key)
        {
            if (ev.vk_code == VK_ESCAPE)
            {
                break;
            }
            if (n_nodes <= 0) continue;

            if (ev.vk_code == VK_UP)
            {
                last_dms_row = -1;
                last_dms_col = -1;
                if (sel_row > 0)
                {
                    --sel_row;
                    ensure_sel_visible();
                    render_dms();
                }
            }
            else if (ev.vk_code == VK_DOWN)
            {
                last_dms_row = -1;
                last_dms_col = -1;
                if (sel_row < n_nodes - 1)
                {
                    ++sel_row;
                    ensure_sel_visible();
                    render_dms();
                }
            }
            else if (ev.vk_code == VK_LEFT)
            {
                last_dms_row = -1;
                last_dms_col = -1;
                if (sel_col > 0)
                {
                    --sel_col;
                    render_dms();
                }
            }
            else if (ev.vk_code == VK_RIGHT)
            {
                last_dms_row = -1;
                last_dms_col = -1;
                if (sel_col < 2)
                {
                    ++sel_col;
                    render_dms();
                }
            }
            else if (ev.vk_code == VK_PRIOR)
            {
                last_dms_row = -1;
                last_dms_col = -1;
                sel_row = tc_max(0, sel_row - visible_data_rows);
                ensure_sel_visible();
                render_dms();
            }
            else if (ev.vk_code == VK_NEXT)
            {
                last_dms_row = -1;
                last_dms_col = -1;
                sel_row = tc_min(n_nodes - 1, sel_row + visible_data_rows);
                ensure_sel_visible();
                render_dms();
            }
            else
            {
                bool is_enter = (ev.vk_code == VK_RETURN || ev.unicode_char == L'\r' || ev.unicode_char == L'\n');
                bool is_back  = (ev.vk_code == VK_BACK || ev.unicode_char == L'\b');
                bool is_space = (ev.vk_code == VK_SPACE || ev.unicode_char == L' ');

                if (sel_col == 0 && (is_enter || is_back))
                {
                    last_dms_row = -1;
                    last_dms_col = -1;
                    warn_readonly_masach();
                }
                else if (sel_col == 1 && (is_enter || is_space))
                {
                    last_dms_row = -1;
                    last_dms_col = -1;
                    toggle_trang_thai();
                }
                else if (sel_col == 2 && (is_enter || is_back))
                {
                    last_dms_row = -1;
                    last_dms_col = -1;
                    begin_edit_vitri();
                }
            }
        }
        else if (ev.type == InputEventType::MouseWheel)
        {
            int delta = (ev.wheel_delta > 0) ? -2 : 2;
            int next_s = tc_min(tc_max(dms_scroll + delta, 0), max_dms_scroll);
            if (next_s != dms_scroll)
            {
                dms_scroll = next_s;
                render_dms();
            }
        }
        else if (ev.type == InputEventType::MouseLeftDown)
        {
            if (ev.mouse_x < box_left_x || ev.mouse_x >= box_left_x + box_w ||
                ev.mouse_y < box_top_y || ev.mouse_y >= box_top_y + box_h)
            {
                break;
            }

            if (n_nodes <= 0) continue;

            int rel_x = ev.mouse_x - box_left_x;
            int rel_y = ev.mouse_y - box_top_y;

            if (rel_y >= 5 && rel_y < 5 + visible_data_rows * 2 && ((rel_y - 5) % 2 == 0))
            {
                int hit_r = dms_scroll + (rel_y - 5) / 2;
                int hit_c = -1;
                for (int c = 0; c < 3; ++c)
                {
                    if (rel_x > bar_x[c] && rel_x < bar_x[c + 1])
                    {
                        hit_c = c;
                        break;
                    }
                }

                if (hit_r >= 0 && hit_r < n_nodes && hit_c >= 0)
                {
                    DWORD now = GetTickCount();
                    bool was_selected = (sel_row == hit_r && sel_col == hit_c);
                    bool is_same_last = (last_dms_row == hit_r && last_dms_col == hit_c);
                    bool is_dbl_click = ev.is_double_click ||
                                        (is_same_last && (now - last_dms_tick) <= GetDoubleClickTime());

                    sel_row = hit_r;
                    sel_col = hit_c;

                    if (was_selected && is_dbl_click)
                    {
                        last_dms_row = -1;
                        last_dms_col = -1;
                        if (hit_c == 0)
                            warn_readonly_masach();
                        else if (hit_c == 1)
                            toggle_trang_thai();
                        else if (hit_c == 2)
                            begin_edit_vitri();
                    }
                    else
                    {
                        last_dms_row = hit_r;
                        last_dms_col = hit_c;
                        last_dms_tick = now;
                        render_dms();
                    }
                }
            }
        }
        else if (ev.type == InputEventType::Resize)
        {
            break;
        }
    }

    delete[] dms_buf;
    delete[] nodes;
    focus_current_cell(tb, true);
}
inline bool TableController::show_category_dropdown(table_Dau_Sach& tb, TableAction& out_action)
{
    focus_current_cell(tb, false);

    static const char* const options_utf8[3] = {
        "Theo Thứ Tự Tên",
        "Các Thể Loại",
        "Top 10 Mượn Nhiều Nhất"
    };
    const int option_count = 3;
    const int inner_w = 26;
    const int box_w = inner_w + 2;
    const int box_h = option_count * 2 + 1;

    std::wstring w_options[option_count];
    for (int i = 0; i < option_count; ++i)
    {
        w_options[i] = utf8_to_wstring(options_utf8[i]);
    }

    int safe_w = (content_w > 0) ? content_w : 120;
    int box_left_x = viewport_left_x;
    int cell_screen_y = viewport_top_y;

    int line_idx = -1;
    int row_h = 1;
    int text_start_x = 0;
    int max_len = 1;
    if (get_cell_bounds(0, 1, line_idx, row_h, text_start_x, max_len) &&
        line_idx >= 0 && line_idx < static_cast<int>(line_visual_start.size()) &&
        toolbar_bars.size() == 3)
    {
        int bar_x = toolbar_bars[1];
        int vy = line_visual_start[static_cast<std::size_t>(line_idx)] + (bar_x / safe_w);
        int vx = bar_x % safe_w;
        box_left_x = viewport_left_x + vx;
        cell_screen_y = viewport_top_y + (vy - scroll_y);
    }
    else
    {
        COORD vpos = get_cell_virtual_coord(tb, 0, 1);
        box_left_x = viewport_left_x + tc_max(0, vpos.X - (toolbar_col_widths[1] / 2));
        cell_screen_y = viewport_top_y + (vpos.Y - scroll_y);
    }

    int max_right = tc_min(viewport_left_x + content_w, buf_w);
    int max_bottom = tc_min(viewport_top_y + view_h, buf_h);

    int top_y = cell_screen_y + 1;
    if (box_left_x + box_w > max_right) box_left_x = max_right - box_w;
    if (box_left_x < viewport_left_x) box_left_x = viewport_left_x;
    if (box_left_x < 0) box_left_x = 0;

    if (top_y + box_h > max_bottom) top_y = max_bottom - box_h;
    if (top_y < viewport_top_y) top_y = viewport_top_y;
    if (top_y < 0) top_y = 0;

    int draw_w = tc_min(box_w, max_right - box_left_x);
    int draw_h = tc_min(box_h, max_bottom - top_y);
    if (draw_w <= 0 || draw_h <= 0) return false;

    int selected_idx = 0;
    if (tb.toolbar.size() > 0)
    {
        std::string cur_mode = tb.toolbar[0][1].get_text();
        for (int i = 0; i < option_count; ++i)
        {
            if (cur_mode == options_utf8[i])
            {
                selected_idx = i;
                break;
            }
        }
    }

    WORD bg_bits = static_cast<WORD>(default_attr & 0xF0);
    WORD border_attr = static_cast<WORD>((FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE) | bg_bits);
    WORD normal_attr = border_attr;
    WORD selected_attr = static_cast<WORD>((FOREGROUND_GREEN | FOREGROUND_INTENSITY) | bg_bits);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CHAR_INFO* menu_buf = new CHAR_INFO[static_cast<std::size_t>(box_w) * static_cast<std::size_t>(box_h)];

    auto render_menu = [&]() {
        set_cursor_visible(false);

        for (int r = 0; r < box_h; ++r)
        {
            std::size_t row_off = static_cast<std::size_t>(r) * static_cast<std::size_t>(box_w);
            if (r % 2 == 0)
            {
                for (int c = 0; c < box_w; ++c)
                {
                    CHAR_INFO& ci = menu_buf[row_off + static_cast<std::size_t>(c)];
                    ci.Char.UnicodeChar = (c == 0 || c == box_w - 1) ? L'+' : L'-';
                    ci.Attributes = border_attr;
                }
            }
            else
            {
                int opt_i = r / 2;
                bool is_sel = (opt_i == selected_idx);
                std::wstring line_text = (is_sel ? L"> " : L"  ") + w_options[opt_i];
                if (static_cast<int>(line_text.size()) > inner_w)
                {
                    line_text = line_text.substr(0, static_cast<std::size_t>(inner_w));
                }

                menu_buf[row_off].Char.UnicodeChar = L'|';
                menu_buf[row_off].Attributes = border_attr;

                WORD item_attr = is_sel ? selected_attr : normal_attr;
                for (int c = 0; c < inner_w; ++c)
                {
                    CHAR_INFO& ci = menu_buf[row_off + 1 + static_cast<std::size_t>(c)];
                    ci.Char.UnicodeChar = (c < static_cast<int>(line_text.size()))
                                          ? line_text[static_cast<std::size_t>(c)]
                                          : L' ';
                    ci.Attributes = item_attr;
                }

                menu_buf[row_off + static_cast<std::size_t>(box_w - 1)].Char.UnicodeChar = L'|';
                menu_buf[row_off + static_cast<std::size_t>(box_w - 1)].Attributes = border_attr;
            }
        }

        COORD buf_size = {static_cast<short>(box_w), static_cast<short>(box_h)};
        COORD buf_coord = {0, 0};
        SMALL_RECT write_region = {
            static_cast<short>(box_left_x),
            static_cast<short>(top_y),
            static_cast<short>(box_left_x + draw_w - 1),
            static_cast<short>(top_y + draw_h - 1)
        };
        WriteConsoleOutputW(hOut, menu_buf, buf_size, buf_coord, &write_region);

        int cursor_y = top_y + selected_idx * 2 + 1;
        if (cursor_y < top_y + draw_h)
        {
            gotoxy(box_left_x + 1, cursor_y);
            set_cursor_visible(true);
        }
    };

    render_menu();

    bool exit_table = false;
    bool jump_search = false;
    int last_clicked_opt = -1;
    while (true)
    {
        KeyEventData ev = read_input_event();

        if (ev.type == InputEventType::Key)
        {
            if (tc_is_ctrl_s(ev))
            {
                int choice = ask_save_dialog();
                if (choice == 1)
                {
                    set_cursor_visible(false);
                    render_viewport();
                    out_action = TableAction::Save;
                    exit_table = true;
                    break;
                }
                if (choice == 2)
                {
                    discard_changes(tb);
                    exit_table = false;
                    break;
                }
                render_menu();
                continue;
            }
            if (tc_is_ctrl_f(ev))
            {
                jump_search = true;
                break;
            }
            if (ev.vk_code == VK_UP)
            {
                selected_idx = (selected_idx - 1 + option_count) % option_count;
                last_clicked_opt = -1;
                render_menu();
            }
            else if (ev.vk_code == VK_DOWN)
            {
                selected_idx = (selected_idx + 1) % option_count;
                last_clicked_opt = -1;
                render_menu();
            }
            else if (ev.vk_code == VK_RETURN || ev.unicode_char == L'\r' || ev.unicode_char == L'\n')
            {
                set_cursor_visible(false);
                render_viewport();
                if (selected_idx == 0)
                    out_action = TableAction::SortByName;
                else if (selected_idx == 1)
                    out_action = TableAction::GroupByCategory;
                else
                    out_action = TableAction::Top10MostBorrowedBooks;
                exit_table = true;
                break;
            }
            else if (ev.vk_code == VK_ESCAPE)
            {
                focus_current_cell(tb, true);
                exit_table = false;
                break;
            }
        }
        else if (ev.type == InputEventType::MouseLeftDown)
        {
            bool inside_box = (ev.mouse_x >= box_left_x && ev.mouse_x < box_left_x + draw_w &&
                               ev.mouse_y >= top_y && ev.mouse_y < top_y + draw_h);
            if (!inside_box)
            {
                focus_current_cell(tb, true);
                exit_table = false;
                break;
            }

            int rel_menu_y = ev.mouse_y - top_y;
            if (rel_menu_y % 2 == 1)
            {
                int clicked_opt = rel_menu_y / 2;
                if (clicked_opt >= 0 && clicked_opt < option_count)
                {
                    if (clicked_opt != selected_idx || clicked_opt != last_clicked_opt)
                    {
                        selected_idx = clicked_opt;
                        last_clicked_opt = clicked_opt;
                        render_menu();
                    }
                    else
                    {
                        set_cursor_visible(false);
                        render_viewport();
                        if (selected_idx == 0)
                            out_action = TableAction::SortByName;
                        else if (selected_idx == 1)
                            out_action = TableAction::GroupByCategory;
                        else
                            out_action = TableAction::Top10MostBorrowedBooks;
                        exit_table = true;
                        break;
                    }
                }
            }
        }
        else if (ev.type == InputEventType::MouseLeftUp)
        {
            is_dragging_scrollbar = false;
        }
        else if (ev.type == InputEventType::Resize)
        {
            focus_current_cell(tb, true);
            exit_table = false;
            break;
        }
    }

    delete[] menu_buf;
    if (jump_search)
    {
        cur_row = 0;
        cur_col = 0;
        focus_current_cell(tb, true);
        return edit_current_cell(tb, out_action);
    }
    return exit_table;
}

inline bool TableController::edit_current_cell(table_Dau_Sach& tb, TableAction& out_action)
{
    if (cur_row == 0 && cur_col == 1)
    {
        return false;
    }

    // Cấm sửa dữ liệu cột ISBN (col 0) và Tên Sách (col 1)
    if (cur_row >= 1 && (cur_col == 0 || cur_col == 1))
    {
        show_readonly_warning();
        focus_current_cell(tb, false);
        return false;
    }

    focus_current_cell(tb, false);

    int line_idx = -1;
    int row_h = 1;
    int text_start_x = 0;
    int max_len = 1;
    if (!get_cell_bounds(cur_row, cur_col, line_idx, row_h, text_start_x, max_len))
    {
        return false;
    }
    if (line_idx < 0 || line_idx >= static_cast<int>(line_visual_start.size()))
    {
        return false;
    }

    bool is_search_box = (cur_row == 0 && cur_col == 0);
    if (!is_search_box && (cur_row < 1 || cur_row >= static_cast<int>(tb.data.size())))
    {
        return false;
    }

    WORD cell_attr = sample_cell_attr(line_idx, text_start_x, max_len);
    std::string old_utf8;
    std::wstring w_val;
    int cursor_idx = 0;
    int scroll_x = 0;

    if (!is_search_box)
    {
        old_utf8 = tb.data[cur_row][cur_col].get_text();
        std::wstring raw_w = utf8_to_wstring(old_utf8);
        for (std::size_t i = 0; i < raw_w.size(); ++i)
        {
            if (raw_w[i] == L'\r') continue;
            w_val.push_back(raw_w[i] == L'\n' ? L' ' : raw_w[i]);
        }
        cursor_idx = static_cast<int>(w_val.size());
    }

    auto draw_edit_state = [&]() {
        int safe_w = (content_w > 0) ? content_w : 120;
        if (row_h > 1)
        {
            std::wstring blank_line(static_cast<std::size_t>(max_len), L' ');
            for (int r = 1; r < row_h; ++r)
            {
                write_virtual_span(line_idx + r, text_start_x, blank_line, cell_attr);
            }
        }

        int pad_left = 0;
        std::wstring visible;
        int cursor_offset = 0;

        if (is_search_box && static_cast<int>(w_val.size()) <= max_len)
        {
            scroll_x = 0;
            pad_left = (max_len - static_cast<int>(w_val.size())) / 2;
            visible = w_val;
            cursor_offset = pad_left + cursor_idx;
        }
        else
        {
            if (cursor_idx < scroll_x) scroll_x = cursor_idx;
            if (cursor_idx >= scroll_x + max_len) scroll_x = cursor_idx - max_len + 1;
            if (scroll_x > 0 && static_cast<int>(w_val.size()) < scroll_x + max_len - 1)
            {
                scroll_x = tc_max(0, static_cast<int>(w_val.size()) - max_len + 1);
            }

            if (scroll_x < static_cast<int>(w_val.size()))
            {
                visible = w_val.substr(
                    static_cast<std::size_t>(scroll_x),
                    static_cast<std::size_t>(max_len));
            }
            cursor_offset = cursor_idx - scroll_x;
        }

        std::wstring line_buf(static_cast<std::size_t>(max_len), L' ');
        for (std::size_t i = 0; i < visible.size() && static_cast<int>(pad_left + i) < max_len; ++i)
        {
            line_buf[static_cast<std::size_t>(pad_left) + i] = visible[i];
        }
        write_virtual_span(line_idx, text_start_x, line_buf, cell_attr);

        int raw_cx = text_start_x + cursor_offset;
        int vy = line_visual_start[static_cast<std::size_t>(line_idx)] + (raw_cx / safe_w);
        int vx = raw_cx % safe_w;
        gotoxy(viewport_left_x + vx, viewport_top_y + (vy - scroll_y));
        set_cursor_visible(true);
    };

    draw_edit_state();

    while (true)
    {
        KeyEventData ev = read_input_event();

        if (ev.type == InputEventType::MouseLeftDown)
        {
            if (is_search_box)
            {
                int rel_x = ev.mouse_x - viewport_left_x;
                int rel_y = ev.mouse_y - viewport_top_y;

                if (need_scrollbar() && rel_x == view_w - 1 && rel_y >= 0 && rel_y < view_h)
                {
                    continue;
                }

                int hit_r = -1;
                int hit_c = -1;
                bool hit = hit_test_cell(tb, rel_x, rel_y, hit_r, hit_c);

                // Click lại vào chính ô Tìm Kiếm thì vẫn giữ chế độ nhập
                if (hit && hit_r == 0 && hit_c == 0)
                {
                    continue;
                }

                // Click sang ô khác hoặc ra ngoài ô Tìm Kiếm -> xử lý như Enter
                last_click_row = -1;
                last_click_col = -1;
                std::string final_utf8 = wstring_to_utf8(w_val);
                if (final_utf8.find_first_not_of(" \t\r\n") == std::string::npos)
                {
                    if (hit)
                    {
                        cur_row = hit_r;
                        cur_col = hit_c;
                        last_click_row = hit_r;
                        last_click_col = hit_c;
                        last_click_tick = GetTickCount();
                    }
                    else
                    {
                        int hit_btn = hit_test_row_buttons(rel_x, rel_y);
                        if (hit_btn >= 0) cur_col = total_data_cols + hit_btn;
                    }
                    focus_current_cell(tb, true);
                    return false;
                }
                timkiem = final_utf8;
                out_action = TableAction::Search;
                return true;
            }
            continue;
        }

        if (ev.type == InputEventType::MouseLeftUp)
        {
            is_dragging_scrollbar = false;
            continue;
        }

        if (ev.type == InputEventType::Resize)
        {
            focus_current_cell(tb, true);
            if (!get_cell_bounds(cur_row, cur_col, line_idx, row_h, text_start_x, max_len) ||
                line_idx < 0 || line_idx >= static_cast<int>(line_visual_start.size()))
            {
                return false;
            }
            draw_edit_state();
            continue;
        }

        if (ev.type != InputEventType::Key)
        {
            continue;
        }

        if (tc_is_ctrl_s(ev))
        {
            int choice = ask_save_dialog();
            if (choice == 1)
            {
                if (!is_search_box)
                {
                    std::string final_utf8 = wstring_to_utf8(w_val);
                    if (final_utf8 != old_utf8)
                    {
                        record_change(tb, cur_row, cur_col, old_utf8, final_utf8);
                        tb.data[cur_row][cur_col].set_text(final_utf8);
                    }
                }
                out_action = TableAction::Save;
                return true;
            }
            if (choice == 2)
            {
                discard_changes(tb);
                return false;
            }
            draw_edit_state();
            continue;
        }

        if (tc_is_ctrl_f(ev) && !is_search_box)
        {
            cur_row = 0;
            cur_col = 0;
            focus_current_cell(tb, true);
            return edit_current_cell(tb, out_action);
        }

        if (ev.vk_code == VK_RETURN || ev.unicode_char == L'\r' || ev.unicode_char == L'\n')
        {
            std::string final_utf8 = wstring_to_utf8(w_val);
            if (is_search_box)
            {
                // Chuỗi rỗng hoặc chỉ toàn dấu cách -> khôi phục lại chữ "Tìm kiếm" và không làm gì
                if (final_utf8.find_first_not_of(" \t\r\n") == std::string::npos)
                {
                    focus_current_cell(tb, true);
                    return false;
                }
                timkiem = final_utf8;
                out_action = TableAction::Search;
                return true;
            }

            if (final_utf8 != old_utf8)
            {
                record_change(tb, cur_row, cur_col, old_utf8, final_utf8);
                tb.data[cur_row][cur_col].set_text(final_utf8);
                capture_and_build_layout(tb);
            }
            focus_current_cell(tb, true);
            return false;
        }

        if (ev.vk_code == VK_ESCAPE)
        {
            focus_current_cell(tb, true);
            return false;
        }

        if (ev.vk_code == VK_BACK || ev.unicode_char == L'\b')
        {
            if (cursor_idx > 0)
            {
                w_val.erase(static_cast<std::size_t>(cursor_idx - 1), 1);
                cursor_idx--;
                draw_edit_state();
            }
        }
        else if (ev.vk_code == VK_DELETE)
        {
            if (cursor_idx < static_cast<int>(w_val.size()))
            {
                w_val.erase(static_cast<std::size_t>(cursor_idx), 1);
                draw_edit_state();
            }
        }
        else if (ev.vk_code == VK_LEFT)
        {
            if (cursor_idx > 0)
            {
                cursor_idx--;
                draw_edit_state();
            }
        }
        else if (ev.vk_code == VK_RIGHT)
        {
            if (cursor_idx < static_cast<int>(w_val.size()))
            {
                cursor_idx++;
                draw_edit_state();
            }
        }
        else if (ev.vk_code == VK_HOME)
        {
            cursor_idx = 0;
            draw_edit_state();
        }
        else if (ev.vk_code == VK_END)
        {
            cursor_idx = static_cast<int>(w_val.size());
            draw_edit_state();
        }
        else if (!ev.ctrl_pressed && ev.unicode_char >= 32 && ev.unicode_char != 127)
        {
            w_val.insert(static_cast<std::size_t>(cursor_idx), 1, ev.unicode_char);
            cursor_idx++;
            draw_edit_state();
        }
    }
}

inline bool TableController::handle_key_event(table_Dau_Sach& tb, const KeyEventData& ev, TableAction& out_action)
{
    int total_rows = static_cast<int>(tb.data.size());

    if (tc_is_ctrl_s(ev))
    {
        last_click_row = -1;
        last_click_col = -1;
        int choice = ask_save_dialog();
        if (choice == 1)
        {
            out_action = TableAction::Save;
            return true;
        }
        if (choice == 2)
        {
            discard_changes(tb);
            return false;
        }
        focus_current_cell(tb, true);
        return false;
    }

    if (tc_is_ctrl_f(ev))
    {
        last_click_row = -1;
        last_click_col = -1;
        cur_row = 0;
        cur_col = 0;
        focus_current_cell(tb, true);
        return edit_current_cell(tb, out_action);
    }

    if (ev.vk_code == VK_UP)
    {
        last_click_row = -1;
        last_click_col = -1;
        if (cur_row > 1)
        {
            cur_row--;
        }
        else if (cur_row == 1)
        {
            cur_row = 0;
            if (cur_col > 1) cur_col = 1;
        }
        focus_current_cell(tb, false);
        return false;
    }

    if (ev.vk_code == VK_DOWN)
    {
        last_click_row = -1;
        last_click_col = -1;
        if (cur_row == 0 && total_rows > 1)
        {
            cur_row = 1;
        }
        else if (cur_row >= 1 && cur_row < total_rows - 1)
        {
            cur_row++;
        }
        focus_current_cell(tb, false);
        return false;
    }

    if (ev.vk_code == VK_LEFT)
    {
        last_click_row = -1;
        last_click_col = -1;
        if (cur_col > 0)
        {
            cur_col--;
        }
        focus_current_cell(tb, false);
        return false;
    }

    if (ev.vk_code == VK_RIGHT)
    {
        last_click_row = -1;
        last_click_col = -1;
        // Hàng dữ liệu: 0..5 (dữ liệu), 6 (Xóa), 7 (Thêm), 8 (DMS)
        int max_col = (cur_row == 0) ? 1 : (total_data_cols + 2);
        if (cur_col < max_col)
        {
            cur_col++;
        }
        focus_current_cell(tb, false);
        return false;
    }

    bool is_enter = (ev.vk_code == VK_RETURN || ev.unicode_char == L'\r' || ev.unicode_char == L'\n');
    bool is_back = (ev.vk_code == VK_BACK || ev.unicode_char == L'\b');

    if (is_enter || is_back)
    {
        last_click_row = -1;
        last_click_col = -1;
        if (cur_row == 0 && cur_col == 1)
        {
            return show_category_dropdown(tb, out_action);
        }
        if (cur_row >= 1)
        {
            if (cur_col == 0 || cur_col == 1)
            {
                show_readonly_warning();
                focus_current_cell(tb, false);
                return false;
            }
            if (is_enter && cur_col == 6) // Xóa
            {
                if (ask_delete_dialog())
                {
                    stt_delete = get_row_stt(tb, cur_row);
                    out_action = TableAction::Delete_DS;
                    return true;
                }
                focus_current_cell(tb, true);
                return false;
            }
            if (is_enter && cur_col == 7) // Thêm
            {
                out_action = TableAction::Add_DS;
                return true;
            }
            if (is_enter && cur_col == 8) // DMS
            {
                show_dms_table(tb);
                return false;
            }
            if (is_back && cur_col >= total_data_cols) // Chặn Backspace khi đứng ở 3 nút Xóa/Thêm/DMS
            {
                return false;
            }
        }
        return edit_current_cell(tb, out_action);
    }

    if (ev.vk_code == VK_ESCAPE)
    {
        out_action = TableAction::Back;
        return true;
    }

    return false;
}

inline bool TableController::handle_key(table_Dau_Sach& tb, TableAction& out_action)
{
    return handle_key_event(tb, read_key_event(), out_action);
}

inline bool TableController::handle_input(table_Dau_Sach& tb, TableAction& out_action)
{
    KeyEventData ev = read_input_event();

    if (ev.type == InputEventType::Key)
    {
        is_dragging_scrollbar = false;
        return handle_key_event(tb, ev, out_action);
    }

    if (ev.type == InputEventType::MouseWheel)
    {
        int steps = (ev.wheel_delta > 0) ? -3 : 3;
        if (ev.wheel_delta >= 120 || ev.wheel_delta <= -120)
        {
            steps = -(ev.wheel_delta / 120) * 3;
        }
        scroll_viewport_to(tb, scroll_y + steps);
        return false;
    }

    if (ev.type == InputEventType::MouseLeftDown)
    {
        int rel_x = ev.mouse_x - viewport_left_x;
        int rel_y = ev.mouse_y - viewport_top_y;

        // 1. Click thanh cuộn dọc
        if (need_scrollbar() && rel_x == view_w - 1 && rel_y >= 0 && rel_y < view_h)
        {
            last_click_row = -1;
            last_click_col = -1;
            if (rel_y == 0)
            {
                scroll_viewport_to(tb, scroll_y - 1);
            }
            else if (rel_y == view_h - 1)
            {
                scroll_viewport_to(tb, scroll_y + 1);
            }
            else
            {
                is_dragging_scrollbar = true;
                scroll_from_track_y(tb, rel_y);
            }
            return false;
        }

        // 2. Click trực tiếp vào 3 ô [ Xóa ] [ Thêm ] [ DMS ] của hàng đang chọn
        int hit_btn = hit_test_row_buttons(rel_x, rel_y);
        if (hit_btn >= 0)
        {
            last_click_row = -1;
            last_click_col = -1;
            cur_col = total_data_cols + hit_btn;
            focus_current_cell(tb, true);
            if (hit_btn == 0) // Xóa
            {
                if (ask_delete_dialog())
                {
                    stt_delete = get_row_stt(tb, cur_row);
                    out_action = TableAction::Delete_DS;
                    return true;
                }
                focus_current_cell(tb, true);
                return false;
            }
            if (hit_btn == 1) // Thêm
            {
                out_action = TableAction::Add_DS;
                return true;
            }
            if (hit_btn == 2) // DMS
            {
                show_dms_table(tb);
                return false;
            }
        }

        // 3. Click vào ô trên toolbar hoặc ô dữ liệu
        int hit_row = -1;
        int hit_col = -1;
        if (hit_test_cell(tb, rel_x, rel_y, hit_row, hit_col))
        {
            DWORD now = GetTickCount();
            bool was_selected = (cur_row == hit_row && cur_col == hit_col);
            bool is_same_last = (last_click_row == hit_row && last_click_col == hit_col);
            bool is_dbl_click = ev.is_double_click ||
                                (is_same_last && (now - last_click_tick) <= GetDoubleClickTime());

            cur_row = hit_row;
            cur_col = hit_col;

            // Ô Cách Hiển Thị: không cho nhập, click lần 2 (nhanh hay chậm) khi đã chọn sẽ mở bảng chọn
            if (hit_row == 0 && hit_col == 1)
            {
                if (was_selected)
                {
                    last_click_row = -1;
                    last_click_col = -1;
                    return show_category_dropdown(tb, out_action);
                }
                last_click_row = hit_row;
                last_click_col = hit_col;
                last_click_tick = now;
                focus_current_cell(tb, false);
                return false;
            }

            // Ô Tìm Kiếm & các ô dữ liệu: đã chọn rồi + double click -> vào như Enter
            if (was_selected && is_dbl_click)
            {
                last_click_row = -1;
                last_click_col = -1;
                return edit_current_cell(tb, out_action);
            }

            last_click_row = hit_row;
            last_click_col = hit_col;
            last_click_tick = now;
            focus_current_cell(tb, false);
        }
        else
        {
            last_click_row = -1;
            last_click_col = -1;
        }
        return false;
    }

    if (ev.type == InputEventType::MouseMove)
    {
        if (is_dragging_scrollbar && ev.left_button_down && need_scrollbar())
        {
            int rel_y = ev.mouse_y - viewport_top_y;
            scroll_from_track_y(tb, rel_y);
        }
        else
        {
            is_dragging_scrollbar = false;
        }
        return false;
    }

    if (ev.type == InputEventType::MouseLeftUp)
    {
        is_dragging_scrollbar = false;
        return false;
    }

    if (ev.type == InputEventType::Resize)
    {
        focus_current_cell(tb, true);
        return false;
    }

    return false;
}

inline TableAction TableController::run(table_Dau_Sach& original_tb)
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);

    DWORD old_in_mode = 0;
    bool mode_changed = false;
    if (hIn != INVALID_HANDLE_VALUE && GetConsoleMode(hIn, &old_in_mode))
    {
        DWORD new_mode = (old_in_mode | ENABLE_MOUSE_INPUT | ENABLE_WINDOW_INPUT | ENABLE_EXTENDED_FLAGS) &
                         ~static_cast<DWORD>(ENABLE_QUICK_EDIT_MODE | ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT);
        if (SetConsoleMode(hIn, new_mode))
        {
            mode_changed = true;
        }
    }

    original_tb_ptr = &original_tb;
    stt_delete = -1;
    ds_thay_doi.clear();
    thay_doi_rows.clear();
    ds_goc.clear();
    goc_rows.clear();
    is_dragging_scrollbar = false;
    prev_left_btn_down = false;
    last_click_row = -1;
    last_click_col = -1;
    last_click_tick = 0;
    last_drawn_row = -1;
    last_drawn_col = -1;

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hOut, &csbi))
    {
        int vw = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        int vh = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        if (vw <= 0) vw = (csbi.dwSize.X > 0) ? csbi.dwSize.X : 120;
        if (vh <= 0) vh = (csbi.dwSize.Y > 0) ? csbi.dwSize.Y : 30;

        if (csbi.srWindow.Top != 0 || csbi.srWindow.Left != 0)
        {
            SMALL_RECT target_win = {0, 0, static_cast<short>(vw - 1), static_cast<short>(vh - 1)};
            SetConsoleWindowInfo(hOut, TRUE, &target_win);
            GetConsoleScreenBufferInfo(hOut, &csbi);
        }

        buf_w = (csbi.dwSize.X > 0) ? csbi.dwSize.X : 120;
        buf_h = (csbi.dwSize.Y > 0) ? csbi.dwSize.Y : 30;
        viewport_left_x = csbi.srWindow.Left;
        viewport_top_y = csbi.srWindow.Top;
        view_w = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        view_h = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        if (view_w <= 0) view_w = buf_w;
        if (view_h <= 0) view_h = buf_h;
    }

    // Mọi thao tác hiển thị và chỉnh sửa chạy trên bảng tạm temp_tb
    table_Dau_Sach temp_tb = original_tb;
    capture_and_build_layout(temp_tb);

    int total_rows = static_cast<int>(temp_tb.data.size());
    cur_row = (total_rows > 1) ? 1 : 0;
    cur_col = 0;
    scroll_y = 0;

    focus_current_cell(temp_tb, true);

    TableAction action = TableAction::Back;
    while (!handle_input(temp_tb, action))
    {
    }

    // Chỉ chuyển thay đổi sang original_tb khi người dùng chọn OK trong hộp thoại Ctrl+S
    bool orig_changed = restore_original_if_aliased(original_tb, false);
    if (action == TableAction::Save)
    {
        orig_changed = apply_changes_to_original(original_tb, false) || orig_changed;
    }
    if (orig_changed)
    {
        original_tb.set_Dau_Sach();
        original_tb.merge();
    }

    original_tb_ptr = nullptr;

    int visible_rows = tc_min(view_h, tc_max(0, total_visual_rows - scroll_y));
    int exit_y = viewport_top_y + ((visible_rows < view_h) ? visible_rows : (view_h - 1));
    gotoxy(viewport_left_x, exit_y);
    set_cursor_visible(true);

    if (mode_changed && hIn != INVALID_HANDLE_VALUE)
    {
        SetConsoleMode(hIn, old_in_mode | ENABLE_EXTENDED_FLAGS);
    }
    return action;
}