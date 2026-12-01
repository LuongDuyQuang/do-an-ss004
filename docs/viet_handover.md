# Hồ sơ bàn giao cá nhân — Đoàn Hoàng Việt (25522061)

Trạng thái tài liệu: các thay đổi Ghost/Sound nằm trên `feature/ghost-sound-toggle`, chưa merge vào `develop` tại thời điểm viết.

## Phạm vi và kiến trúc

Các module hiện có chia trách nhiệm như sau:

- `game_logic`: collision, lock, xóa hàng và tính điểm trên board `20 x 10`.
- `tetromino`: dữ liệu `Tetromino`, xoay, wall kick và 7-bag.
- `game_state`: trạng thái màn hình, điểm, level và gravity timer.
- `game_input`: bàn phím, high score và âm thanh Windows.
- `game_board`: renderer console và HUD.
- `GhostPiece`: chỉ tính hàng tiếp đất, không thay đổi board.
- `SoundSettings`: đóng gói trạng thái âm thanh ON/OFF trong một phiên game.

```text
Input M ──> SoundSettings ──> playSound

Board + Tetromino ──> GhostPiece::getLandingRow
          |                         |
          |                         +--> hard drop
          +--> renderer ghost xám --> lock -> clear -> score -> spawn
```

`GameSession` sở hữu `GhostPiece` và `SoundSettings`. Khi chơi lại, `startNewSession()` reset board/GameState nhưng không tạo lại `SoundSettings`, vì vậy lựa chọn âm thanh được giữ trong cùng lần chạy.

## Commit và branch

| Commit | Nội dung |
| --- | --- |
| `d05aa2d` | Ghost Piece, Sound Toggle, renderer và hard drop dùng chung thuật toán |
| `4430a24` | Test Ghost, Sound và integration |
| `064f91f` | GitHub Actions Windows C++17 |
| `69a5fe5` | Tài liệu đóng góp ban đầu |
| `c4dc5f9` | Test Ghost sát biên/gần đầy và phím M |

Branch bàn giao: `feature/ghost-sound-toggle`.

## Kết quả kiểm thử

Các lệnh local luôn dùng `-std=c++17 -Wall -Wextra -pedantic`. Build game và bảy test đã pass. GitHub Actions đã phát hiện một lỗi link workflow khi test SoundSettings bắt đầu gọi `keyToAction()`; commit `ec1320e` bổ sung `game_input.cpp` vào lệnh link. Run cuối [46573941260](https://github.com/LuongDuyQuang/do-an-ss004/actions/runs/46573941260) thành công.

AddressSanitizer và UndefinedBehaviorSanitizer chưa chạy được vì MinGW local thiếu runtime `-lasan` và `-lubsan`; trạng thái là **NOT RUN**, không phải PASS.

## Tích hợp và regression

Xem [integration_report.md](integration_report.md) để tái hiện merge thử nghiệm và kết quả. PR #22 đang mở, chưa được merge vì làm hỏng hợp đồng `lockPiece(..., value)`. Nhận xét kỹ thuật chưa đăng được do tài khoản CLI/connector chưa được cấp quyền ghi GitHub.

## Kỹ năng áp dụng

Công việc áp dụng chia nhỏ commit, kiểm thử assert, compiler warnings, CI Windows, review regression, worktree và merge thử nghiệm cô lập. Điểm quan trọng là dùng một hàm dự đoán tiếp đất cho cả Ghost và Hard Drop để tránh hai luồng xử lý khác nhau.

## Việc cần trưởng nhóm xác nhận

1. Tạo PR từ branch Ghost/Sound vào `develop` hoặc cấp quyền GitHub CLI cho tài khoản VietGamer-UIT. Nội dung có sẵn ở [pull_request_issue12.md](pull_request_issue12.md).
2. Review và sửa PR #22 bằng cách giữ phép gán `value`.
3. Xác nhận các conflict diễn tập có được tính vào tiêu chí môn học hay không; hồ sơ này không tự nhận merge sạch là conflict.
