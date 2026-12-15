    // phong cách viết
//-----------------------------------------------//
// tổ chức file healder và inplementation
// khi mà đi thi chuẩn bị sẵng số liệu trong file.
//-----------------------------------------------//

// cách tổ chức lưu trữ file
//-----------------------------------------------//
// Đầu sách và Danh mục sách//
//------------------//
// Đầu sách sẽ lưu với Danh mục sách thành 1 cụm
// Đầu sách-(Danh mục sách), Đầu Sách-(Danh mục sách)
// Đầu sách sẽ lưu có cả danh mục sách thành 1 đối tượng lưu 
// thống nhất.
// còn khi mà lấy ra ta lấy ra mỗi đầu sách vào phần nhập thông tin sách
// sau đó tạo danh mục sách 
// rồi nối Đầu sách với danh mục sách thông qua con trỏ Danh mục sách dms
//------------------//

// Thẻ độc giả và Danh sách mượn trả//
//------------------//
// Thẻ độc giả và Danh sách mượn trả sẽ lưu với nhau thành 1 cụm
// Thẻ độc giả-(Danh sách mượn trả), Thẻ độc giả-(Danh sách mượn trả) lưu tuần tự. 
// khi thêm vào thì đọc lại và thêm lại từ đầu Thẻ độc giả
// Danh sách mượn trả sẽ đc tinh chỉnh lại rồi nối với thẻ độc giả qua con trỏ.
//------------------//
//-----------------------------------------------//



// Đầu sách(DSTT):(Dau_Sach)(Danh sách đầu sách luôn tăng dần theo tên sách)
// {danh sách tuyến tính là 1 mảng con trỏ}
//------------------ Thuộc Tính -----------------//
// - String ISBN,Ten_Sach,Tac_Gia,The_Loai;
// - int So_Trang,Nam_Xuat_Ban;
// - Danh_Muc_Sach dms;(đối tuọng danh mục sách)
// - int soluong,soluongmuon;
//--------------------Hành vi--------------------//
// - Nhập thông tin đầu sách 
// - In danh sách các đầu sách trong thư viện theo từng thể loại, trong từng thể loại thì in theo thứ tự tên sách tăng dần.(duyệt tuyến tính dựa vào mã sách để phân loại nhanh để in ra)
// - Tìm thông tin sách dựa vào tên sách : in ra các thông tin mã ISBN, tên sách, tác giả, năm xuất bản, thể loại, các mã sách , trạng thái mã sách trong thư viện.(tìm kiếm dựa vào bảng chữ cái tương đương cách viết tắt)
// - In 10 sách có số lượt mượn nhiều nhất.
// - 
// - Danh_Muc_Sach tạo mã sách dựa vào Ten_Sach So_Trang Nam_Xuat_Ban sach thu may trong soluong và tăng soluong khi nhap sach loai đó.
//-----------------------------------------------//



// Danh Mục Sách(DSLKD):(Danh_Muc_Sach)
//------------------ Thuộc Tính -----------------//
// - string Ma_Sach(lưu dưới dạng set ko cho trùng)// dùng lại cấu trúng setll
// - Enum TrangThai(0: cho mượn được, 1: đã có độc giả mượn, 2: sách đã thanh lý)
// - String Vi_Tri;)
// - Danh_Muc_Sach *Node;
//--------------------Hành vi--------------------//
// đánh mã sách tự động sao cho tìm thông tin sách theo mã sách nhanh nhất.( mã sách đc đánh theo viết tắt sách + ISBN + số thứ tự)
// - Thêm 
// - Xóa. bất kỳ đâu.
//-----------------------------------------------//



// Danh sách thẻ độc giả(BST):
//------------------ Thuộc Tính -----------------//
// - long long Ma_The;(thuật toán sinh cho cân bằng 2 nhánh cây.)
// - String Ho,Ten,enum Gioi_Tinh(Nam,Nu),enum Trang_Thai_The(trạng thái thẻ = 0 khi thẻ bị khóa, trạng thái thẻ = 1 khi thẻ  đang hoạt động (được quyền mượn sách))
// - DSLKD * Node;


// - BST * left;
// - BST * right;


//--------------------Hành vi--------------------//
// - Thêm 
// - Xóa
// - Hiệu Chỉnh
// - In danh sách độc giả : in ra màn hình theo thứ tự tên+họ tăng dần hoặc theo thứ tự mã độc giả tăng dần theo yêu cầu của thủ thư.
// - Mượn sách : nhập vào mã thẻ độc giả, chương trình sẽ liệt kê các sách mà độc giả đang mượn. 
//   Mỗi độc giả chỉ được mượn tối đa 3 cuốn, không cho mượn khi giữ 1 sách quá hạn (7 ngày)
// - Trả sách 
// - Liệt kê danh sách các mã sách, tên sách mà 1 độc giả có số thẻ X đang mượn
//-----------------------------------------------//



// Danh sách mượn trả(DSLKD):
//------------------ Thuộc Tính -----------------//
// - string Ma_Sach
// - String Ngay_Muon,Ngay_Tra;(struct)
// - enum Trang_Thai(trạng thái =0 là sách đang mượn (chưa trả), =1 là đã trả, =2 : làm mất sách )
// - DsLKD *Node;


//--------------------Hành vi--------------------//
// - Thêm
// - Xóa
//-----------------------------------------------//


//Thao tác với file//
//-------------------//
// có thể lưu nhiều file .bin data/docgia/dau_sach v.v
// file docgia.bin, dau_sach.bin, danh_muc_sach.bin, muon_tra.bin
// docgia lưu tuần tự.
// dau sach lưu tuần tự.
// danh mục sách lưu có vách ngăn chứ ko thể lưu tuần tự.
// muon sách tương tự danh mục sách.
//-------------------// 

//Tương tác với giao diện
//-------------------//
//có nút bấm lưu. các thao tác xóa sửa đều chỉ là tạm thời. nếu ko bấm lưu thì sẽ ko lưu vào.
//lưu ý khi bấm nút lưu tự động duyệt mọi độc giả và sách chưa đc trả nếu quá hạn thì khóa thẻ và đánh dấu quá hạn.
//nên có 1 khung hỏi bạn có thật sự muốn xóa hay không, bạn đồng ý sửa vv.
//-------------------//

//Đối tượng bảng//
// thư viện tabulate
//-------------//

// đối tượng bắt phím//
//-------------------//
#include<iostream>
using namespace std;

int main()
{


}