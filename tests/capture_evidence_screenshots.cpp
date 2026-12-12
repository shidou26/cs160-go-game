// Captures real Before & After Raylib GUI screenshots for all 24 representative
// Core Game Logic test cases (3 per feature x 8 Core features).
// Build (MSYS2 UCRT64 g++):
//   g++ tests/capture_evidence_screenshots.cpp src/board.cpp src/rule.cpp src/score.cpp src/zobrist_hash.cpp src/cpu.cpp src/ui.cpp src/audio.cpp -Iinclude -std=c++17 -O2 -Llib -lraylib -lopengl32 -lgdi32 -lwinmm -o tests/capture_evidence_screenshots.exe

#include <raylib.h>
#include <filesystem>
#include <iostream>
#include <string>

#include "../include/board.h"
#include "../include/helper.h"
#include "../include/rule.h"
#include "../include/score.h"
#include "../include/ui.h"

namespace fs = std::filesystem;

static const StoneType X = StoneType::BLACKSTONE;
static const StoneType O = StoneType::WHITESTONE;

static const std::string RAW_DIR =
    "C:/Users/ROG Strix/.gemini/antigravity/brain/aa42ebba-63c9-4e74-914f-fa7e9b36be06/scratch/evidence_raw";

static bool put(Board &b, int r, int c, StoneType s) {
    return add_move(b, Move(r, c, s)) == 0;
}

static void ui_pass(Board &b) {
    b.toggle_turn();
    b.pass_turn();
}

static void make_ko(Board &b) {
    b.reset(9);
    put(b, 3, 1, X); put(b, 4, 0, X); put(b, 5, 1, X);
    put(b, 3, 2, O); put(b, 4, 1, O); put(b, 4, 3, O); put(b, 5, 2, O);
    b.set_turn(1);
}

static void capture_frame(UI &ui, Board &b, const std::string &path, bool gameover = false) {
    // Draw two frames so the framebuffer reflects the exact updated board state cleanly
    for (int f = 0; f < 2; f++) {
        BeginDrawing();
        ClearBackground(ui.get_background_color());
        if (gameover) {
            ui.draw_ending(b);
        } else {
            ui.draw(b, false);
        }
        EndDrawing();
    }
    Image img = LoadImageFromScreen();
    ExportImage(img, path.c_str());
    UnloadImage(img);
}

template <typename Fn>
static void run_case(const std::string &id, Board &b, Fn &&action, bool use_toast = false, bool after_gameover = false) {
    UI ui;
    capture_frame(ui, b, RAW_DIR + "/" + id + "_before.png", false);

    int cap_before = b.get_captured(0) + b.get_captured(1);
    action(b);
    int cap_after = b.get_captured(0) + b.get_captured(1);

    if (use_toast && cap_after > cap_before) {
        ui.notify_stone_captured();
    }
    capture_frame(ui, b, RAW_DIR + "/" + id + "_after.png", after_gameover);
    ui.unload();
    std::cout << "Captured " << id << "\n";
}

