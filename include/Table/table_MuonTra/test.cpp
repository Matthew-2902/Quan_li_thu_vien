#include <iostream>
#include "../../MuonTra/MuonTra.h"
#include "table.h"
#include<windows.h>
using namespace std;

int main()
{
	SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    table_Muon_Tra tMT(24, "Thai Nguyen", "Huy Hoang", "Nam",nullptr);

    tMT.push("MS001", {10, 12, 2026}, {0, 0, 0}, Trang_Thai_Muon_Tra::DANG_MUON);
    tMT.push("MS002", {1, 11, 2026}, {15, 11, 2026}, Trang_Thai_Muon_Tra::DA_TRA);
    tMT.push("MS004", {5, 9, 2026}, {0, 0, 0}, Trang_Thai_Muon_Tra::LAM_MAT_SACH);

    cout << tMT.Muon_Tra << endl;
    return 0;
}