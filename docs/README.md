# Tài Liệu Luồng Thực Thi — Màn Hình Quản Lý Đầu Sách

Tài liệu này mô tả chi tiết luồng xử lý của từng thao tác trong hệ thống Quản lý Đầu sách, bao gồm sự phối hợp giữa **tầng điều phối (`main.cpp`)**, **tầng giao diện (`TableController`, `table_Dau_Sach`)** và **tầng dữ liệu (`Danh_Sach_Dau_Sach`, `Danh_Muc_Sach`)**.

---

## 1. Luồng Khởi Động & Nạp Dữ Liệu (`file_Dau_Sach_input`)

1. **Thiết lập môi trường:** Chương trình cấu hình bảng mã `UTF-8` cho luồng nhập/xuất của console Windows, sau đó gọi `Man_Hinh_QuanLyDauSach()`.
2. **Dọn dẹp bộ nhớ tạm:** Trước khi nạp dữ liệu, hàm `file_Dau_Sach_input` giải phóng toàn bộ đầu sách hiện có trong RAM (`Dau_Sach_Thu_Vien`) và làm rỗng danh sách liên kết `theloai`.
3. **Kiểm tra và mở file nhị phân:** Mở đồng thời 2 file `Dau_Sach.bin` và `Danh_Muc_Sach.bin` ở chế độ đọc nhị phân.
   * **Trường hợp không tìm thấy file (hoặc file rỗng):**
     * Đóng luồng file.
     * Tự động khởi tạo 1 đầu sách mặc định (`ISBN: 007`, `Tên sách: Kẻ khởi tạo`, `Tác giả: Matthew Method`, `Thể loại: fantaci`, `Số trang: 0`, `Năm XB: 0`, `Số lượng: 1`).
     * Gọi ngay `file_Dau_Sach_save` để tạo sẵn 2 file `.bin` trên ổ cứng, tránh tình trạng bảng rỗng không hiện nút thao tác.
   * **Trường hợp mở file thành công:**
     * Đọc tuần tự từng khối cấu trúc tĩnh `Dau_Sach_Bin` từ `Dau_Sach.bin`.
     * Khởi tạo `Dau_Sach` mới với tham số `soluong = 0` để danh sách bản sao (`dms`) rỗng, tránh việc constructor tự sinh thừa bản sao mặc định.
     * Khôi phục lại `Ma_Sach_coban`, `soluong`, `soluongmuon`, cập nhật danh sách `theloai` và đưa vào mảng `node[]`.
     * **Ánh xạ 1-1 sang `Danh_Muc_Sach.bin`:** Đọc liên tiếp đúng `so_ban_sao` khối `NodeDMS_Bin` tương ứng với đầu sách vừa đọc, chuyển đổi trạng thái và đẩy vào `dms` của đầu sách đó.
4. **Hoàn tất nạp:** Đóng cả 2 file và gọi `sort()` để đảm bảo danh sách đầu sách luôn được sắp xếp tăng dần theo tên sách.

---

## 2. Vòng Lặp Điều Phối Chính (`Man_Hinh_QuanLyDauSach`)

Hệ thống vận hành theo mô hình vòng lặp trạng thái (`while (dang_chay)`) dựa trên biến `che_do`:
* **`che_do = 0`:** Hiển thị toàn bộ đầu sách theo thứ tự tên (Mặc định).
* **`che_do = 1`:** Hiển thị kết quả tìm kiếm theo `tu_khoa_tim_kiem`.
* **`che_do = 2`:** Hiển thị danh sách gom nhóm theo thể loại.
* **`che_do = 3`:** Hiển thị Top 10 sách được mượn nhiều nhất.

**Trình tự mỗi vòng lặp:**
1. Khởi tạo một bảng hiển thị mới (`bang_hien_tai`).
2. Dựa vào `che_do`, trích xuất dữ liệu từ `Dau_Sach_Thu_Vien` đổ vào `bang_hien_tai` (mỗi dòng luôn đính kèm chỉ số `stt` gốc trong `Dau_Sach_Thu_Vien` để không bị lệch khi sửa/xóa).
3. Chuyển quyền điều khiển cho `ctrl.run(bang_hien_tai)` để vẽ giao diện, lắng nghe thao tác chuột/bàn phím và trả về một hành động (`TableAction`).
4. Phân nhánh xử lý theo `TableAction` nhận được.

