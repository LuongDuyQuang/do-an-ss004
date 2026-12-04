# Đóng góp cá nhân — Issue #12

Trạng thái: triển khai trên nhánh `feature/ghost-sound-toggle`; chỉ trở thành chức năng của `develop` sau khi pull request được merge. Hồ sơ đầy đủ nằm ở [viet_handover.md](viet_handover.md).

## Thiết kế kỹ thuật

`GhostPiece` nhận board, shape và tọa độ khối đang rơi. Hàm `getLandingRow()` lặp xuống dưới bằng `isCollision()` cho đến vị trí hợp lệ thấp nhất. Hàm chỉ trả về một hàng, nên không sửa board hoặc `Tetromino`.

`SoundSettings` đóng gói một cờ ON/OFF. Toàn bộ `playSound()` kiểm tra cờ này trước khi gọi `Beep()`. Trạng thái thuộc `GameSession`, vì vậy vẫn giữ nguyên khi bắt đầu ván mới trong cùng lần chạy.

```text
Tetromino + Board
       |
       v
 GhostPiece::getLandingRow
       |                 \
       v                  v
 render ghost          hard drop
                            |
                            v
                  lock -> clear -> score -> spawn
```

Renderer ưu tiên khối đang rơi và block đã khóa hơn ghost. Ghost chỉ được in xám bằng `..`, nên không thay đổi dữ liệu board hay che khối thật.

## Điều khiển và kiểm thử

- `M`: bật/tắt âm thanh ở menu, khi chơi, pause và game over.
- HUD hiển thị `SOUND: ON/OFF`.
- Các tiếng bíp MOVE, ROTATE và DROP vẫn bị bỏ như phiên bản trước.
- Test gồm bảy loại khối, bốn góc xoay, biên, vật cản, 4-line clear, điểm và spawn khối tiếp theo.

## Kỹ năng áp dụng

Công việc áp dụng C++17 cơ bản, đóng gói trách nhiệm bằng class nhỏ, kiểm thử `assert`, Git branch/PR và kiểm tra regression bằng compiler warnings. Việc tách `GhostPiece` giúp hard drop và phần hiển thị dùng chung một cách tính vị trí, tránh hai logic rơi khác nhau.
