#define NOMINMAX
#include <windows.h>
#include <iostream>
struct table_Dau_Sach;
#include "../../include/DauSach/DauSach.h"
Danh_Sach_Dau_Sach Dau_Sach_Thu_Vien;
#include "../../include/Table/table_Quanlydausach/table.h"
#include "../../include/Table/table_Quanlydausach/table_controller/table_controller.h"

using namespace std;

Danh_Sach_Dau_Sach Top10;
Danh_Sach_Dau_Sach GroupByCategory;

    #pragma region ham phu
    // Chuẩn hóa chuỗi (xóa khoảng trắng đầu/cuối, gộp nhiều dấu cách thành 1 - an toàn cho UTF-8)
string chuan_hoa_chuoi(const string& s)
{
    string res;
    bool in_space = true;
    for (size_t i = 0; i < s.size(); i++)
    {
        char c = s[i];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        {
            if (!in_space)
            {
                res.push_back(' ');
                in_space = true;
            }
        }
        else
        {
            res.push_back(c);
            in_space = false;
        }
    }
    if (!res.empty() && res.back() == ' ')
    {
        res.pop_back();
    }
    return res;
}

// Chuẩn hóa ISBN (xóa mọi khoảng trắng, in hoa chữ cái ASCII)
string chuan_hoa_isbn(const string& s)
{
    string res;
    for (size_t i = 0; i < s.size(); i++)
    {
        char c = s[i];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
        if (c >= 'a' && c <= 'z') c -= 32;
        res.push_back(c);
    }
    return res;
}

// Chuyển chuỗi sang int an toàn (từ chối chuỗi rỗng hoặc lẫn chữ như "12a")
bool chuyen_sang_int(const string& s, int& out_val)
{
    string clean = chuan_hoa_chuoi(s);
    if (clean.empty()) return false;
    for (size_t i = 0; i < clean.size(); i++)
    {
        if (clean[i] < '0' || clean[i] > '9') return false;
    }
    try
    {
        out_val = stoi(clean);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool trung_isbn(const string& isbn)
{
    for (int i = 0; i < Dau_Sach_Thu_Vien.n; i++)
    {
        if (Dau_Sach_Thu_Vien.get_ISBN(i) == isbn) return true;
    }
    return false;
}



// Chờ Enter (trả về true) hoặc ESC (trả về false)
bool cho_enter_hoac_esc()
{
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    FlushConsoleInputBuffer(hIn);
    INPUT_RECORD ir;
    DWORD read = 0;
    while (true)
    {
        if (!ReadConsoleInputW(hIn, &ir, 1, &read) || read == 0) continue;
        if (ir.EventType == KEY_EVENT && ir.Event.KeyEvent.bKeyDown)
        {
            WORD vk = ir.Event.KeyEvent.wVirtualKeyCode;
            if (vk == VK_RETURN)
            {
                FlushConsoleInputBuffer(hIn);
                return true;
            }
            if (vk == VK_ESCAPE)
            {
                FlushConsoleInputBuffer(hIn);
                return false;
            }
        }
    }
}

// Hỏi nhập 1 chuỗi bắt buộc khác rỗng
string nhap_chuoi_bat_buoc(const string& nhan)
{
    string line;
    while (true)
    {
        cout << nhan;
        if (!getline(cin, line))
        {
            cin.clear();
            continue;
        }
        line = chuan_hoa_chuoi(line);
        if (!line.empty()) return line;
        cout << "  -> Khong duoc de trong, vui long nhap lai!\n";
    }
}

// Hỏi nhập 1 số nguyên trong khoảng [min_val, max_val]
int nhap_so_nguyen(const string& nhan, int min_val, int max_val)
{
    string line;
    int val = 0;
    while (true)
    {
        cout << nhan;
        if (!getline(cin, line))
        {
            cin.clear();
            continue;
        }
        if (chuyen_sang_int(line, val) && val >= min_val && val <= max_val)
        {
            return val;
        }
        cout << "  -> Gia tri khong hop le (" << min_val << " - " << max_val << "), nhap lai!\n";
    }
}

// Đọc 1 dòng từ console, bắt phím ESC tức thì (trả về false nếu nhấn ESC)
    bool nhap_dong_co_esc(const string& nhan, string& out)
    {
        HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        cout << nhan << flush;

        wstring ws;
        INPUT_RECORD ir;
        DWORD read = 0, written = 0;
        while (true)
        {
            if (!ReadConsoleInputW(hIn, &ir, 1, &read) || read == 0) continue;
            if (ir.EventType != KEY_EVENT || !ir.Event.KeyEvent.bKeyDown) continue;

            WORD vk = ir.Event.KeyEvent.wVirtualKeyCode;
            wchar_t ch = ir.Event.KeyEvent.uChar.UnicodeChar;
            bool ctrl = (ir.Event.KeyEvent.dwControlKeyState & (LEFT_CTRL_PRESSED | RIGHT_CTRL_PRESSED)) != 0;

            if (vk == VK_ESCAPE) { cout << "\n"; return false; }
            if (vk == VK_RETURN || ch == L'\r' || ch == L'\n') { cout << "\n"; break; }
            if (vk == VK_BACK || ch == L'\b')
            {
                if (!ws.empty())
                {
                    ws.pop_back();
                    WriteConsoleW(hOut, L"\b \b", 3, &written, nullptr);
                }
            }
            else if (!ctrl && ch >= 32 && ch != 127)
            {
                ws.push_back(ch);
                WriteConsoleW(hOut, &ch, 1, &written, nullptr);
            }
        }

        out.clear();
        ixnt len = WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), (int)ws.size(), nullptr, 0, nullptr, nullptr);
        if (len > 0)
        {
            out.resize(len);
            WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), (int)ws.size(), &out[0], len, nullptr, nullptr);
        }
        return true;
    }