---

## 3. Luồng Xử Lý Từng Thao Tác (`TableAction`)

### 3.1. Tìm Kiếm (`TableAction::Search`)
1. Nhận chuỗi tìm kiếm từ `ctrl.timkiem`, tiến hành chuẩn hóa chuỗi (xóa khoảng trắng thừa).
2. Lưu vào `tu_khoa_tim_kiem` và chuyển `che_do = 1`.
3. Ở vòng lặp kế tiếp, gọi `push_search_DSDS_to_table`:
   * Gọi hàm `find()` của `Dau_Sach_Thu_Vien` (tìm theo thứ tự ưu tiên: Mã sách -> Tên sách chính xác -> Tên sách gần đúng -> ISBN và Thể loại).
   * Nhận về mảng động chứa các chỉ số `stt` gốc khớp điều kiện.
   * Đổ các đầu sách tương ứng vào `bang_hien_tai`.
   * Gọi `delete_Darray_find()` để giải phóng mảng động.

### 3.2. Sắp Xếp Theo Tên (`TableAction::SortByName`)
1. Đặt lại `che_do = 0`.
2. Ở vòng lặp kế tiếp, hệ thống gọi `push_DSDS_to_table` để đổ toàn bộ `Dau_Sach_Thu_Vien` (vốn đã được sắp xếp theo tên) lên bảng.

### 3.3. Gom Nhóm Theo Thể Loại (`TableAction::GroupByCategory`)
1. Đặt `che_do = 2`.
2. Ở vòng lặp kế tiếp, gọi `GroupByCategory_to_table`:
   * Duyệt tuần tự qua từng nút trong danh sách liên kết `theloai`.
   * Tìm và đổ đầu sách tương ứng với từng thể loại vào `bang_hien_tai`.

### 3.4. Top 10 Sách Mượn Nhiều Nhất (`TableAction::Top10MostBorrowedBooks`)
1. Đặt `che_do = 3`.
2. Ở vòng lặp kế tiếp, gọi `Top10MostBorrowedBooks`:
   * Duyệt toàn bộ `Dau_Sach_Thu_Vien`, chuyển `soluongmuon` sang số nguyên.
   * Chèn và giữ lại tối đa 10 chỉ số `stt` có lượt mượn cao nhất theo thứ tự giảm dần.
   * Đổ lần lượt các đầu sách trong Top 10 vào `bang_hien_tai`.

### 3.5. Sửa Thông Tin Trực Tiếp Tại Ô (`TableAction::Save`)
1. Duyệt qua toàn bộ danh sách thay đổi (`ctrl.ds_thay_doi`) mà người dùng đã chỉnh sửa trong `TableController`.
2. Với mỗi thay đổi, dùng `td.stt` truy xuất con trỏ `Dau_Sach*` gốc.
3. Kiểm tra và cập nhật theo từng trường dữ liệu:
   * **Tác giả:** Chuẩn hóa chuỗi, nếu khác rỗng thì cập nhật.
   * **Thể loại:** Chuẩn hóa chuỗi, nếu khác rỗng thì cập nhật và đẩy thêm vào danh sách liên kết `theloai`.
   * **Số trang:** Chuyển sang số nguyên an toàn, chỉ cập nhật nếu `> 0`; ngược lại đánh dấu `co_loi_so = true`.
   * **Năm xuất bản:** Chuyển sang số nguyên an toàn, chỉ cập nhật nếu nằm trong khoảng `1..2026`; ngược lại đánh dấu `co_loi_so = true`.
4. Nếu có bất kỳ ô số nào không hợp lệ (`co_loi_so == true`), hiển thị hộp thoại cảnh báo `MessageBoxW` thông báo các ô lỗi đã bị bỏ qua.

