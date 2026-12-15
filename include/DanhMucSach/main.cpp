#include <iostream>
#include <string>
using namespace std;

#include "DanhMucSach.h"

string tenTrangThai(TrangThai tt) {
    if (tt == CHO_MUON_DUOC) return "Cho muon duoc";
    if (tt == DA_CO_DOC_GIA_MUON) return "Da co doc gia muon";
    return "Sach da thanh ly";
}

TrangThai chonTrangThai() {
    int chon;
    cout << "Chon trang thai (0: Cho muon duoc, 1: Da muon, 2: Thanh ly): ";
    cin >> chon;
    if (chon == 1) return DA_CO_DOC_GIA_MUON;
    if (chon == 2) return SACH_DA_THANH_LY;
    return CHO_MUON_DUOC;
}

void inDanhSach(const Danh_Muc_Sach& dms) {
    cout << "\n--- DANH MUC SACH (Tong: " << dms.soluong_detienkhiluu << ") ---\n";
    if (dms.head == nullptr) {
        cout << "(Danh sach rong)\n";
        return;
    }
    for (nodedms* p = dms.head; p != nullptr; p = p->next) {
        cout << "Ma: " << p->Ma_Sach
             << " | Trang thai: " << tenTrangThai(p->trangthai)
             << " | Vi tri: " << p->vitri << '\n';
    }
}

int main() {
    Danh_Muc_Sach dms;
    int chon;

    while (true) {
        cout << "\n=== TEST DANH MUC SACH ===\n"
             << "1. Them sach (push)\n"
             << "2. Tim sach theo ma (find)\n"
             << "3. Doi trang thai\n"
             << "4. Doi vi tri\n"
             << "5. In tat ca\n"
             << "0. Thoat\n"
             << "Chon: ";
        cin >> chon;

        if (chon == 0) break;

        if (chon == 1) {
            string ma, vitri;
            cout << "Nhap ma sach: ";
            getline(cin >> ws, ma);
            TrangThai tt = chonTrangThai();
            cout << "Nhap vi tri: ";
            getline(cin >> ws, vitri);

            int truoc = dms.soluong_detienkhiluu;
            dms.push(ma, tt, vitri);
            if (dms.soluong_detienkhiluu == truoc) {
                cout << "-> Ma sach da ton tai, bo qua!\n";
            } else {
                cout << "-> Da them thanh cong!\n";
            }
        } else if (chon == 2) {
            string ma;
            cout << "Nhap ma sach can tim: ";
            getline(cin >> ws, ma);
            nodedms* p = dms.find(ma);
            if (p == nullptr) {
                cout << "-> Khong tim thay!\n";
            } else {
                cout << "-> Tim thay: " << p->Ma_Sach
                     << " | " << tenTrangThai(p->trangthai)
                     << " | " << p->vitri << '\n';
            }
        } else if (chon == 3) {
            string ma;
            cout << "Nhap ma sach can doi trang thai: ";
            getline(cin >> ws, ma);
            nodedms* p = dms.find(ma);
            if (!dms.change_trangthai(p, chonTrangThai())) {
                cout << "-> Khong tim thay ma sach!\n";
            } else {
                cout << "-> Da cap nhat trang thai!\n";
            }
        } else if (chon == 4) {
            string ma, vitriMoi;
            cout << "Nhap ma sach can doi vi tri: ";
            getline(cin >> ws, ma);
            cout << "Nhap vi tri moi: ";
            getline(cin >> ws, vitriMoi);
            nodedms* p = dms.find(ma);
            if (!dms.change_vitri(p, vitriMoi)) {
                cout << "-> Khong tim thay ma sach!\n";
            } else {
                cout << "-> Da cap nhat vi tri!\n";
            }
        } else if (chon == 5) {
            inDanhSach(dms);
        } else {
            cout << "Lua chon khong hop le!\n";
        }
    }

    return 0;
}