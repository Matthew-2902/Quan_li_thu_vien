Dau_Sach:
thuộc tính:
    string ISBN,Ten_Sach,Tac_Gia,The_Loai;
    int So_Trang,Nam_Xuat_Ban;
    int soluong=0,soluongmuon=0;
    Danh_Muc_Sach dms;
    string Ma_Sach_coban;
hành vi:
    hàm khởi tạo.

Danh_Sach_Dau_Sach chỉ có 1 đối tượng duy nhất tồn tại trong toàn chương trình.
Danh_Sach_Dau_Sach:
thuộc tính:
    Dau_Sach* node[MAX_DAUSACH]={nullptr};
    int n=0;
    setll theloai;
hành vi:
    hàm hủy
    bool delete_Dau_Sach(Dau_Sach* ds): kiểm tra số lượng mượn nếu = 0 mới cho xóa.
    push()
    sort(): dùng để sắp xếp lại toàn bộ danh sách và xóa các con trỏ bị xóa thành nullptr rồi, kiểm đếm lại số lượng thật sự.
    chuỗi hàm get() để lấy tát cả thuộc tính của Dau_Sach nhằm cho đối tượng table có thể lấy.

    void find(string timkiem,int*& p_int,int& n): nếu là mã sách thì cắt ra rồi tìm theo ISBN và viết tắt của tên.
    bước 1 tìm chính xác tên sách. nếu ko có tìm xấp sỉ gần giống. nếu quá khác thì tìm sang ISBN. rồi sang thể loại. trả về là 1 mảng số gồm các số thứ tự các đầu sách nghi ngờ. gom hết kết quả lại.
