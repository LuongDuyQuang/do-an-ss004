# Issue #24 — OOP cho module game_logic

Phạm vi: phần collision, lock, line clear, scoring và Ghost Piece. Không thay đổi module của thành viên khác. Mốc mã nguồn kiểm tra: `9078bc26d6b4da8bf41dc4d13e2a1a97604ee125`.

## Thiết kế

`GameLogic` lưu con trỏ riêng `board_` tới bàn chơi 20 × 10 do phiên game quản lý. Đối tượng không sở hữu hoặc sao chép board; board phải tồn tại lâu hơn đối tượng. Các phương thức `isCollision`, `lockPiece`, `clearFullLines` thao tác trên board được truyền vào constructor. Hai phương thức `isFullRow` và `removeRow` là `private`, tách các bước xử lý nội bộ. `calculatePoints` là `static` vì chỉ phụ thuộc số hàng và cấp độ.

`GhostPiece` dùng phiên bản chỉ đọc `GameLogic::isCollision(board, shape, row, col)`, không cần sửa board. Thêm kiểm tra shape rỗng để tránh vòng lặp vô hạn. `SoundSettings` giữ nguyên class hiện có.

Bốn hàm cũ được giữ làm adapter chuyển tiếp, không nhân đôi thuật toán. Nhờ đó các nhánh của nhóm có thể chuyển dần sang API mới mà không buộc sửa main.cpp cùng lúc.

Ví dụ tích hợp trong GameEngine (cần đồng bộ với trưởng nhóm):

```cpp
GameLogic logic(board);
if (!logic.isCollision(shape, row, col)) {
    logic.lockPiece(shape, row, col, type);
    int cleared = logic.clearFullLines();
    score += GameLogic::calculatePoints(cleared, level);
}
```

`GameLogic`, `GhostPiece`, `SoundSettings` sử dụng đóng gói và trừu tượng hóa; không tuyên bố đã có kế thừa/đa hình trong ba class này. Các module khác vẫn thuộc phạm vi thành viên tương ứng. Sau khi nhóm thống nhất API cuối, có thể loại adapter cũ khi không còn nơi gọi.

## Regression

PR #22 đã ghi giá trị shape thay cho tham số value. Trên snapshot gốc, test_game_logic thất bại tại `lockBoard[4][3] == 5`. Bản vá khôi phục hợp đồng ghi value; không thay đổi assertion cũ. Màu khối đang chơi vẫn dùng mã loại khối được truyền từ main.cpp.

## Kiểm thử

Bản vá thêm test_game_logic_oop.cpp vào workflow Windows hiện có. Bộ kiểm thử mới kiểm tra hai GameLogic gắn với hai board riêng, va chạm, khóa không ghi đè, giữ value, điểm, ghost rỗng và 500 board sinh với seed cố định, đối chiếu kết quả xóa hàng với thuật toán nén hàng độc lập.

Kiểm tra trong môi trường ChatGPT Linux: 8/8 chương trình test C++17 với `-Wall -Wextra -Werror -pedantic`, 8/8 với ASan/UBSan. Test âm thanh link mã game_input.cpp với stub _getch/_kbhit/Beep; không xác minh âm thanh thật hoặc Windows tương tác. Chưa push; CI Windows của bản vá chưa chạy. Không có conflict nhóm mới được xác nhận.