// Hỏi nhập 1 chuỗi bắt buộc khác rỗng (trả về false nếu nhấn ESC)
    bool nhap_chuoi_bat_buoc(const string& nhan, string& out)
    {
        while (true)
        {
            if (!nhap_dong_co_esc(nhan, out)) return false;
            out = chuan_hoa_chuoi(out);
            if (!out.empty()) return true;
            cout << "  -> Khong duoc de trong, vui long nhap lai!\n";
        }
    }

// Hỏi nhập 1 số nguyên trong khoảng [min_val, max_val] (trả về false nếu nhấn ESC)
    bool nhap_so_nguyen(const string& nhan, int min_val, int max_val, int& out)
    {
        string line;
        while (true)
        {
            if (!nhap_dong_co_esc(nhan, line)) return false;
            if (chuyen_sang_int(line, out) && out >= min_val && out <= max_val)
            {
                return true;
            }
            cout << "  -> Gia tri khong hop le (" << min_val << " - " << max_val << "), nhap lai!\n";
        }
    }

// Quy trình nhập thêm đầu sách mới (Case Add_DS)
bool nhap_them_dau_sach()
{
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    bool da_them = false;

    while (true)
    {
        system("cls");

        // Tạo bảng rỗng chỉ để in khung tiêu đề / thanh công cụ phía trên
        table_Dau_Sach tEmpty;
        tEmpty.set_Dau_Sach();
        tEmpty.merge();
        cout << tEmpty.Dau_Sach << "\n";

        if (Dau_Sach_Thu_Vien.n >= MAX_DAUSACH)
        {
            cout << "Danh sach dau sach da day, khong the them moi!\n";
            cout << "Nhan ESC de quay lai...";
            while (cho_enter_hoac_esc()) {}
            break;
        }

        FlushConsoleInputBuffer(hIn);
        cout << "=== THEM DAU SACH MOI (ESC de huy) ===\n";

        string isbn;
        bool huy = false;
        while (true)
        {
            if (!nhap_dong_co_esc("Nhap ISBN: ", isbn)) { huy = true; break; }
            isbn = chuan_hoa_isbn(isbn);
            if (isbn.empty()) { cout << "  -> ISBN khong duoc de trong!\n"; continue; }
            if (isbn.find('-') != string::npos) { cout << "  -> ISBN khong duoc chua dau '-'!\n"; continue; }
            if (trung_isbn(isbn)) { cout << "  -> ISBN nay da ton tai trong thu vien!\n"; continue; }
            break;
        }
        if (huy) break;

        string ten_sach, tac_gia, the_loai;
        int so_trang = 0, nam_xb = 0, so_luong = 0;
        if (!nhap_chuoi_bat_buoc("Nhap Ten Sach: ", ten_sach)) break;
        if (!nhap_chuoi_bat_buoc("Nhap Tac Gia: ", tac_gia)) break;
        if (!nhap_chuoi_bat_buoc("Nhap The Loai: ", the_loai)) break;
        if (!nhap_so_nguyen("Nhap So Trang: ", 1, 100000, so_trang)) break;
        if (!nhap_so_nguyen("Nhap Nam Xuat Ban: ", 1, 2026, nam_xb)) break;
        if (!nhap_so_nguyen("Nhap So Luong ban sao: ", 1, 10000, so_luong)) break;

        Dau_Sach_Thu_Vien.push(isbn, ten_sach, tac_gia, the_loai, so_trang, nam_xb, so_luong);
        da_them = true;
        cout << "\n-> Da them thanh cong dau sach: " << ten_sach << " (" << isbn << ")\n";
        cout << "Ban co muon nhap them dau sach nua khong? [Enter]: Nhap tiep | [ESC]: Thoat\n";

        if (!cho_enter_hoac_esc())
        {
            break;
        }
    }
    system("cls");
    return da_them;
}
    #pragma endregion
