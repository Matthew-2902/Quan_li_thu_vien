#include <iostream>
#include <string>
// Chinh lai duong dan nay tuy theo vi tri dat file main.cpp
#include "../DauSach/DauSach.h"

using namespace std;

// Ham phu tro: in thong tin 1 dau sach thong qua bo ham get_* va 5 ham cua Danh_Muc_Sach
void in_dau_sach(Danh_Sach_Dau_Sach& dsds, int stt)
{
    Dau_Sach* ptr = dsds.get_ptr_Dau_Sach(stt);
    if (ptr == nullptr)
    {
        cout << "-> Khong ton tai dau sach tai stt = " << stt << endl;
        return;
    }

    Danh_Muc_Sach* dms = dsds.get_ptr_Danh_Muc_Sach(stt);
    cout << "[" << stt << "] ISBN: " << dsds.get_ISBN(stt)
         << " | Ten: " << dsds.get_Ten_Sach(stt)
         << " | Tac gia: " << dsds.get_Tac_Gia(stt)
         << " | The loai: " << dsds.get_The_Loai(stt)
         << " | Trang: " << dsds.get_So_Trang(stt)
         << " | Nam XB: " << dsds.get_Nam_Xuat_Ban(stt)
         << " | SL: " << dsds.get_soluong(stt)
         << " | Dang muon: " << dsds.get_soluongmuon(stt)
         << " | SL trong DMS: " << (dms ? dms->get_soluong_detienkhiluu() : 0)
         << endl;
}

void in_toan_bo(Danh_Sach_Dau_Sach& dsds)
{
    cout << "--- DANH SACH DAU SACH (Tong: " << dsds.n << ") ---\n";
    for (int i = 0; i < dsds.n; i++)
    {
        in_dau_sach(dsds, i);
    }
    cout << "------------------------------------------\n\n";
}

int main()
{
    Danh_Sach_Dau_Sach dsds;

    // =================================================================
    // TEST 1: PUSH & TU DONG SORT THEO TEN SACH + TU DONG TAO DMS
    // =================================================================
    cout << "=== TEST 1: PUSH & AUTO SORT ===\n";
    dsds.push("ISBN001", "Giai Thuat Va Lap Trinh", "Le Minh Hoang", "Tin Hoc", 350, 2020, 3);
    dsds.push("ISBN002", "Cau Truc Du Lieu", "Nguyen Van A", "Tin Hoc", 280, 2021, 2);
    dsds.push("ISBN003", "Toan Roi Rac", "Nguyen Duc Nghia", "Toan Hoc", 400, 2019, 4);
    dsds.push("ISBN004", "An Mang Tren Chuyen Tau", "Agatha Christie", "Trinh Tham", 250, 2018, 2);

    // Ky vong thu tu sau khi sort: An Mang -> Cau Truc -> Giai Thuat -> Toan Roi Rac
    in_toan_bo(dsds);

    // Test truy cap ngoai pham vi
    cout << "Test get ngoai pham vi (stt = 99): \"" << dsds.get_Ten_Sach(99) << "\"\n\n";

    // =================================================================
    // TEST 2: TUONG TAC VOI DANH MUC SACH QUA 5 HAM CHO PHEP
    // =================================================================
    cout << "=== TEST 2: THAO TAC DANH MUC SACH ===\n";
    // Lay DMS cua cuon dau tien ("An Mang Tren Chuyen Tau" -> ma co ban: AMTCT-ISBN004-)
    Danh_Muc_Sach* dms0 = dsds.get_ptr_Danh_Muc_Sach(0);
    if (dms0 != nullptr)
    {
        // 1. find()
        nodedms* ban_sao_0 = dms0->find("AMTCT-ISBN004-00");
        if (ban_sao_0 != nullptr)
        {
            // 2. change_vitri() & 3. change_trangthai()
            dms0->change_vitri(ban_sao_0, "Ke A1 - Tang 2");
            dms0->change_trangthai(ban_sao_0, DA_CO_DOC_GIA_MUON);

            cout << "Tim thay ma: " << ban_sao_0->Ma_Sach
                 << " | Trang thai moi: " << ban_sao_0->trangthai
                 << " | Vi tri moi: " << ban_sao_0->vitri << endl;
        }

        // 4. push() them 1 ban sao thu cong & 5. get_soluong_detienkhiluu()
        dms0->push("AMTCT-ISBN004-02", CHO_MUON_DUOC, "Ke A1 - Tang 2");
        cout << "Tong ban sao trong DMS sau khi push them: "
             << dms0->get_soluong_detienkhiluu() << "\n\n";
    }

    // =================================================================
    // TEST 3: HAM FIND DA TANG & GIAI PHONG MANG DONG
    // =================================================================
    cout << "=== TEST 3: FIND DA TANG ===\n";
    int* kq = nullptr;
    int so_kq = 0;

    // 3.1 Tim theo ma ban sao
    dsds.find("CTDL-ISBN002-01", kq, so_kq);
    cout << "Tim 'CTDL-ISBN002-01' -> " << so_kq << " ket qua:\n";
    for (int i = 0; i < so_kq; i++) in_dau_sach(dsds, kq[i]);
    dsds.delete_Darray_find(kq);

    // 3.2 Tim xap xi ten sach
    dsds.find("Lap Trinh", kq, so_kq);
    cout << "Tim 'Lap Trinh' -> " << so_kq << " ket qua:\n";
    for (int i = 0; i < so_kq; i++) in_dau_sach(dsds, kq[i]);
    dsds.delete_Darray_find(kq);

    // 3.3 Tim theo the loai
    dsds.find("Tin Hoc", kq, so_kq);
    cout << "Tim 'Tin Hoc' -> " << so_kq << " ket qua:\n";
    for (int i = 0; i < so_kq; i++) in_dau_sach(dsds, kq[i]);
    dsds.delete_Darray_find(kq);

    // 3.4 Tim khong thay
    dsds.find("Khong Ton Tai", kq, so_kq);
    cout << "Tim 'Khong Ton Tai' -> " << so_kq << " ket qua (kq == nullptr: "
         << (kq == nullptr ? "true" : "false") << ")\n\n";

    // =================================================================
    // TEST 4: XOA DAU SACH (delete_Dau_Sach)
    // =================================================================
    cout << "=== TEST 4: DELETE DAU SACH ===\n";
    Dau_Sach* ds_can_xoa = dsds.get_ptr_Dau_Sach(1); // "Cau Truc Du Lieu"

    // Truong hop 1: Dang co nguoi muon -> khong cho xoa
    ds_can_xoa->soluongmuon = 1;
    bool ok1 = dsds.delete_Dau_Sach(ds_can_xoa);
    cout << "Xoa khi soluongmuon = 1 -> " << (ok1 ? "Thanh cong" : "That bai (Dung logic)") << endl;

    // Truong hop 2: Tra het sach -> cho xoa
    ds_can_xoa->soluongmuon = 0;
    bool ok2 = dsds.delete_Dau_Sach(ds_can_xoa);
    cout << "Xoa khi soluongmuon = 0 -> " << (ok2 ? "Thanh cong" : "That bai")
         << " | Con tro sau xoa == nullptr: " << (ds_can_xoa == nullptr ? "true" : "false") << "\n\n";

    in_toan_bo(dsds);

    return 0;
}