### 3.6. Thêm Đầu Sách Mới (`TableAction::Add_DS`)
1. Gọi hàm `nhap_them_dau_sach()` để chuyển sang màn hình nhập liệu:
   * Xóa màn hình và in phần khung tiêu đề bảng phía trên.
   * Kiểm tra giới hạn mảng (`n >= MAX_DAUSACH`); nếu đầy thì báo lỗi và chờ nhấn `ESC` để quay lại.
   * Lần lượt yêu cầu nhập các thông tin (mọi bước đều hỗ trợ nhấn **`ESC`** để hủy ngang và quay về bảng ngay lập tức):
     * **ISBN:** Chuẩn hóa (xóa khoảng trắng, in hoa), bắt buộc khác rỗng, không chứa dấu `-` và không được trùng với ISBN đã có.
     * **Tên sách, Tác giả, Thể loại:** Chuẩn hóa chuỗi, bắt buộc khác rỗng.
     * **Số trang (`1..100000`), Năm XB (`1..2026`), Số lượng bản sao (`1..10000`):** Bắt buộc là số nguyên hợp lệ trong phạm vi cho phép.
   * Gọi `Dau_Sach_Thu_Vien.push(...)`: hệ thống tự thêm thể loại, tự sinh `Ma_Sach_coban`, tự tạo đủ số bản sao trong `dms` (trạng thái mặc định `CHO_MUON_DUOC`) và tự gọi `sort()`.
   * Hỏi người dùng muốn nhập tiếp (`Enter`) hay thoát (`ESC`).
2. Nếu đã thêm ít nhất 1 đầu sách thành công, đặt `che_do = 0` để quay về bảng đầy đủ và hiển thị ngay đầu sách mới.

### 3.7. Xóa Đầu Sách (`TableAction::Delete_DS`)
1. Gọi `Dau_Sach_Thu_Vien.delete_Dau_Sach(ctrl.stt_delete)`.
2. Tầng dữ liệu kiểm tra tính hợp lệ của `stt` và điều kiện nghiệp vụ (`soluongmuon == 0`).
   * **Nếu đang có độc giả mượn hoặc `stt` không hợp lệ:** Từ chối xóa và hiển thị `MessageBoxW` cảnh báo.
   * **Nếu hợp lệ:** Giải phóng bộ nhớ đầu sách (kèm toàn bộ `dms` bên trong), dồn mảng `node[]` và giảm `n`.

### 3.8. Xem & Sửa Danh Mục Sách (DMS)
1. Được kích hoạt trực tiếp từ dòng đang chọn trong `TableController` (dựa vào `stt` gốc của dòng đó).
2. Truy cập thẳng danh sách bản sao thông qua `get_ptr_Danh_Muc_Sach(stt)`.
3. Đảo chiều hiển thị (vì `dms` lưu kiểu chèn đầu) để liệt kê đúng thứ tự mã sách (`00, 01, 02...`), cho phép người dùng tương tác thay đổi trạng thái hoặc vị trí trực tiếp trên từng bản sao.

### 3.9. Quay Lại / Thoát Màn Hình (`TableAction::Back`)
1. Kiểm tra chế độ hiện tại:
   * Nếu đang ở chế độ lọc/tìm kiếm (`che_do != 0`): Đặt lại `che_do = 0` để quay về bảng danh sách đầy đủ.
   * Nếu đang ở màn hình mặc định (`che_do == 0`): Đặt `dang_chay = false` để thoát khỏi vòng lặp chính.

---

## 4. Luồng Lưu Dữ Liệu (`file_Dau_Sach_save`)

1. Được gọi sau khi thoát khỏi vòng lặp chính (và khuyến nghị gọi bổ sung ngay sau các thao tác `Add_DS`, `Save`, `Delete_DS` để chống mất dữ liệu khi tắt ngang cửa sổ).
2. Mở đồng thời `Dau_Sach.bin` và `Danh_Muc_Sach.bin` ở chế độ `ios::binary | ios::trunc` (ghi đè mới hoàn toàn).
3. Duyệt từng đầu sách hợp lệ trong `Dau_Sach_Thu_Vien`:
   * Sao chép các chuỗi và thông số sang struct mảng tĩnh `Dau_Sach_Bin` (kèm `so_ban_sao = ds->dms.get_soluong_detienkhiluu()`).
   * Ghi nguyên khối `Dau_Sach_Bin` xuống `Dau_Sach.bin`.
   * Đưa toàn bộ node của `ds->dms` ra mảng tạm rồi **duyệt ngược từ cuối về đầu** (để danh sách lưu xuôi theo thứ tự `00, 01, 02...`, giúp lần đọc sau gọi `dms.push()` không bị đảo ngược).
   * Sao chép từng bản sao sang `NodeDMS_Bin` và ghi nối tiếp xuống `Danh_Muc_Sach.bin`.
4. Kiểm tra trạng thái luồng ghi (`good()`), đóng cả 2 file và kết thúc.