void Danh_Sach_Dau_Sach::push_DSDS_to_table(table_Dau_Sach& tDS)
{
    for (int i = 0; i < n; i++)
    {
        tDS.push(i,get_ISBN(i),get_Ten_Sach(i),
            get_Tac_Gia(i),get_The_Loai(i),
            stoi(get_So_Trang(i)),stoi(get_Nam_Xuat_Ban(i))
        );
    }
}

void push_search_DSDS_to_table(table_Dau_Sach& ftDS,string timkiem)//hàm find tự động tìm trong đầu sách thư viện và ko có giá trị tái sử dụng. hàm find đa năng tìm nhiều kiểu dữ liệu nên là có search thể loại vẫn dùng nó
{
    int *p=nullptr;
    int n=0;
    Dau_Sach_Thu_Vien.find(timkiem,p,n);// lấy mảng số thứ tự về. hàm find nhận các tham số void find(string timkiem,int*& p_int,int& n);
    // sau đó push vào lần lược qua vòng lặp.
    if(p!=nullptr)
        {
        for(int i=0;i<n;i++)
            {
                ftDS.push(p[i],Dau_Sach_Thu_Vien.get_ISBN(p[i]),Dau_Sach_Thu_Vien.get_Ten_Sach(p[i]),
                Dau_Sach_Thu_Vien.get_Tac_Gia(p[i]),Dau_Sach_Thu_Vien.get_The_Loai(p[i]),
                stoi(Dau_Sach_Thu_Vien.get_So_Trang(p[i])),stoi(Dau_Sach_Thu_Vien.get_Nam_Xuat_Ban(p[i])));
            }
        Dau_Sach_Thu_Vien.delete_Darray_find(p);//bool delete_Darray_find(int*& p_int);
        }
}

void Top10MostBorrowedBooks(Danh_Sach_Dau_Sach& ds, table_Dau_Sach& tTop10)
{
    int top_idx[10];
    int top_muon[10];
    int count = 0;

    for (int i = 0; i < ds.n; i++)
    {
        if (ds.get_ptr_Dau_Sach(i) == nullptr) continue;

        int muon = 0;
        if (!chuyen_sang_int(ds.get_soluongmuon(i), muon))
            continue;
        // Nếu muốn ẩn sách chưa ai mượn thì bỏ comment dòng dưới:
        // if (muon <= 0) continue;

        if (count == 10 && muon <= top_muon[9])
            continue;

        int pos = (count < 10) ? count : 9;
        while (pos > 0 && top_muon[pos - 1] < muon)
        {
            top_muon[pos] = top_muon[pos - 1];
            top_idx[pos] = top_idx[pos - 1];
            pos--;
        }
        top_muon[pos] = muon;
        top_idx[pos] = i;

        if (count < 10)
            count++;
    }

    for (int i = 0; i < count; i++)
    {
        int stt = top_idx[i];
        int so_trang = 0, nam_xb = 0;
        chuyen_sang_int(ds.get_So_Trang(stt), so_trang);
        chuyen_sang_int(ds.get_Nam_Xuat_Ban(stt), nam_xb);

        tTop10.push(
            stt,
            ds.get_ISBN(stt),
            ds.get_Ten_Sach(stt),
            ds.get_Tac_Gia(stt),
            ds.get_The_Loai(stt),
            so_trang,
            nam_xb
        );
    }
}

