#include <iostream>
#include <windows.h>
#include "table.h"
#include "../../MuonTra/MuonTra.h"
using namespace std;

void Danh_Sach_Muon_Tra::push_data_to_table(table_Muon_Tra& tMT)
{
    for (Muon_Tra* p = head; p != nullptr; p = p->next)
    {
        tMT.push(p->Ma_Sach, p->Ngay_Muon, p->Ngay_Tra, p->Trang_Thai);
    }
}

void in_thong_so(Danh_Sach_Muon_Tra& dsmt, date today, const string& tieu_de)
{
    cout << "=== " << tieu_de << " ===\n";
    cout << "Dang giu (currently_borrowed): " << dsmt.get_currently_borrowed()
         << " | Tong ban ghi luu: " << dsmt.get_soluong_detienkhiluu() << "\n";
    cout << "Co sach qua han (" << today.day << "/" << today.month << "/" << today.year << "): "
         << (dsmt.Co_Sach_Qua_Han(today) ? "CO" : "KHONG") << "\n";
    cout << "Co sach bi mat: " << (dsmt.Co_Sach_Bi_Mat() ? "CO" : "KHONG") << "\n\n";
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    date today = {23, 12, 2026};
    Danh_Sach_Muon_Tra dsmt;

    // 1. Nap du lieu tu file (du 3 trang thai + co lich su trung ma MS001 + co cuon qua han)
    dsmt.push_from_file("MS001", {1, 11, 2026},  {15, 11, 2026}, Trang_Thai_Muon_Tra::DA_TRA);
    dsmt.push_from_file("MS001", {10, 12, 2026}, {0, 0, 0},      Trang_Thai_Muon_Tra::DANG_MUON); // qua han > 7 ngay
    dsmt.push_from_file("MS002", {20, 12, 2026}, {0, 0, 0},      Trang_Thai_Muon_Tra::DANG_MUON);
    dsmt.push_from_file("MS004", {5, 9, 2026},   {0, 0, 0},      Trang_Thai_Muon_Tra::LAM_MAT_SACH);

    table_Muon_Tra tMT(24, "Thai Nguyen", "Huy Hoang", "Nam", &dsmt);
    dsmt.push_data_to_table(tMT);

    in_thong_so(dsmt, today, "1. SAU KHI NAP TU FILE");
    cout << tMT.Muon_Tra << "\n\n";

    // 2. Test thao tac: muon khi day -> tra -> bao mat -> den tien -> muon moi
    cout << "--- Test thao tac ---\n";
    cout << "Muon MS005 khi dang giu 3/3 (co 1 mat): "
         << (dsmt.push("MS005", today) ? "THANH CONG (LOI)" : "BI CHAN (DUNG)") << "\n";

    cout << "Tra MS001 (DANG_MUON -> DA_TRA): "
         << (dsmt.change_trangthai("MS001", Trang_Thai_Muon_Tra::DA_TRA, today) ? "OK" : "FAIL") << "\n";

    cout << "Bao mat MS002 (DANG_MUON -> LAM_MAT_SACH): "
         << (dsmt.Mat_Sach("MS002")) << "\n";

    cout << "Den tien MS004 (LAM_MAT_SACH -> DA_TRA): "
         << (dsmt.change_trangthai("MS004", Trang_Thai_Muon_Tra::DA_TRA, today) ? "OK" : "FAIL") << "\n";

    cout << "Muon moi MS005 sau khi trong slot: "
         << (dsmt.push("MS005", today) ? "OK" : "FAIL") << "\n\n";

    // Render bang moi sau khi cap nhat dsmt
    table_Muon_Tra tMT_sau(24, "Thai Nguyen", "Huy Hoang", "Nam", &dsmt);
    dsmt.push_data_to_table(tMT_sau);

    in_thong_so(dsmt, today, "2. SAU KHI CAP NHAT");
    cout << tMT_sau.Muon_Tra << endl;
    cin.get();
    return 0;
}