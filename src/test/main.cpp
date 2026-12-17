#define NOMINMAX
#include <windows.h>
#include <iostream>
struct table_Dau_Sach;
#include "../../include/DauSach/DauSach.h"
#include "../../include/Table/table_Quanlydausach/table.h"
#include "../../include/Table/table_Quanlydausach/table_controller/table_controller.h"

using namespace std;
Danh_Sach_Dau_Sach Dau_Sach_Thu_Vien;
Danh_Sach_Dau_Sach Top10;
Danh_Sach_Dau_Sach GroupByCategory;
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

void Top10MostBorrowedBooks(Danh_Sach_Dau_Sach& Top10)// nhét 10 đầu sách đc mượn nhiều vào
{
    // Dọn dữ liệu cũ (hạ soluongmuon về 0 để delete_Dau_Sach chịu xóa)
    for (int i = Top10.n - 1; i >= 0; i--)
    {
        Dau_Sach* cur = Top10.get_ptr_Dau_Sach(i);
        if (cur != nullptr) cur->soluongmuon = 0;
        Top10.delete_Dau_Sach(i);
    }
    while (Top10.theloai.head != nullptr)
    {
        Top10.theloai.pop();
    }

    int top_idx[10];
    int top_muon[10];
    int count = 0;

    for (int i = 0; i < Dau_Sach_Thu_Vien.n; i++)
    {
        int muon = stoi(Dau_Sach_Thu_Vien.get_soluongmuon(i));
        // Nếu không muốn sách chưa ai mượn lọt top thì mở dòng dưới:
        if (muon == 0) continue;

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

    // Gán thẳng vào node[] để không bị push() gọi sort() theo Ten_Sach
    for (int i = 0; i < count; i++)
    {
        int stt = top_idx[i];
        Top10.node[i] = new Dau_Sach(
            Dau_Sach_Thu_Vien.get_ISBN(stt),
            Dau_Sach_Thu_Vien.get_Ten_Sach(stt),
            Dau_Sach_Thu_Vien.get_Tac_Gia(stt),
            Dau_Sach_Thu_Vien.get_The_Loai(stt),
            stoi(Dau_Sach_Thu_Vien.get_So_Trang(stt)),
            stoi(Dau_Sach_Thu_Vien.get_Nam_Xuat_Ban(stt)),
            stoi(Dau_Sach_Thu_Vien.get_soluong(stt))
        );
        Top10.node[i]->soluongmuon = top_muon[i];
        Top10.theloai.push(Top10.node[i]->The_Loai);
    }
    Top10.n = count;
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
    cout<<tDS.Dau_Sach;
// --- Test search: thể loại, không thấy (p == nullptr), mã sách ---
    table_Dau_Sach ftDS;
    push_search_DSDS_to_table(ftDS, "goro");
    cout << "\n=== SEARCH: goro (5 cuon) ===\n" << ftDS.Dau_Sach;

    table_Dau_Sach ftDS_rong;
    push_search_DSDS_to_table(ftDS_rong, "khongtontai");
    cout << "\n=== SEARCH: khong thay (rong, khong crash) ===\n" << ftDS_rong.Dau_Sach;

    table_Dau_Sach ftDS_ma;
    push_search_DSDS_to_table(ftDS_ma, "HPJ-BN12-00");
    cout << "\n=== SEARCH: ma sach HPJ-BN12-00 (1 cuon) ===\n" << ftDS_ma.Dau_Sach;

    // --- Test Top 10: gán tạm lượt mượn cho 12/21 cuốn để có lọc + loại bớt ---
    int fake_muon[12] = {3, 15, 7, 20, 1, 9, 12, 4, 18, 6, 11, 8};
    for (int i = 0; i < 12; i++)
    {
        Dau_Sach_Thu_Vien.node[i]->soluongmuon = fake_muon[i];
    }

    Top10MostBorrowedBooks(Top10);
    table_Dau_Sach tTop10;
    Top10.push_DSDS_to_table(tTop10);
    cout << "\n=== TOP 10 LAN 1 ===\n" << tTop10.Dau_Sach;
    for (int i = 0; i < Top10.n; i++)
    {
        cout << i + 1 << ". " << Top10.get_Ten_Sach(i)
             << " | muon: " << Top10.get_soluongmuon(i) << "\n";
    }

    // --- Test gọi lại Top 10 lần 2: kiểm tra dọn dữ liệu cũ ---
    Dau_Sach_Thu_Vien.node[0]->soluongmuon = 50;
    Top10MostBorrowedBooks(Top10);
    cout << "\n=== TOP 10 LAN 2 ===\n"
         << "n = " << Top10.n
         << " | #1: " << Top10.get_Ten_Sach(0)
         << " | muon: " << Top10.get_soluongmuon(0) << "\n";


    
//-----------------------------------//    
// --- Test gọi lại lần 2 trên bảng mới (đảm bảo theloai không bị pop mất) ---
    table_Dau_Sach tBGC_lan2;
    Dau_Sach_Thu_Vien.GroupByCategory_to_table(tBGC_lan2);
    cout << "\n=== GROUP BY CATEGORY LAN 2 (van du 5 cuon) ===\n" << tBGC_lan2.Dau_Sach;

    // --- Test đúng 1 cuốn (n == 1) ---
    Danh_Sach_Dau_Sach ds1Cuon;
    ds1Cuon.push("O01", "Only Book", "Tac Gia", "Solo", 150, 2026, 2);
    table_Dau_Sach tBGC_1;
    ds1Cuon.GroupByCategory_to_table(tBGC_1);
    cout << "\n=== GROUP BY CATEGORY (1 cuon - Only Book) ===\n" << tBGC_1.Dau_Sach;

    // --- Test xóa cuốn đại diện đầu + thêm trùng thể loại + hoa/thường ---
    Danh_Sach_Dau_Sach dsTestEdge;
    dsTestEdge.push("E01", "Aaa", "TG1", "Cat1", 100, 2020, 1);
    dsTestEdge.push("E02", "Bbb", "TG2", "Cat1", 110, 2021, 1);
    dsTestEdge.push("E03", "Zzz", "TG3", "Cat2", 120, 2022, 1);

    table_Dau_Sach tEdge1;
    dsTestEdge.GroupByCategory_to_table(tEdge1);
    cout << "\n=== EDGE 1 (2 dong: Aaa, Zzz) ===\n" << tEdge1.Dau_Sach;

    dsTestEdge.delete_Dau_Sach(0); // xóa Aaa
    table_Dau_Sach tEdge2;
    dsTestEdge.GroupByCategory_to_table(tEdge2);
    cout << "\n=== EDGE 2 (2 dong: Bbb, Zzz) ===\n" << tEdge2.Dau_Sach;

    dsTestEdge.push("E04", "Ccc", "TG4", "Cat2", 130, 2023, 1); // trùng Cat2, xếp trước Zzz
    dsTestEdge.push("E05", "Ddd", "TG5", "cat2", 140, 2024, 1); // khác hoa/thường
    table_Dau_Sach tEdge3;
    dsTestEdge.GroupByCategory_to_table(tEdge3);
    cout << "\n=== EDGE 3 (3 dong: Bbb/Cat1, Ccc/Cat2, Ddd/cat2) ===\n" << tEdge3.Dau_Sach;

    // --- Test chạy GroupByCategory trên Top10 (chứng minh không dính cứng biến toàn cục) ---
    table_Dau_Sach tTop10_BGC;
    Top10.GroupByCategory_to_table(tTop10_BGC);
    cout << "\n=== GROUP BY CATEGORY TREN TOP 10 (5 cuon) ===\n" << tTop10_BGC.Dau_Sach;

    // --- Kiểm tra danh sách theloai còn nguyên sau 2 lần gọi ---
    cout << "\n=== THE LOAI TRONG Dau_Sach_Thu_Vien ===\n";
    for (Nodell* pCheck = Dau_Sach_Thu_Vien.theloai.head; pCheck != nullptr; pCheck = pCheck->next)
    {
        cout << "- " << pCheck->data << "\n";
    }
//-----------------------------------//
    // TableController ctrl;
    // bool running = true;
    // do
    // {
    //     switch (ctrl.run(tDS))// nhận vào tham chiếu hàm nên toàn quyền sửa bảng.
    //     {
    //     case TableAction::Search:
    //         ctrl.load_search(tDS);
    //         break;
    //     case TableAction::GroupByCategory:
    //         ctrl.load_group_by_category(tDS);
    //         break;
    //     case TableAction::SelectCategory:
    //         ctrl.load_select_category(tDS);
    //         break;
    //     case TableAction::Top10MostBorrowedBooks:
    //         ctrl.load_top10_most_borrowed(tDS);
    //         break;
    //     case TableAction::Back:
    //         running = false;
    //         break;
    //     case TableAction::None:
    //         break;
    //     }
    // } while (running);
    // đưa dữ liệu vào file để lưu.
}
// đưa tDS vào trong cho table_controller.
// tDS được lưu xuống khi table_controller xác nhận,
// thì dựa vào các thay đổi mà thay đổi các dữ liệu trong Danh_Sach_Dau_Sach
// phần này thuộc diện thêm xóa sửa. mở danh mục sách.
// 
//  Tiềm kiếm sẽ trả về đối tượng:Search,GroupByCategory,SelectCategory,Top10MostBorrowedBooks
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