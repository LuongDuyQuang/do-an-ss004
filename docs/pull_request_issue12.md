# Nội dung PR đề xuất — Issue #12

Compare URL: https://github.com/LuongDuyQuang/do-an-ss004/compare/develop...feature/ghost-sound-toggle

## Tiêu đề

`feat: add ghost piece and sound toggle`

## Nội dung

Liên quan Issue #12.

- Thêm `GhostPiece` dự đoán vị trí tiếp đất bằng `isCollision()` mà không sửa board hoặc khối đang rơi.
- Hard Drop và Ghost dùng chung thuật toán tiếp đất.
- Renderer vẽ ghost xám, ưu tiên khối thật và block cố định.
- Thêm `SoundSettings`, phím `M`, HUD/menu/pause/game-over hiển thị ON/OFF.
- Âm thanh OFF chặn toàn bộ `playSound()`; trạng thái còn nguyên khi chơi lại trong cùng phiên.
- Bổ sung test Ghost, Sound, integration và CI Windows C++17.
- Thêm hồ sơ integration/bàn giao cá nhân.

Kiểm thử local: build game và 7 test đều pass với `g++ -std=c++17 -Wall -Wextra -pedantic`.

CI: [run 46573941260](https://github.com/LuongDuyQuang/do-an-ss004/actions/runs/46573941260) thành công.

Hạn chế: ASan/UBSan chưa chạy do MinGW local thiếu runtime. Không dùng closing keyword vì PR nhắm `develop`, trong khi nhánh mặc định repository là `main`.
