# Báo cáo integration — Issue #12

## Mục tiêu

Kiểm tra việc đưa Ghost Piece và Sound Toggle vào `develop` mà không sửa trực tiếp nhánh tích hợp.

## Nguồn và kết quả

- Base: `origin/develop` tại `161058468d6ffd12ac53bde710ea56daf00ae957`.
- Nhánh chức năng: `feature/ghost-sound-toggle` tại `c4dc5f922df33a7f19bc1c7c1af67c90eb088ee2`.
- Worktree cô lập: `issue12-integration-trial`.
- Nhánh trial: `integration/issue12-validation`.
- Merge commit local: `b82ee6f` (`merge: validate Issue 12 integration`).

Lệnh merge:

```powershell
git switch -c integration/issue12-validation origin/develop
git merge --no-ff feature/ghost-sound-toggle -m "merge: validate Issue 12 integration"
```

Kết quả: Git dùng chiến lược `ort`, merge thành công và không phát sinh conflict. Vì không có file unmerged hay conflict marker, không có conflict resolution để báo cáo và kết quả này không được tính là minh chứng xử lý conflict.

## Xác minh sau merge

Build game và bảy test executable đều dùng `g++ -std=c++17 -Wall -Wextra -pedantic`:

1. `test_game_logic`
2. `test_game_state`
3. `test_rotation`
4. `test_lock_clear_score`
5. `test_ghost_piece`
6. `test_sound_settings`
7. `test_issue12_integration`

Tất cả exit code `0`. Test integration kiểm tra landing Ghost → lock → clear bốn hàng → score → spawn Tetromino mới.

## PR #22

PR #22 tại SHA `416b9ea9a6f1f32b73ff6c80845bedee138bf520` vẫn thay phép gán `value` trong `lockPiece` thành giá trị từ `shape`. Điều này làm fail assertion `lockBoard[4][3] == 5`; không đưa PR này vào trial vì regression chưa được tác giả sửa.