int main() {
    fs::create_directories(RAW_DIR);
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIDDEN);
    InitWindow(1280, 960, TITLE);
    SetTargetFPS(60);

    // 1. Stone Placement: C1-01 (Normal), C1-02 (Invalid), C1-05 (Boundary)
    {
        Board b(9);
        run_case("C1-01", b, [](Board &bd) { bd.place_stone(4, 4); });
    }
    {
        Board b(9); b.place_stone(4, 4);
        run_case("C1-02", b, [](Board &bd) { bd.place_stone(4, 4); });
    }
    {
        Board b(9);
        run_case("C1-05", b, [](Board &bd) { bd.place_stone(0, 0); });
    }

    // 2. Move Validation: C2-01 (Normal), C2-03 (Invalid), C2-07 (Special)
    {
        Board b(9);
        run_case("C2-01", b, [](Board &bd) { add_move(bd, Move(4, 4, X)); bd.toggle_turn(); });
    }
    {
        Board b(19);
        run_case("C2-03", b, [](Board &bd) { add_move(bd, Move(20, 20, X)); });
    }
    {
        Board b(9); make_ko(b);
        run_case("C2-07", b, [](Board &bd) { bd.place_stone(4, 2); }, true);
    }

    // 3. Connected Stone Detection: C3-01 (Normal), C3-02 (Boundary/Non-Connected), C3-06 (Special)
    {
        Board b(9); put(b, 4, 4, X); put(b, 4, 5, X);
        int s[5][2] = {{3,4},{3,5},{5,4},{5,5},{4,3}};
        for (auto &p : s) put(b, p[0], p[1], O);
        b.set_turn(2);
        run_case("C3-01", b, [](Board &bd) { bd.place_stone(4, 6); }, true);
    }
    {
        Board b(9); put(b, 4, 4, X); put(b, 5, 5, X);
        put(b, 3, 4, O); put(b, 4, 3, O); put(b, 4, 5, O);
        b.set_turn(2);
        run_case("C3-02", b, [](Board &bd) { bd.place_stone(5, 4); }, true);
    }
    {
        Board b(9); put(b, 0, 0, O); put(b, 0, 2, O);
        put(b, 1, 0, X); put(b, 1, 2, X); put(b, 0, 3, X);
        b.set_turn(1);
        run_case("C3-06", b, [](Board &bd) { bd.place_stone(0, 1); }, true);
    }

    // 4. Liberty Detection and Counting: C4-01 (Normal), C4-04 (Boundary), C4-06 (Special)
    {
        Board b(9); put(b, 4, 4, X); put(b, 3, 4, O); put(b, 5, 4, O);
        b.set_turn(2);
        run_case("C4-01", b, [](Board &bd) { bd.place_stone(4, 3); });
    }
    {
        Board b(9); put(b, 0, 0, X); put(b, 0, 1, O);
        b.set_turn(2);
        run_case("C4-04", b, [](Board &bd) { bd.place_stone(1, 0); }, true);
    }
    {
        Board b(9); put(b, 0, 1, X); put(b, 1, 0, X); put(b, 1, 1, X);
        put(b, 0, 2, O); put(b, 1, 2, O); put(b, 2, 0, O);
        b.set_turn(2);
        run_case("C4-06", b, [](Board &bd) { bd.place_stone(2, 1); });
    }

    // 5. Stone Capturing: C5-02 (Normal), C5-05 (Boundary), C5-06 (Special)
    {
        Board b(9); put(b, 4, 4, O); put(b, 3, 4, X); put(b, 5, 4, X); put(b, 4, 3, X);
        b.set_turn(1);
        run_case("C5-02", b, [](Board &bd) { bd.place_stone(4, 5); }, true);
    }
    {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X);
        b.set_turn(1);
        run_case("C5-05", b, [](Board &bd) { bd.place_stone(1, 0); }, true);
    }
    {
        Board b(9); put(b, 0, 1, X); put(b, 1, 0, X); put(b, 1, 1, X);
        put(b, 0, 2, O); put(b, 1, 2, O); put(b, 2, 0, O); put(b, 2, 1, O);
        b.set_turn(2);
        run_case("C5-06", b, [](Board &bd) { bd.place_stone(0, 0); }, true);
    }

    // 6. Suicide Rule: C6-01 (Invalid), C6-02 (Boundary), C6-06 (Special)
    {
        Board b(9); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O); put(b, 4, 5, O);
        b.set_turn(1);
        run_case("C6-01", b, [](Board &bd) { bd.place_stone(4, 4); });
    }
    {
        Board b(9); put(b, 0, 1, O); put(b, 1, 0, O);
        b.set_turn(1);
        run_case("C6-02", b, [](Board &bd) { bd.place_stone(0, 0); });
    }
    {
        Board b(9); make_ko(b);
        run_case("C6-06", b, [](Board &bd) { bd.place_stone(4, 2); }, true);
    }

    // 7. Ko Rule: C7-02 (Invalid), C7-04 (Normal/Detection), C7-03 (Special)
    {
        Board b(9); make_ko(b); b.place_stone(4, 2);
        run_case("C7-02", b, [](Board &bd) { bd.place_stone(4, 1); });
    }
    {
        Board b(9); make_ko(b); b.place_stone(4, 2);
        run_case("C7-04", b, [](Board &bd) { check_ko_rule(bd); });
    }
    {
        Board b(9); make_ko(b); b.place_stone(4, 2); b.place_stone(8, 8); b.place_stone(8, 6);
        run_case("C7-03", b, [](Board &bd) { bd.place_stone(4, 1); }, true);
    }

    // 8. Passing and Game Termination: C8-01 (Normal), C8-02 (Special/GameOver), C8-03 (Boundary)
    {
        Board b(9); b.place_stone(4, 4);
        run_case("C8-01", b, [](Board &bd) { ui_pass(bd); });
    }
    {
        Board b(9); b.place_stone(4, 4); ui_pass(b);
        run_case("C8-02", b, [](Board &bd) { ui_pass(bd); }, false, true);
    }
    {
        Board b(9); ui_pass(b);
        run_case("C8-03", b, [](Board &bd) { bd.place_stone(4, 4); });
    }

    CloseWindow();
    std::cout << "Successfully captured all 48 raw screenshots!\n";
    return 0;
}
