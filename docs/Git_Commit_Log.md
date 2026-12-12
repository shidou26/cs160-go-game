# Git Commit Log

Repository: https://github.com/shidou26/cs160-go-game (branch `main`, 87 commits)

## Member Summaries

### 26125003_LeHongAnh_shidou26_62

- **Student ID:** 26125003
- **Full name:** Lê Hồng Anh
- **Git username:** shidou26 (commits also appear under the author names `Shidou Le` and `Hong Anh Le`)
- **Number of commits:** 62
- **Estimated contribution:** 55%
- **Demo videos:**
  - Video 3: Go rules (capture, suicide, ko): https://youtu.be/wUi7qONPO6c
  - Video 4: Passing, end of game and scoring: https://youtu.be/0UdfgubRbWo
  - Video 5: Undo, redo and reset: https://youtu.be/vfJntbDWDBk
  - Video 7: Saving and loading: https://youtu.be/IanerJREbpo
- **Work description:** Built most of the core game logic and connected it to the user interface: game rules and scoring (`rule.cpp`, `score.cpp`, `zobrist_hash.cpp`), board and game state management (`board.cpp`), the start menu, undo/redo, game-over phase, save/load with multiple slots, the CPU prototype and its move delay, music and sound effects, autosaved settings, the pass feature, per-player timers, and the playing-screen layout and fonts. Also set up the project and the Makefile for Windows, Linux and macOS, wrote the README, and wrote most of the report (requirements, design document, bug analysis, the C++ game development tutorial, and parts of the testing document).

### 26125002_DoanNhatAnh_MarioNathanPro_25

- **Student ID:** 26125002
- **Full name:** Đoàn Nhật Anh
- **Git username:** MarioNathanPro
- **Number of commits:** 25
- **Estimated contribution:** 45%
- **Demo videos:**
  - Video 1: Starting a game and navigating: https://youtu.be/rN1XzPQBFEQ
  - Video 2: Basic play in two-player mode: https://youtu.be/vF-NDrx3iuA
  - Video 6: Playing against the AI (Easy, Medium, Hard): https://youtu.be/jzMK9ET58kw
  - Video 8: Settings: https://youtu.be/S8yy04aG-No
- **Work description:** Built most of the user interface and the computer opponent: the board UI, board resizing (9x9, 13x13, 19x19), game modes and difficulty levels, the CPU rework (Minimax with alpha-beta pruning), the game's visual redesign with theme, board and stone selection, button sizes and hover effects, the captured-stone notification, new music, and sound-effect selection. Also kept the AI usage declaration and the commit log, and wrote the testing document and code modification sections of the report.

## Full Commit Logs

### Lê Hồng Anh (shidou26), 62 commits