void Danh_Sach_Dau_Sach::GroupByCategory_to_table(table_Dau_Sach& tBGC)
{
    for (Nodell* p = theloai.head; p != nullptr; p = p->next)
    {
        for (int i = 0; i < n; i++)
        {
            if (get_The_Loai(i) == p->data)
            {
                tBGC.push(
                    i,
                    get_ISBN(i),
                    get_Ten_Sach(i),
                    get_Tac_Gia(i),
                    get_The_Loai(i),
                    stoi(get_So_Trang(i)),
                    stoi(get_Nam_Xuat_Ban(i))
                );
                break;
            }
        }
    }
}


void Man_Hinh_QuanLyDauSach()
{
    // nhét dữ liệu vào để thao tác.
    #pragma region Du lieu test dau sach
    Dau_Sach_Thu_Vien.push("BN12","Harry peter junior","Mathew","goro",25,2026,4);
    Dau_Sach_Thu_Vien.push("BN13","Shadow of the Moon","Liam Carter","Fantasy",320,2021,5);
    Dau_Sach_Thu_Vien.push("BN14","Clean Code Basics","Robert Martin","Tech",410,2019,3);
    Dau_Sach_Thu_Vien.push("BN15","Cyber Horizon","Elena Ross","Sci-Fi",280,2024,6);
    Dau_Sach_Thu_Vien.push("BN16","Silent Harbor","Arthur Doyle","Mystery",250,2018,2);
    Dau_Sach_Thu_Vien.push("BN17","Crimson Alley","Mathew","goro",195,2025,4);
    Dau_Sach_Thu_Vien.push("BN18","Dragon Keep","Noah Evans","Fantasy",480,2020,7);
    Dau_Sach_Thu_Vien.push("BN19","Data Structures 101","Bjarne Stone","Tech",350,2022,8);
    Dau_Sach_Thu_Vien.push("BN20","Mars Colony","Isaac Cole","Sci-Fi",390,2023,5);
    Dau_Sach_Thu_Vien.push("BN21","The Last Clue","Agatha Lynn","Mystery",210,2017,3);
    Dau_Sach_Thu_Vien.push("BN22","Midnight Train","Kenji Sato","goro",160,2026,2);
    Dau_Sach_Thu_Vien.push("BN23","Silver Blade","Lucas Ward","Fantasy",295,2016,4);
    Dau_Sach_Thu_Vien.push("BN24","Modern Cpp Guide","Scott Brooks","Tech",520,2025,6);
    Dau_Sach_Thu_Vien.push("BN25","Quantum Drift","Maya Lin","Sci-Fi",310,2024,3);
    Dau_Sach_Thu_Vien.push("BN26","Broken Alibi","David Hall","Mystery",275,2021,5);
    Dau_Sach_Thu_Vien.push("BN27","Dark Woods","Mathew","goro",180,2023,6);
    Dau_Sach_Thu_Vien.push("BN28","Frost Kingdom","Olivia Reed","Fantasy",440,2022,4);
    Dau_Sach_Thu_Vien.push("BN29","Algorithm Handbook","Thomas Hayes","Tech",600,2020,5);
    Dau_Sach_Thu_Vien.push("BN30","Starlight Echo","Clara Vega","Sci-Fi",335,2026,7);
    Dau_Sach_Thu_Vien.push("BN31","Vanished Witness","Henry Forde","Mystery",260,2019,2);
    Dau_Sach_Thu_Vien.push("BN32","Neon Rain","Hana Park","goro",220,2025,3);
    #pragma endregion
    // lấy dữ liệu từ file

    // Kiểm soát table và Dau_Sach.
    table_Dau_Sach tDS;
    Dau_Sach_Thu_Vien.push_DSDS_to_table(tDS);

  
    TableController ctrl;
    // 0: Mặc định (Theo Thứ Tự Tên), 1: Search, 2: GroupByCategory, 3: Top10
    int che_do = 0;
    string tu_khoa_tim_kiem = "";
    bool dang_chay = true;

    while (dang_chay)
    {
        table_Dau_Sach bang_hien_tai;

        if (che_do == 0)
        {
            Dau_Sach_Thu_Vien.push_DSDS_to_table(bang_hien_tai);
        }
        else if (che_do == 1)
        {
            push_search_DSDS_to_table(bang_hien_tai, tu_khoa_tim_kiem);
        }
        else if (che_do == 2)
        {
            Dau_Sach_Thu_Vien.GroupByCategory_to_table(bang_hien_tai);
        }
        else if (che_do == 3)
        {
            Top10MostBorrowedBooks(Dau_Sach_Thu_Vien, bang_hien_tai);
        }

        TableAction action = ctrl.run(bang_hien_tai);

        switch (action)
        {
        case TableAction::Search:
            tu_khoa_tim_kiem = chuan_hoa_chuoi(ctrl.timkiem);
            che_do = 1;
            break;

        case TableAction::GroupByCategory:
            che_do = 2;
            break;

        case TableAction::Top10MostBorrowedBooks:
            che_do = 3;
            break;

        case TableAction::Save:
        {
            bool co_loi_so = false;
            for (int i = 0; i < ctrl.ds_thay_doi.sothaydoi; ++i)
            {
                cac_thay_doi td = ctrl.ds_thay_doi[i];
                Dau_Sach* ds = Dau_Sach_Thu_Vien.get_ptr_Dau_Sach(td.stt);
                if (ds == nullptr) continue;

                switch (td.dltd)
                {
                case Du_Lieu_Thay_Doi::Tac_Gia:
                {
                    string val = chuan_hoa_chuoi(td.new_data);
                    if (!val.empty()) ds->Tac_Gia = val;
                    break;
                }
                case Du_Lieu_Thay_Doi::The_Loai:
                {
                    string val = chuan_hoa_chuoi(td.new_data);
                    if (!val.empty())
                    {
                        ds->The_Loai = val;
                        Dau_Sach_Thu_Vien.theloai.push(val);
                    }
                    break;
                }
                case Du_Lieu_Thay_Doi::So_Trang:
                {
                    int so_trang = 0;
                    if (chuyen_sang_int(td.new_data, so_trang) && so_trang > 0)
                    {
                        ds->So_Trang = so_trang;
                    }
                    else
                    {
                        co_loi_so = true;
                    }
                    break;
                }
                case Du_Lieu_Thay_Doi::Nam_Xuat_Ban:
                {
                    int nam_xb = 0;
                    if (chuyen_sang_int(td.new_data, nam_xb) && nam_xb > 0 && nam_xb <= 2026)
                    {
                        ds->Nam_Xuat_Ban = nam_xb;
                    }
                    else
                    {
                        co_loi_so = true;
                    }
                    break;
                }
                }
            }

            if (co_loi_so)
            {
                MessageBoxW(
                    GetConsoleWindow(),
                    L"M\u1ED9t s\u1ED1 \u00F4 S\u1ED1 Trang / N\u0103m Xu\u1EA5t B\u1EA3n kh\u00F4ng h\u1EE3p l\u1EC7 n\u00EAn \u0111\u00E3 b\u1ECF qua!",
                    L"C\u1EA3nh b\u00E1o",
                    MB_OK | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST);
            }
            break;
        }

        case TableAction::Delete_DS:
        {
            if (!Dau_Sach_Thu_Vien.delete_Dau_Sach(ctrl.stt_delete))
            {
                MessageBoxW(
                    GetConsoleWindow(),
                    L"Kh\u00F4ng th\u1EC3 x\u00F3a \u0111\u1EA7u s\u00E1ch (s\u00E1ch \u0111ang c\u00F3 \u0111\u1ED9c gi\u1EA3 m\u01B0\u1EE3n ho\u1EB7c kh\u00F4ng h\u1EE3p l\u1EC7)!",
                    L"Th\u00F4ng b\u00E1o",
                    MB_OK | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST);
            }
            break;
        }
        case TableAction::SortByName:
            che_do = 0;
            break;
        case TableAction::Add_DS:
            if (nhap_them_dau_sach())
                che_do = 0; // Quay về bảng đầy đủ để thấy ngay đầu sách vừa thêm
            break;

        case TableAction::Back:
            if (che_do != 0)
                che_do = 0;
            else
                dang_chay = false;
            break;
    }

    }
    
// đưa dữ liệu vào file để lưu.
}
// đưa tDS vào trong cho table_controller.
// tDS được lưu xuống khi table_controller xác nhận,
// thì dựa vào các thay đổi mà thay đổi các dữ liệu trong Danh_Sach_Dau_Sach
// phần này thuộc diện thêm xóa sửa. mở danh mục sách.
// 
//  Tiềm kiếm sẽ trả về đối tượng:Search,GroupByCategory,Top10MostBorrowedBooks
//

//void Man_Hinh_QuanLyTheDocGia()
//{
//
//}
//void Man_Hinh_Chinh()
//{
//    
//}
int main()
{
    // Thiết lập bảng mã UTF-8 cho đầu vào và đầu ra
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Man_Hinh_QuanLyDauSach();
}