- `8877cce` 2026-12-06 (Shidou Le): chore: clean up
- `70384a0` 2026-12-02 (Shidou Le): chore: update the template
- `208699d` 2026-12-02 (Shidou Le): Merge branch 'main' of https://github.com/shidou26/cs160-go-game
- `196fd62` 2026-12-02 (Shidou Le): chore: update bug analysis 2
- `7377acf` 2026-11-30 (Shidou Le): chore: update design document
- `7ce612f` 2026-11-30 (Shidou Le): chore: init design document
- `31a9b64` 2026-11-27 (Shidou Le): chore: update report week 8
- `c7b0808` 2026-11-27 (Shidou Le): chore: update testing document
- `24c6856` 2026-11-26 (Shidou Le): chore: update requirements
- `b509c4a` 2026-11-26 (Shidou Le): chore: add bug analysis 1
- `ec24217` 2026-11-26 (Shidou Le): chore: init bug anaylysis
- `842caa5` 2026-11-24 (Shidou Le): chore: apply .gitignore rules to untracked files
- `504e356` 2026-11-24 (Shidou Le): chore: update gitignore
- `de09af2` 2026-11-24 (Shidou Le): chore: add tutorial
- `7a9278e` 2026-11-24 (Shidou Le): minor fixes in ui
- `9dad6df` 2026-11-24 (Shidou Le): Merge branch 'main' of https://github.com/shidou26/cs160-go-game
- `7dc4bfe` 2026-11-24 (Shidou Le): chore: init tutorial
- `73dc2e3` 2026-11-23 (shidou26): chore: update requirements
- `26c77fd` 2026-11-22 (Shidou Le): Merge branch 'main' of https://github.com/shidou26/cs160-go-game
- `3247da8` 2026-11-22 (Shidou Le): chore: add report documents
- `f5ae6d8` 2026-11-21 (Shidou Le): chore: update readme.md
- `0ededf0` 2026-11-21 (Shidou Le): chore: update ai usage
- `6b95fe7` 2026-11-21 (Shidou Le): chore: remove redudant line
- `747820e` 2026-11-21 (Shidou Le): refactor: update ui for the game
- `8dbf7cd` 2026-11-21 (shidou26): chore: update position of buttons in playing phase
- `93298c6` 2026-11-20 (Shidou Le): Merge branch 'main' of https://github.com/shidou26/cs160-go-game
- `7510f29` 2026-11-20 (Shidou Le): refactor: update font
- `4fb33b7` 2026-11-20 (Shidou Le): Merge branch 'main' of https://github.com/shidou26/cs160-go-game
- `1e593a5` 2026-11-20 (Shidou Le): chore: remove score logging
- `cad7c42` 2026-11-20 (Shidou Le): chore: update end sound effect
- `353c05f` 2026-11-20 (Hong Anh Le): chore: fix a bug in README.md
- `d280e94` 2026-11-20 (Hong Anh Le): chore: update README.md with overview
- `7780f5a` 2026-11-20 (Shidou Le): chore: update README.md
- `243d32a` 2026-11-20 (Shidou Le): feat: autosave feature for configuration
- `e83b618` 2026-11-20 (Shidou Le): refactor: update the pass feature
- `c766fa0` 2026-11-18 (Shidou Le): refactor: add waittime for cpu and and fix
- `41eac14` 2026-11-18 (shidou26): feat: add sound effect for buttons
- `6639d38` 2026-11-17 (shidou26): chore: add ai usage
- `d1d3fb2` 2026-11-17 (shidou26): chore: fix bugs in rule and board and collect sfx
- `2ac756e` 2026-11-17 (shidou26): feat: add music and sound
- `6506d05` 2026-11-17 (Shidou Le): chore: fix README.md
- `caa4f46` 2026-11-14 (Shidou Le): refactor: update start menu and fix minor bugs
- `498829c` 2026-11-14 (shidou26): chore: center buttons in start menu
- `213e4fc` 2026-11-13 (shidou26): feat: cpu prototype
- `d1c63a3` 2026-11-13 (shidou26): feat: add save and load slots
- `44387b6` 2026-11-13 (shidou26): feat: save and load
- `0783490` 2026-11-10 (Shidou Le): chore: fix board size
- `b4776fd` 2026-11-06 (shidou26): feat: start menu and redo
- `46069b0` 2026-10-30 (shidou26): feat: add gameover phase
- `0e2e8e1` 2026-10-28 (shidou26): refactor: integrate ui with rule
- `ea32321` 2026-10-28 (shidou26): refactor: update to snake_case (finished)
- `c9820bf` 2026-10-28 (Shidou Le): refactor: update to snake_case
- `a2b6e91` 2026-10-24 (shidou26): feat: update board.cpp
- `74032dd` 2026-10-22 (shidou26): chore: minor fix makefile
- `6df10a1` 2026-10-21 (Shidou Le): refactor: update Makefile
- `af720f9` 2026-10-21 (Hong Anh Le): Delete Makefile
- `616ff89` 2026-10-21 (Hong Anh Le): Delete lib/libraylib.a
- `6da9e30` 2026-10-21 (shidou26): chore: build on linux
- `5f59bf5` 2026-10-21 (Shidou Le): feat: add rule.cpp
- `ded673b` 2026-10-19 (Shidou Le): chore: init project
- `def46ee` 2026-10-12 (shidou26): update README.md with authors
- `ad7e5f3` 2026-10-12 (shidou26): first time

### Đoàn Nhật Anh (MarioNathanPro), 25 commits

- `8d66ea0` 2026-12-04 (MarioNathanPro): add git commit log
- `1111732` 2026-12-02 (MarioNathanPro): added testing document and code modifications
- `39e23b4` 2026-11-30 (MarioNathanPro): testing adding
- `bc1b90e` 2026-11-24 (MarioNathanPro): feat: added sfx selection and sfx when capturing stones
- `29d64f9` 2026-11-23 (MarioNathanPro): AI rework
- `fd7ccde` 2026-11-23 (MarioNathanPro): stone captured notification
- `7659a4e` 2026-11-23 (MarioNathanPro): Merge branch 'main' of https://github.com/shidou26/cs160-go-game
- `ebd4c9d` 2026-11-23 (MarioNathanPro): stone captured notification
- `78e58bd` 2026-11-22 (MarioNathanPro): adding AI declaration
- `e5a5691` 2026-11-22 (MarioNathanPro): theme name change
- `f467181` 2026-11-22 (MarioNathanPro): adding theme/board/stone selection option, adding new music
- `dac0fe6` 2026-11-20 (MarioNathanPro): adding AI usage and git commit log
- `509e2c5` 2026-11-20 (MarioNathanPro): changing button size, adding hovering effect
- `b885b87` 2026-11-20 (MarioNathanPro): remove fullscreen
- `c5bb41a` 2026-11-13 (MarioNathanPro): adding commit log
- `7c5fc8c` 2026-11-13 (MarioNathanPro): feat: added game modes, redesign the game, changing how stones and board look, adding fullscreen mode (in setting)
- `a88473e` 2026-11-06 (MarioNathanPro): reposition files
- `7384760` 2026-11-06 (MarioNathanPro): adding commit log
- `4cc161b` 2026-11-06 (MarioNathanPro): board resize
- `69576f9` 2026-10-30 (MarioNathanPro): adding commit log
- `5230dc3` 2026-10-30 (MarioNathanPro): adding AI usage
- `a41bf89` 2026-10-27 (MarioNathanPro): reposition libraries (logic changes)
- `3e321c7` 2026-10-22 (MarioNathanPro): feat: add UI (board)
- `60cff23` 2026-10-13 (MarioNathanPro): test01
- `ef308ac` 2026-10-12 (MarioNathanPro): README.md funny
