// Automated logic tests for the Go game (no Raylib needed).
// Build (from project root):
//   g++ tests/logic_tests.cpp src/board.cpp src/rule.cpp src/score.cpp src/zobrist_hash.cpp src/cpu.cpp -Iinclude -std=c++17 -O2 -o tests/logic_tests.exe
// Run:
//   ./tests/logic_tests.exe        (writes tests/test_results.txt)

#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "../include/board.h"
#include "../include/cpu.h"
#include "../include/rule.h"
#include "../include/score.h"

namespace fs = std::filesystem;

static const StoneType X = StoneType::BLACKSTONE;
static const StoneType O = StoneType::WHITESTONE;
static const std::string TMP = "tests/tmp/";

struct Result {
    std::string id, desc, expected;
    bool pass;
};
static std::vector<Result> results;

static void TEST(const std::string &id, const std::string &desc, const std::string &expected, const std::function<bool()> &fn) {
    bool ok = false;
    try {
        ok = fn();
    } catch (...) {
        ok = false;
    }
    results.push_back({id, desc, expected, ok});
}

// ---------- helpers ----------
static bool put(Board &b, int r, int c, StoneType s) { return add_move(b, Move(r, c, s)) == 0; }

static std::vector<int> snap(const Board &b) {
    std::vector<int> v;
    for (int i = 0; i < b.get_size(); i++)
        for (int j = 0; j < b.get_size(); j++) v.push_back(b.get_cell(i, j));
    return v;
}

static bool all_empty(const Board &b) {
    for (int v : snap(b))
        if (v != 0) return false;
    return true;
}

static int count_stones(const Board &b) {
    int n = 0;
    for (int v : snap(b))
        if (v != 0) n++;
    return n;
}

// Same as the Pass button in ui.cpp
static void ui_pass(Board &b) {
    b.toggle_turn();
    b.pass_turn();
}

// Ko shape on 9x9 (rows 3-5, cols 0-3):
//   . X O .
//   X O . O
//   . X O .
static void make_ko(Board &b) {
    b.reset(9);
    put(b, 3, 1, X); put(b, 4, 0, X); put(b, 5, 1, X);
    put(b, 3, 2, O); put(b, 4, 1, O); put(b, 4, 3, O); put(b, 5, 2, O);
    b.set_turn(1);
}

static bool same_double(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main() {
    fs::create_directories(TMP);

    // ================= S1: Board initialization & size selection =================
    TEST("S1-01", "Create Board() with default constructor", "Size is 19", [] {
        Board b; return b.get_size() == 19;
    });
    TEST("S1-02", "reset(9)", "Size 9, all 81 cells empty", [] {
        Board b; b.reset(9); return b.get_size() == 9 && (int)snap(b).size() == 81 && all_empty(b);
    });
    TEST("S1-03", "reset(13)", "Size 13, all 169 cells empty", [] {
        Board b; b.reset(13); return b.get_size() == 13 && (int)snap(b).size() == 169 && all_empty(b);
    });
    TEST("S1-04", "reset(19)", "Size 19, all 361 cells empty", [] {
        Board b; b.reset(19); return b.get_size() == 19 && (int)snap(b).size() == 361 && all_empty(b);
    });
    TEST("S1-05", "in_board on 9x9: (8,8) and (9,9)", "(8,8) inside, (9,9) outside", [] {
        Board b(9); return b.in_board(8, 8) && !b.in_board(9, 9);
    });
    TEST("S1-06", "in_board on 19x19: (-1,0) and (18,18)", "(-1,0) outside, (18,18) inside", [] {
        Board b(19); return !b.in_board(-1, 0) && b.in_board(18, 18);
    });
    TEST("S1-07", "New 13x13 board state", "Turn = Black, pass = 0, captures = 0, timers = 0", [] {
        Board b(13);
        return b.get_turn() == 1 && b.get_pass() == 0 && b.get_captured(0) == 0 && b.get_captured(1) == 0 &&
               b.get_timer(0) == 0.0 && b.get_timer(1) == 0.0;
    });
    TEST("S1-08", "Play stones on 19x19, then reset(9)", "Board is 9x9, empty, no undo history", [] {
        Board b(19); b.place_stone(3, 3); b.place_stone(15, 15);
        b.reset(9); b.undo_move(true);
        return b.get_size() == 9 && all_empty(b) && b.get_turn() == 1;
    });

    // ================= S2: Game setup (board-level part) =================
    TEST("S2-01", "set_mode(PVP), check is_human_turn on both turns", "Both Black and White are human", [] {
        Board b(9); b.set_mode(GameMode::PVP);
        bool t1 = b.is_human_turn(); b.toggle_turn(); bool t2 = b.is_human_turn();
        return b.get_mode() == GameMode::PVP && t1 && t2;
    });
    TEST("S2-02", "set_mode(PVE), check is_human_turn on both turns", "Black is human, White is AI", [] {
        Board b(9); b.set_mode(GameMode::PVE);
        bool t1 = b.is_human_turn(); b.toggle_turn(); bool t2 = b.is_human_turn();
        return b.get_mode() == GameMode::PVE && t1 && !t2;
    });
    TEST("S2-03", "set_difficulty EASY, MEDIUM, HARD", "get_difficulty returns the selected level", [] {
        Board b(9);
        b.set_difficulty(Difficulty::EASY);   bool e = b.get_difficulty() == Difficulty::EASY;
        b.set_difficulty(Difficulty::MEDIUM); bool m = b.get_difficulty() == Difficulty::MEDIUM;
        b.set_difficulty(Difficulty::HARD);   bool h = b.get_difficulty() == Difficulty::HARD;
        return e && m && h;
    });
    TEST("S2-04", "PvE + Hard, then reset the board", "Mode and difficulty are kept", [] {
        Board b(9); b.set_mode(GameMode::PVE); b.set_difficulty(Difficulty::HARD);
        b.place_stone(2, 2); b.reset(9);
        return b.get_mode() == GameMode::PVE && b.get_difficulty() == Difficulty::HARD;
    });

    // ================= S3a: Turn switching =================
    TEST("S3a-01", "Start a new game", "Black (turn 1) moves first", [] { Board b(9); return b.get_turn() == 1; });
    TEST("S3a-02", "Black plays a legal move", "Turn changes to White", [] {
        Board b(9); b.place_stone(4, 4); return b.get_turn() == 2;
    });
    TEST("S3a-03", "Black then White play legal moves", "Turn changes back to Black", [] {
        Board b(9); b.place_stone(4, 4); b.place_stone(3, 3); return b.get_turn() == 1;
    });
    TEST("S3a-04", "White tries to play on an occupied point", "Move rejected, still White's turn", [] {
        Board b(9); b.place_stone(4, 4); bool ok = b.place_stone(4, 4); return !ok && b.get_turn() == 2;
    });
    TEST("S3a-05", "Play outside the board (9,0) on 9x9", "Move rejected, turn unchanged", [] {
        Board b(9); bool ok = b.place_stone(9, 0); return !ok && b.get_turn() == 1;
    });
    TEST("S3a-06", "Black tries a suicide move", "Move rejected, still Black's turn", [] {
        Board b(9); put(b, 0, 1, O); put(b, 1, 0, O); b.set_turn(1);
        bool ok = b.place_stone(0, 0); return !ok && b.get_turn() == 1;
    });
    TEST("S3a-07", "Black presses Pass", "Turn changes to White", [] {
        Board b(9); ui_pass(b); return b.get_turn() == 2;
    });
    TEST("S3a-08", "Play 10 legal moves in a row", "Stone colors alternate Black/White", [] {
        Board b(9); int k = 0;
        for (int i = 0; i < 10; i++) { b.place_stone(i / 5 * 2, (i % 5) * 2); }
        for (int i = 0; i < 10; i++) { if (b.get_cell(i / 5 * 2, (i % 5) * 2) != (i % 2 == 0 ? 1 : 2)) return false; k++; }
        return k == 10;
    });

    // ================= S3b: Restarting the game =================
    TEST("S3b-01", "Play several moves, then Reset", "All points are empty", [] {
        Board b(9); b.place_stone(1, 1); b.place_stone(2, 2); b.place_stone(3, 3);
        b.reset(b.get_size()); return all_empty(b);
    });
    TEST("S3b-02", "Reset while it is White's turn", "Turn goes back to Black", [] {
        Board b(9); b.place_stone(1, 1); b.reset(b.get_size()); return b.get_turn() == 1;
    });
    TEST("S3b-03", "Reset after some captures", "Both capture counters are 0", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); put(b, 1, 0, X);
        bool had = b.get_captured(1) == 1; b.reset(9);
        return had && b.get_captured(0) == 0 && b.get_captured(1) == 0;
    });
    TEST("S3b-04", "Reset after timers were running", "Both timers are 0", [] {
        Board b(9); b.update_timer(12.0); b.toggle_turn(); b.update_timer(5.0); b.reset(9);
        return b.get_timer(0) == 0.0 && b.get_timer(1) == 0.0;
    });
    TEST("S3b-05", "Reset after one Pass", "Pass counter is 0", [] {
        Board b(9); ui_pass(b); b.reset(9); return b.get_pass() == 0;
    });
    TEST("S3b-06", "Reset, then press Undo and Redo", "Nothing happens, board stays empty", [] {
        Board b(9); b.place_stone(1, 1); b.place_stone(2, 2); b.reset(9);
        b.undo_move(true); b.redo_move(); return all_empty(b) && b.get_turn() == 1;
    });
    TEST("S3b-07", "Reset on a 13x13 game", "Board size stays 13x13", [] {
        Board b(13); b.place_stone(6, 6); b.reset(b.get_size()); return b.get_size() == 13 && all_empty(b);
    });

    // ================= S4a: Game info (board-level part) =================
    TEST("S4a-01", "Read get_turn after 3 moves", "Returns White (2)", [] {
        Board b(9); b.place_stone(0, 0); b.place_stone(8, 8); b.place_stone(4, 4); return b.get_turn() == 2;
    });
    TEST("S4a-02", "Black captures 1 White stone", "Black's capture count = 1", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); put(b, 1, 0, X); return b.get_captured(1) == 1 && b.get_captured(0) == 0;
    });
    TEST("S4a-03", "White captures 2 Black stones", "White's capture count = 2", [] {
        Board b(9); put(b, 0, 0, X); put(b, 0, 1, X); put(b, 1, 0, O); put(b, 1, 1, O); put(b, 0, 2, O);
        return b.get_captured(0) == 2;
    });

    // ================= S4b: Player timers =================
    TEST("S4b-01", "update_timer(1.5) on Black's turn", "Black = 1.5s, White = 0s", [] {
        Board b(9); b.update_timer(1.5); return same_double(b.get_timer(0), 1.5) && b.get_timer(1) == 0.0;
    });
    TEST("S4b-02", "Black moves, then update_timer(2.0)", "White = 2.0s, Black unchanged", [] {
        Board b(9); b.update_timer(1.0); b.place_stone(4, 4); b.update_timer(2.0);
        return same_double(b.get_timer(1), 2.0) && same_double(b.get_timer(0), 1.0);
    });
    TEST("S4b-03", "Call update_timer(0.5) ten times on Black", "Black timer = 5.0s", [] {
        Board b(9); for (int i = 0; i < 10; i++) b.update_timer(0.5); return same_double(b.get_timer(0), 5.0);
    });
    TEST("S4b-04", "Timers running, then reset", "Both timers back to 0", [] {
        Board b(9); b.update_timer(30); b.reset(9); return b.get_timer(0) == 0.0;
    });
    TEST("S4b-05", "Save game with timers 10s / 20s, then load", "Timers restored to 10s / 20s", [] {
        Board b(9); b.update_timer(10); b.toggle_turn(); b.update_timer(20);
        b.save_game(TMP + "timer.json"); Board c(19); c.load_game(TMP + "timer.json");
        return same_double(c.get_timer(0), 10) && same_double(c.get_timer(1), 20);
    });

    // ================= C1: Stone placement =================
    TEST("C1-01", "Black places a stone at center (4,4) on 9x9", "Point (4,4) becomes Black", [] {
        Board b(9); return b.place_stone(4, 4) && b.get_cell(4, 4) == 1;
    });
    TEST("C1-02", "Place on an already occupied point", "place_stone returns false", [] {
        Board b(9); b.place_stone(4, 4); return !b.place_stone(4, 4);
    });
    TEST("C1-03", "Place at (9,0) on 9x9", "Rejected (out of board)", [] { Board b(9); return !b.place_stone(9, 0); });
    TEST("C1-04", "Place at (-1,-1)", "Rejected (out of board)", [] { Board b(9); return !b.place_stone(-1, -1); });
    TEST("C1-05", "Place at corner (0,0)", "Accepted", [] { Board b(9); return b.place_stone(0, 0) && b.get_cell(0, 0) == 1; });
    TEST("C1-06", "Place on edge (0,4)", "Accepted", [] { Board b(9); return b.place_stone(0, 4) && b.get_cell(0, 4) == 1; });
    TEST("C1-07", "On 13x13 place (12,12) and (13,13)", "(12,12) accepted, (13,13) rejected", [] {
        Board b(13); return b.place_stone(12, 12) && !b.place_stone(13, 13);
    });
    TEST("C1-08", "Black plays, then White plays", "Second stone is White", [] {
        Board b(9); b.place_stone(2, 2); b.place_stone(6, 6); return b.get_cell(6, 6) == 2;
    });
    TEST("C1-09", "Undo, then place a new stone", "Redo list is cleared (redo does nothing)", [] {
        Board b(9); b.place_stone(2, 2); b.undo_move(true); b.place_stone(5, 5);
        b.redo_move(); return b.get_cell(2, 2) == 0 && b.get_cell(5, 5) == 1;
    });
    TEST("C1-10", "Pass once, then place a stone", "Pass counter reset to 0", [] {
        Board b(9); ui_pass(b); b.place_stone(4, 4); return b.get_pass() == 0;
    });

    // ================= C2: Move validation =================
    TEST("C2-01", "add_move on an empty point", "Returns 0 (legal)", [] { Board b(9); return add_move(b, Move(4, 4, X)) == 0; });
    TEST("C2-02", "add_move on an occupied point", "Returns 1 (invalid)", [] {
        Board b(9); put(b, 4, 4, X); return add_move(b, Move(4, 4, O)) == 1;
    });
    TEST("C2-03", "add_move at (20,20)", "Returns 1 (invalid)", [] { Board b(19); return add_move(b, Move(20, 20, X)) == 1; });
    TEST("C2-04", "Black plays into a point surrounded by 4 White stones", "Returns 1 (suicide)", [] {
        Board b(9); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O); put(b, 4, 5, O);
        return add_move(b, Move(4, 4, X)) == 1;
    });
    TEST("C2-05", "Black plays into corner (0,0) surrounded by White", "Returns 1 (suicide)", [] {
        Board b(9); put(b, 0, 1, O); put(b, 1, 0, O); return add_move(b, Move(0, 0, X)) == 1;
    });
    TEST("C2-06", "Black fills the last liberty of its own 2-stone group", "Returns 1 (group suicide)", [] {
        Board b(9); put(b, 0, 0, X); put(b, 1, 0, O); put(b, 1, 1, O); put(b, 0, 2, O);
        return add_move(b, Move(0, 1, X)) == 1;
    });
    TEST("C2-07", "Black plays a point with 0 liberties that captures (Ko shape)", "Returns 0 (legal, capture first)", [] {
        Board b; make_ko(b); return add_move(b, Move(4, 2, X)) == 0 && b.get_cell(4, 1) == 0;
    });
    TEST("C2-08", "White immediately recaptures the Ko", "Returns 2 (Ko violation)", [] {
        Board b; make_ko(b); b.place_stone(4, 2); return add_move(b, Move(4, 1, O)) == 2;
    });
    TEST("C2-09", "Try an illegal suicide move", "Board is exactly the same as before", [] {
        Board b(9); put(b, 0, 1, O); put(b, 1, 0, O); auto before = snap(b);
        add_move(b, Move(0, 0, X)); return snap(b) == before;
    });
    TEST("C2-10", "Recapture the Ko after one exchange elsewhere", "Returns 0 (legal)", [] {
        Board b; make_ko(b); b.place_stone(4, 2); b.place_stone(8, 8); b.place_stone(8, 6);
        return add_move(b, Move(4, 1, O)) == 0;
    });

    // ================= C3: Connected stone detection =================
    TEST("C3-01", "Surround two adjacent Black stones (4,4),(4,5)", "Both stones are captured together", [] {
        Board b(9); put(b, 4, 4, X); put(b, 4, 5, X);
        int cells[6][2] = {{3, 4}, {3, 5}, {5, 4}, {5, 5}, {4, 3}, {4, 6}};
        for (auto &c : cells) put(b, c[0], c[1], O);
        return b.get_cell(4, 4) == 0 && b.get_cell(4, 5) == 0 && b.get_captured(0) == 2;
    });
    TEST("C3-02", "Surround (4,4) when another Black stone is diagonal at (5,5)", "Only (4,4) is captured (diagonal is not connected)", [] {
        Board b(9); put(b, 4, 4, X); put(b, 5, 5, X);
        put(b, 3, 4, O); put(b, 4, 3, O); put(b, 4, 5, O); put(b, 5, 4, O);
        return b.get_cell(4, 4) == 0 && b.get_cell(5, 5) == 1 && b.get_captured(0) == 1;
    });
    TEST("C3-03", "Surround an L-shaped group of 3 Black stones", "All 3 captured together", [] {
        Board b(9); put(b, 4, 4, X); put(b, 5, 4, X); put(b, 5, 5, X);
        int cells[7][2] = {{3, 4}, {4, 3}, {4, 5}, {6, 4}, {5, 3}, {6, 5}, {5, 6}};
        for (auto &c : cells) put(b, c[0], c[1], O);
        return b.get_captured(0) == 3 && count_stones(b) == 7;
    });
    TEST("C3-04", "Surround a line of 5 Black stones on the top edge", "All 5 captured together", [] {
        Board b(9); for (int c = 2; c <= 6; c++) put(b, 0, c, X);
        put(b, 0, 1, O); put(b, 0, 7, O); for (int c = 2; c <= 6; c++) put(b, 1, c, O);
        return b.get_captured(0) == 5;
    });
    TEST("C3-05", "Surround a 3-stone corner group on 13x13", "All 3 captured together", [] {
        Board b(13); put(b, 0, 0, X); put(b, 0, 1, X); put(b, 1, 0, X);
        put(b, 0, 2, O); put(b, 1, 1, O); put(b, 2, 0, O);
        return b.get_captured(0) == 3;
    });
    TEST("C3-06", "One Black move takes the last liberty of two separate White stones", "Both White groups captured (2 stones)", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 2, O); put(b, 1, 0, X); put(b, 1, 2, X); put(b, 0, 3, X);
        put(b, 0, 1, X); return b.get_captured(1) == 2 && b.get_cell(0, 0) == 0 && b.get_cell(0, 2) == 0;
    });
    TEST("C3-07", "Black stone next to a White stone is surrounded", "Black captured, White stone is not merged and stays", [] {
        Board b(9); put(b, 4, 4, X); put(b, 4, 5, O); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O);
        return b.get_cell(4, 4) == 0 && b.get_cell(4, 5) == 2;
    });
    TEST("C3-08", "get_captured_stones on a group that has liberties", "Returns empty lists", [] {
        Board b(9); put(b, 4, 4, X); put(b, 4, 5, X); auto r = get_captured_stones(b, 4, 4);
        return r[0].empty() && r[1].empty();
    });
    TEST("C3-09", "Surround a 4-stone zigzag group (0,0),(0,1),(1,1),(1,2)", "All 4 captured together", [] {
        Board b(9); put(b, 0, 0, X); put(b, 0, 1, X); put(b, 1, 1, X); put(b, 1, 2, X);
        put(b, 1, 0, O); put(b, 0, 2, O); put(b, 2, 1, O); put(b, 2, 2, O); put(b, 1, 3, O);
        return b.get_captured(0) == 4;
    });
    TEST("C3-10", "3-stone chain where only the end stone touches an empty point", "Whole chain stays alive", [] {
        Board b(9); put(b, 0, 0, X); put(b, 0, 1, X); put(b, 0, 2, X);
        put(b, 1, 0, O); put(b, 1, 1, O); put(b, 1, 2, O);
        return b.get_cell(0, 0) == 1 && b.get_cell(0, 1) == 1 && b.get_cell(0, 2) == 1;
    });

    // ================= C4: Liberty detection / counting =================
    TEST("C4-01", "Center stone (4 liberties), White fills 3 of them", "Stone is still on the board", [] {
        Board b(9); put(b, 4, 4, X); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O); return b.get_cell(4, 4) == 1;
    });
    TEST("C4-02", "White fills the 4th liberty of the center stone", "Stone is captured", [] {
        Board b(9); put(b, 4, 4, X); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O); put(b, 4, 5, O);
        return b.get_cell(4, 4) == 0;
    });
    TEST("C4-03", "Edge stone (0,4) has 3 liberties", "Alive after 2 fills, captured after 3", [] {
        Board b(9); put(b, 0, 4, X); put(b, 0, 3, O); put(b, 0, 5, O); bool alive = b.get_cell(0, 4) == 1;
        put(b, 1, 4, O); return alive && b.get_cell(0, 4) == 0;
    });
    TEST("C4-04", "Corner stone (0,0) has 2 liberties", "Alive after 1 fill, captured after 2", [] {
        Board b(9); put(b, 0, 0, X); put(b, 0, 1, O); bool alive = b.get_cell(0, 0) == 1;
        put(b, 1, 0, O); return alive && b.get_cell(0, 0) == 0;
    });
    TEST("C4-05", "2-stone group has 6 liberties", "Alive after 5 fills, captured after 6", [] {
        Board b(9); put(b, 4, 4, X); put(b, 4, 5, X);
        int cells[6][2] = {{3, 4}, {3, 5}, {5, 4}, {5, 5}, {4, 3}, {4, 6}};
        for (int i = 0; i < 5; i++) put(b, cells[i][0], cells[i][1], O);
        bool alive = b.get_cell(4, 4) == 1; put(b, 4, 6, O);
        return alive && b.get_cell(4, 4) == 0;
    });
    TEST("C4-06", "Corner group with one inside eye at (0,0), all outside liberties filled", "Group is alive (eye is a liberty)", [] {
        Board b(9); put(b, 0, 1, X); put(b, 1, 0, X); put(b, 1, 1, X);
        put(b, 0, 2, O); put(b, 1, 2, O); put(b, 2, 0, O); put(b, 2, 1, O);
        return b.get_cell(0, 1) == 1 && b.get_cell(1, 1) == 1;
    });
    TEST("C4-07", "Stone in atari (1 liberty left)", "Not captured until the last liberty is filled", [] {
        Board b(9); put(b, 0, 4, X); put(b, 0, 3, O); put(b, 0, 5, O); return b.get_cell(0, 4) == 1;
    });
    TEST("C4-08", "Black stone with 0 liberties captures and gains a liberty (Ko shape)", "Black stone survives after capturing", [] {
        Board b; make_ko(b); b.place_stone(4, 2); return b.get_cell(4, 2) == 1;
    });
    TEST("C4-09", "Bottom edge stone (8,4) on 9x9 has 3 liberties", "Captured after (8,3),(8,5),(7,4) are filled", [] {
        Board b(9); put(b, 8, 4, X); put(b, 8, 3, O); put(b, 8, 5, O); put(b, 7, 4, O); return b.get_cell(8, 4) == 0;
    });
    TEST("C4-10", "Corner stone on 19x19 (18,18)", "Captured after (18,17),(17,18) are filled", [] {
        Board b(19); put(b, 18, 18, X); put(b, 18, 17, O); put(b, 17, 18, O); return b.get_cell(18, 18) == 0;
    });

    // ================= C5: Stone capturing =================
    TEST("C5-01", "White surrounds a Black stone at the center", "Captured point becomes empty", [] {
        Board b(9); put(b, 4, 4, X); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O); put(b, 4, 5, O);
        return b.get_cell(4, 4) == 0;
    });
    TEST("C5-02", "Black captures one White stone", "Black capture counter = 1", [] {
        Board b(9); put(b, 4, 4, O); put(b, 3, 4, X); put(b, 5, 4, X); put(b, 4, 3, X); put(b, 4, 5, X);
        return b.get_captured(1) == 1;
    });
    TEST("C5-03", "White captures one Black stone", "White capture counter = 1", [] {
        Board b(9); put(b, 4, 4, X); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O); put(b, 4, 5, O);
        return b.get_captured(0) == 1;
    });
    TEST("C5-04", "Capture a stone on the edge", "Edge stone removed", [] {
        Board b(9); put(b, 0, 4, O); put(b, 0, 3, X); put(b, 0, 5, X); put(b, 1, 4, X); return b.get_cell(0, 4) == 0;
    });
    TEST("C5-05", "Capture a stone in the corner", "Corner stone removed", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); put(b, 1, 0, X); return b.get_cell(0, 0) == 0;
    });
    TEST("C5-06", "White plays inside the only eye of a 3-stone Black group", "3 stones captured, White counter = 3", [] {
        Board b(9); put(b, 0, 1, X); put(b, 1, 0, X); put(b, 1, 1, X);
        put(b, 0, 2, O); put(b, 1, 2, O); put(b, 2, 0, O); put(b, 2, 1, O);
        put(b, 0, 0, O); return b.get_captured(0) == 3 && b.get_cell(1, 1) == 0;
    });
    TEST("C5-07", "After a capture, White plays on the captured point", "Move is legal", [] {
        Board b(9); put(b, 4, 4, X); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O); put(b, 4, 5, O);
        return add_move(b, Move(4, 4, O)) == 0;
    });
    TEST("C5-08", "Black captures in the Ko shape", "Only the White stone is removed, all Black stones stay", [] {
        Board b; make_ko(b); b.place_stone(4, 2);
        return b.get_cell(3, 1) == 1 && b.get_cell(4, 0) == 1 && b.get_cell(5, 1) == 1 && b.get_cell(4, 2) == 1 && b.get_cell(4, 1) == 0;
    });
    TEST("C5-09", "Capture in the corner of a 19x19 board (18,18)", "Stone removed, counter = 1", [] {
        Board b(19); put(b, 18, 18, O); put(b, 18, 17, X); put(b, 17, 18, X); return b.get_cell(18, 18) == 0 && b.get_captured(1) == 1;
    });
    TEST("C5-10", "Black captures two times in different places", "Black capture counter = 2", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); put(b, 1, 0, X);
        put(b, 8, 8, O); put(b, 8, 7, X); put(b, 7, 8, X);
        return b.get_captured(1) == 2;
    });

    // ================= C6: Suicide rule =================
    TEST("C6-01", "Black plays into a center point surrounded by White", "Rejected", [] {
        Board b(9); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O); put(b, 4, 5, O); return !b.place_stone(4, 4);
    });
    TEST("C6-02", "Black plays into a corner point surrounded by White", "Rejected", [] {
        Board b(9); put(b, 0, 1, O); put(b, 1, 0, O); return !b.place_stone(0, 0);
    });
    TEST("C6-03", "Black plays into an edge point surrounded by White", "Rejected", [] {
        Board b(9); put(b, 0, 3, O); put(b, 0, 5, O); put(b, 1, 4, O); return !b.place_stone(0, 4);
    });
    TEST("C6-04", "Black fills the last liberty of its own group", "Rejected", [] {
        Board b(9); put(b, 0, 0, X); put(b, 1, 0, O); put(b, 1, 1, O); put(b, 0, 2, O); return !b.place_stone(0, 1);
    });
    TEST("C6-05", "White plays into a point surrounded by Black", "Rejected", [] {
        Board b(9); put(b, 3, 4, X); put(b, 5, 4, X); put(b, 4, 3, X); put(b, 4, 5, X); b.set_turn(2);
        return !b.place_stone(4, 4);
    });
    TEST("C6-06", "Move with 0 liberties that captures opponent stones", "Allowed (not suicide)", [] {
        Board b; make_ko(b); return b.place_stone(4, 2);
    });
    TEST("C6-07", "White plays into the eye of a Black group that has no other liberty", "Allowed because it captures", [] {
        Board b(9); put(b, 0, 1, X); put(b, 1, 0, X); put(b, 1, 1, X);
        put(b, 0, 2, O); put(b, 1, 2, O); put(b, 2, 0, O); put(b, 2, 1, O); b.set_turn(2);
        return b.place_stone(0, 0);
    });
    TEST("C6-08", "After a rejected suicide", "Board and turn are unchanged", [] {
        Board b(9); put(b, 0, 1, O); put(b, 1, 0, O); auto s = snap(b);
        b.place_stone(0, 0); return snap(b) == s && b.get_turn() == 1;
    });
    TEST("C6-09", "After a rejected suicide", "Capture counters are unchanged", [] {
        Board b(9); put(b, 0, 1, O); put(b, 1, 0, O); b.place_stone(0, 0);
        return b.get_captured(0) == 0 && b.get_captured(1) == 0;
    });
    TEST("C6-10", "Self-atari move (group left with 1 liberty)", "Allowed", [] {
        Board b(9); put(b, 1, 0, O); return b.place_stone(0, 0) && b.get_cell(0, 0) == 1;
    });

    // ================= C7: Ko rule =================
    TEST("C7-01", "Black takes the Ko for the first time", "Allowed", [] { Board b; make_ko(b); return b.place_stone(4, 2); });
    TEST("C7-02", "White tries to retake the Ko immediately", "place_stone returns false", [] {
        Board b; make_ko(b); b.place_stone(4, 2); return !b.place_stone(4, 1);
    });
    TEST("C7-03", "White plays elsewhere, Black answers, White retakes", "Retake is allowed", [] {
        Board b; make_ko(b); b.place_stone(4, 2); b.place_stone(8, 8); b.place_stone(8, 6); return b.place_stone(4, 1);
    });
    TEST("C7-04", "check_ko_rule right after the Ko capture", "Returns the forbidden point (4,1)", [] {
        Board b; make_ko(b); b.place_stone(4, 2); auto p = check_ko_rule(b); return p.first == 4 && p.second == 1;
    });
    TEST("C7-05", "check_ko_rule on a normal board", "Returns (-1,-1)", [] {
        Board b(9); b.place_stone(4, 4); b.place_stone(2, 2); auto p = check_ko_rule(b); return p.first == -1 && p.second == -1;
    });
    TEST("C7-06", "Rejected Ko retake", "Board, turn and counters unchanged", [] {
        Board b; make_ko(b); b.place_stone(4, 2); auto s = snap(b); int c0 = b.get_captured(0);
        b.place_stone(4, 1); return snap(b) == s && b.get_turn() == 2 && b.get_captured(0) == c0;
    });
    TEST("C7-07", "check_ko_rule does not change the board", "Board identical before and after", [] {
        Board b; make_ko(b); b.place_stone(4, 2); auto s = snap(b); check_ko_rule(b); return snap(b) == s;
    });
    TEST("C7-08", "Ko shape on a 19x19 board (same shape, different size)", "Immediate retake rejected", [] {
        Board b(19); put(b, 3, 1, X); put(b, 4, 0, X); put(b, 5, 1, X);
        put(b, 3, 2, O); put(b, 4, 1, O); put(b, 4, 3, O); put(b, 5, 2, O); b.set_turn(1);
        b.place_stone(4, 2); return !b.place_stone(4, 1);
    });
    TEST("C7-09", "After the Ko capture, White plays elsewhere", "That move is legal (Ko only blocks one point)", [] {
        Board b; make_ko(b); b.place_stone(4, 2); return b.place_stone(7, 7);
    });
    TEST("C7-10", "Save right after the Ko capture, load it, then retake", "Retake still rejected after loading", [] {
        Board b; make_ko(b); b.place_stone(4, 2); b.save_game(TMP + "ko.json");
        Board c(19); c.load_game(TMP + "ko.json"); return !c.place_stone(4, 1);
    });

    // ================= C8: Passing & game end =================
    TEST("C8-01", "Black presses Pass once", "Pass = 1, game continues", [] { Board b(9); ui_pass(b); return b.get_pass() == 1; });
    TEST("C8-02", "Black passes, then White passes", "Pass = 2 (game over)", [] { Board b(9); ui_pass(b); ui_pass(b); return b.get_pass() == 2; });
    TEST("C8-03", "Black passes, White places a stone", "Pass counter reset to 0", [] {
        Board b(9); ui_pass(b); b.place_stone(4, 4); return b.get_pass() == 0;
    });
    TEST("C8-04", "Pass, stone, Pass", "Pass = 1 (not two in a row, game continues)", [] {
        Board b(9); ui_pass(b); b.place_stone(4, 4); ui_pass(b); return b.get_pass() == 1;
    });
    TEST("C8-05", "Black passes", "It becomes White's turn", [] { Board b(9); ui_pass(b); return b.get_turn() == 2; });
    TEST("C8-06", "Pass, then Undo", "Pass counter back to 0, Black's turn again", [] {
        Board b(9); ui_pass(b); b.undo_move(true); return b.get_pass() == 0 && b.get_turn() == 1;
    });
    TEST("C8-07", "Pass with stones on the board", "Stones and captures unchanged", [] {
        Board b(9); b.place_stone(4, 4); b.place_stone(3, 3); auto s = snap(b); ui_pass(b);
        return snap(b) == s && b.get_captured(0) == 0;
    });
    TEST("C8-08", "PvE: human passes, AI (White, Easy) is ahead by Komi", "AI also passes, pass = 2", [] {
        Board b(9); b.set_mode(GameMode::PVE); b.set_difficulty(Difficulty::EASY);
        ui_pass(b); Move m = cpu_play(b); return m.pos_x == -1 && b.get_pass() == 2;
    });
    TEST("C8-09", "Save a finished game (pass = 2), then load", "Loaded pass = 2 (game opens as finished)", [] {
        Board b(9); ui_pass(b); ui_pass(b); b.save_game(TMP + "end.json"); Board c(19); c.load_game(TMP + "end.json");
        return c.get_pass() == 2;
    });

    // ================= A1: Undo =================
    TEST("A1-01", "Black plays (4,4), then Undo", "Stone removed, Black's turn again", [] {
        Board b(9); b.place_stone(4, 4); b.undo_move(true); return b.get_cell(4, 4) == 0 && b.get_turn() == 1;
    });
    TEST("A1-02", "Undo on a new board (no moves)", "Nothing happens, no crash", [] {
        Board b(9); b.undo_move(true); return all_empty(b) && b.get_turn() == 1;
    });
    TEST("A1-03", "Undo a capturing move", "Captured stone comes back", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); b.set_turn(1); b.place_stone(1, 0); b.undo_move(true);
        return b.get_cell(0, 0) == 2 && b.get_cell(1, 0) == 0;
    });
    TEST("A1-04", "Undo a capturing move", "Capture counter goes back to 0", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); b.set_turn(1); b.place_stone(1, 0); b.undo_move(true);
        return b.get_captured(1) == 0;
    });
    TEST("A1-05", "Undo a Pass", "Pass counter and turn restored", [] {
        Board b(9); b.place_stone(4, 4); ui_pass(b); b.undo_move(true); return b.get_pass() == 0 && b.get_turn() == 2;
    });
    TEST("A1-06", "Play 5 moves, Undo 5 times", "Board empty, Black's turn", [] {
        Board b(9); for (int i = 0; i < 5; i++) b.place_stone(i, i);
        for (int i = 0; i < 5; i++) b.undo_move(true); return all_empty(b) && b.get_turn() == 1;
    });
    TEST("A1-07", "PvE: human and AI moved, press Undo (undo 2 moves)", "Both stones removed, human's turn", [] {
        Board b(9); b.set_mode(GameMode::PVE); b.place_stone(4, 4); b.place_stone(2, 2);
        b.undo_move(true); b.undo_move(true); return all_empty(b) && b.get_turn() == 1 && b.is_human_turn();
    });
    TEST("A1-08", "Undo, then play a different move", "Redo is no longer possible", [] {
        Board b(9); b.place_stone(4, 4); b.undo_move(true); b.place_stone(1, 1); b.redo_move();
        return b.get_cell(4, 4) == 0 && count_stones(b) == 1;
    });
    TEST("A1-09", "Undo the Ko capture, then take it again", "Taking the Ko again is legal", [] {
        Board b; make_ko(b); b.place_stone(4, 2); b.undo_move(true); return b.place_stone(4, 2);
    });
    TEST("A1-10", "Internal undo (by_player = false, used by AI search)", "Turn is not changed, nothing to redo", [] {
        Board b(9); b.place_stone(4, 4); b.undo_move(false); b.redo_move();
        return b.get_cell(4, 4) == 0 && b.get_turn() == 2;
    });

    // ================= A2: Redo =================
    TEST("A2-01", "Play, Undo, Redo", "Stone is back", [] {
        Board b(9); b.place_stone(4, 4); b.undo_move(true); b.redo_move(); return b.get_cell(4, 4) == 1;
    });
    TEST("A2-02", "Play, Undo, Redo", "Turn is White again", [] {
        Board b(9); b.place_stone(4, 4); b.undo_move(true); b.redo_move(); return b.get_turn() == 2;
    });
    TEST("A2-03", "Undo then Redo a capturing move", "Stone captured again, counter = 1", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); b.set_turn(1); b.place_stone(1, 0);
        b.undo_move(true); b.redo_move(); return b.get_cell(0, 0) == 0 && b.get_captured(1) == 1;
    });
    TEST("A2-04", "Redo without any Undo", "Nothing happens", [] {
        Board b(9); b.place_stone(4, 4); auto s = snap(b); b.redo_move(); return snap(b) == s && b.get_turn() == 2;
    });
    TEST("A2-05", "Play 6 moves, Undo 6, Redo 6", "Board identical to before the undos", [] {
        Board b(9); for (int i = 0; i < 6; i++) b.place_stone(i, 8 - i); auto s = snap(b);
        for (int i = 0; i < 6; i++) b.undo_move(true);
        for (int i = 0; i < 6; i++) b.redo_move();
        return snap(b) == s && b.get_turn() == 1;
    });
    TEST("A2-06", "Pass, Undo, Redo", "Pass counter = 1 again", [] {
        Board b(9); ui_pass(b); b.undo_move(true); b.redo_move(); return b.get_pass() == 1 && b.get_turn() == 2;
    });
    TEST("A2-07", "Undo, play a new move, then Redo", "Old move is not restored", [] {
        Board b(9); b.place_stone(4, 4); b.undo_move(true); b.place_stone(0, 0); b.redo_move();
        return b.get_cell(4, 4) == 0;
    });
    TEST("A2-08", "PvE: Undo (2 moves), then Redo (2 moves)", "Both stones restored, human's turn", [] {
        Board b(9); b.set_mode(GameMode::PVE); b.place_stone(4, 4); b.place_stone(2, 2);
        b.undo_move(true); b.undo_move(true); b.redo_move(); b.redo_move();
        return b.get_cell(4, 4) == 1 && b.get_cell(2, 2) == 2 && b.get_turn() == 1;
    });
    TEST("A2-09", "Pass, stone, Undo stone, Redo stone", "Pass counter is 0 after redoing the stone", [] {
        Board b(9); ui_pass(b); b.place_stone(4, 4); b.undo_move(true); b.redo_move(); return b.get_pass() == 0;
    });
    TEST("A2-10", "Undo, Reset, then Redo", "Nothing happens (history cleared)", [] {
        Board b(9); b.place_stone(4, 4); b.undo_move(true); b.reset(9); b.redo_move(); return all_empty(b);
    });

    // ================= A3: AI opponent =================
    TEST("A3-01", "Easy AI (White) on a 9x9 board after Black's first move", "Returns a legal point inside the board", [] {
        Board b(9); b.set_difficulty(Difficulty::EASY); b.place_stone(4, 4);
        Move m = easy_play(b); return b.in_board(m.pos_x, m.pos_y) && add_move(b, Move(m.pos_x, m.pos_y, O)) == 0;
    });
    TEST("A3-02", "Medium AI (White) on 9x9 after Black's first move", "Returns a legal point", [] {
        Board b(9); b.place_stone(4, 4); Move m = medium_play(b);
        return b.in_board(m.pos_x, m.pos_y) && add_move(b, Move(m.pos_x, m.pos_y, O)) == 0;
    });
    TEST("A3-03", "Hard AI (White) on 9x9 after Black's first move", "Returns a legal point", [] {
        Board b(9); b.place_stone(4, 4); Move m = hard_play(b);
        return b.in_board(m.pos_x, m.pos_y) && add_move(b, Move(m.pos_x, m.pos_y, O)) == 0;
    });
    TEST("A3-04", "Hard AI on a 19x19 board with 6 stones", "Answers in under 1.5 seconds", [] {
        Board b(19); int pts[6][2] = {{3, 3}, {15, 15}, {3, 15}, {15, 3}, {9, 9}, {10, 10}};
        for (auto &p : pts) b.place_stone(p[0], p[1]);
        auto t0 = std::chrono::steady_clock::now(); hard_play(b);
        double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        return ms < 1500.0;
    });
    TEST("A3-05", "Easy AI (White) has a real eye at (0,0); run it 30 times", "Never fills its own eye", [] {
        for (int k = 0; k < 30; k++) {
            Board b(9); put(b, 0, 1, O); put(b, 1, 0, O); put(b, 1, 1, O); put(b, 4, 4, X); b.set_turn(2);
            Move m = easy_play(b); if (m.pos_x == 0 && m.pos_y == 0) return false;
        }
        return true;
    });
    TEST("A3-06", "Black stone in atari, Medium AI (White) to move; run 10 times", "Medium captures it every time", [] {
        for (int k = 0; k < 10; k++) {
            Board b(9); put(b, 4, 4, X); put(b, 3, 4, O); put(b, 4, 3, O); put(b, 5, 4, O); b.set_turn(2);
            Move m = medium_play(b); if (!(m.pos_x == 4 && m.pos_y == 5)) return false;
        }
        return true;
    });
    TEST("A3-07", "Black stone in atari, Hard AI (White) to move", "Hard captures it at (4,5)", [] {
        Board b(9); put(b, 4, 4, X); put(b, 3, 4, O); put(b, 4, 3, O); put(b, 5, 4, O); b.set_turn(2);
        Move m = hard_play(b); return m.pos_x == 4 && m.pos_y == 5;
    });
    TEST("A3-08", "Early game, human has not passed (Hard AI)", "AI plays a stone, does not pass", [] {
        Board b(9); b.place_stone(4, 4); Move m = hard_play(b); return m.pos_x != -1;
    });
    TEST("A3-09", "Human passes while AI is ahead (Easy, Medium, Hard)", "All three levels pass to end the game", [] {
        for (int d = 0; d < 3; d++) {
            Board b(9); ui_pass(b);
            Move m = d == 0 ? easy_play(b) : (d == 1 ? medium_play(b) : hard_play(b));
            if (m.pos_x != -1) return false;
        }
        return true;
    });
    TEST("A3-10", "cpu_play returns a normal move", "Board, turn and pass are not changed by the AI search", [] {
        Board b(9); b.set_difficulty(Difficulty::HARD); b.place_stone(4, 4); b.place_stone(2, 6); b.place_stone(6, 2);
        auto s = snap(b); int t = b.get_turn(); Move m = cpu_play(b);
        return m.pos_x != -1 && snap(b) == s && b.get_turn() == t && b.get_pass() == 0;
    });

    // ================= A4: Scoring =================
    TEST("A4-01", "Score an empty 9x9 board", "Black 0, White 6.5 (Komi) -> White wins", [] {
        Board b(9); auto s = scoring(b); return s.first == 0.0 && s.second == 6.5;
    });
    TEST("A4-02", "Black wall on column 3, White wall on column 5", "Black 27, White 27 + 6.5 = 33.5", [] {
        Board b(9); for (int r = 0; r < 9; r++) { put(b, r, 3, X); put(b, r, 5, O); }
        auto s = scoring(b); return s.first == 27.0 && s.second == 33.5;
    });
    TEST("A4-03", "Black captures 1 stone in the corner, rest of board empty", "Black = 79 territory + 1 capture = 80", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); put(b, 1, 0, X);
        auto s = scoring(b); return s.first == 80.0 && s.second == 6.5;
    });
    TEST("A4-04", "Komi check on an empty 13x13 board", "Komi 6.5 is given only to White", [] {
        Board b(13); auto s = scoring(b); return s.first == 0.0 && s.second == 6.5;
    });
    TEST("A4-05", "Empty column 4 touches both colors (A4-02 board)", "Neutral point (dame) gives 0 points", [] {
        Board b(9); for (int r = 0; r < 9; r++) { put(b, r, 3, X); put(b, r, 5, O); }
        auto s = scoring(b); return s.first + s.second == 27 + 27 + 6.5;
    });
    TEST("A4-06", "One empty region touching both Black and White stones", "Region is not counted for anyone", [] {
        Board b(9); put(b, 4, 4, X); put(b, 4, 5, O); auto s = scoring(b); return s.first == 0.0 && s.second == 6.5;
    });
    TEST("A4-07", "Black wall on column 5, White wall on column 7", "Black 45 > White 15.5 -> Black wins", [] {
        Board b(9); for (int r = 0; r < 9; r++) { put(b, r, 5, X); put(b, r, 7, O); }
        auto s = scoring(b); return s.first == 45.0 && s.second == 15.5 && s.first > s.second;
    });
    TEST("A4-08", "Check 3 different boards", "Score difference always ends in .5 (no draw)", [] {
        Board a(9), b(9), c(13); b.place_stone(4, 4);
        for (int r = 0; r < 13; r++) put(c, r, 6, X);
        for (Board *p : {&a, &b, &c}) { auto s = scoring(*p); double d = std::fabs(s.first - s.second);
            if (!same_double(d - std::floor(d), 0.5)) return false; }
        return true;
    });
    TEST("A4-09", "13x13 board with a Black wall on column 6", "Black = 156 territory", [] {
        Board b(13); for (int r = 0; r < 13; r++) put(b, r, 6, X); auto s = scoring(b); return s.first == 156.0;
    });
    TEST("A4-10", "White captures 1 stone in the corner, rest of board empty", "White = 79 + 1 + 6.5 = 86.5", [] {
        Board b(9); put(b, 0, 0, X); put(b, 0, 1, O); put(b, 1, 0, O);
        auto s = scoring(b); return s.first == 0.0 && s.second == 86.5;
    });

    // ================= A5: Saving =================
    TEST("A5-01", "Save a game to a new file", "save_game returns true and the file exists", [] {
        fs::remove(TMP + "s1.json"); Board b(9); b.place_stone(4, 4);
        return b.save_game(TMP + "s1.json") && fs::exists(TMP + "s1.json");
    });
    TEST("A5-02", "Save into a folder that does not exist yet", "Folder is created and file is saved", [] {
        fs::remove_all(TMP + "newdir"); Board b(9); return b.save_game(TMP + "newdir/slot_1.json") && fs::exists(TMP + "newdir/slot_1.json");
    });
    TEST("A5-03", "Open the saved JSON file", "Contains all fields (size, mode, turn, grid, history, timers...)", [] {
        Board b(9); b.save_game(TMP + "s2.json"); std::ifstream f(TMP + "s2.json"); json j; f >> j;
        for (auto k : {"current_size", "mode", "difficulty", "turn", "pass", "hash_table", "captured", "move_list", "undo_list", "grid", "timer"})
            if (!j.contains(k)) return false;
        return true;
    });
    TEST("A5-04", "Save state A, then overwrite the same file with state B", "Loading gives state B", [] {
        Board a(9); a.place_stone(1, 1); a.save_game(TMP + "ow.json");
        Board bb(9); bb.place_stone(7, 7); bb.save_game(TMP + "ow.json");
        Board c(19); c.load_game(TMP + "ow.json"); return c.get_cell(7, 7) == 1 && c.get_cell(1, 1) == 0;
    });
    TEST("A5-05", "Save a game in the middle with captures", "Capture counters are written in the file", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); put(b, 1, 0, X); b.save_game(TMP + "cap.json");
        std::ifstream f(TMP + "cap.json"); json j; f >> j; return j["captured"][1] == 1;
    });
    TEST("A5-06", "Save a PvE Hard game", "Mode and difficulty are written in the file", [] {
        Board b(9); b.set_mode(GameMode::PVE); b.set_difficulty(Difficulty::HARD); b.save_game(TMP + "md.json");
        std::ifstream f(TMP + "md.json"); json j; f >> j; return j["mode"] == (int)GameMode::PVE && j["difficulty"] == (int)Difficulty::HARD;
    });
    TEST("A5-07", "Save after an Undo", "Redo list is also saved (redo works after loading)", [] {
        Board b(9); b.place_stone(4, 4); b.undo_move(true); b.save_game(TMP + "ud.json");
        Board c(19); c.load_game(TMP + "ud.json"); c.redo_move(); return c.get_cell(4, 4) == 1;
    });
    TEST("A5-08", "Save 3 different games to slot_1, slot_2, slot_3", "Each slot keeps its own game", [] {
        for (int i = 1; i <= 3; i++) { Board b(9); b.place_stone(i, i); b.save_game(TMP + "slot_" + std::to_string(i) + ".json"); }
        for (int i = 1; i <= 3; i++) { Board c(19); c.load_game(TMP + "slot_" + std::to_string(i) + ".json");
            if (c.get_cell(i, i) != 1 || count_stones(c) != 1) return false; }
        return true;
    });

    // ================= A6: Loading =================
    TEST("A6-01", "Load a saved game", "Stones are in the same places", [] {
        Board b(9); b.place_stone(2, 3); b.place_stone(5, 6); b.save_game(TMP + "l1.json");
        Board c(19); c.load_game(TMP + "l1.json"); return snap(c) == snap(b);
    });
    TEST("A6-02", "Load a game saved on White's turn with pass = 1", "Turn = White, pass = 1", [] {
        Board b(9); b.place_stone(2, 3); ui_pass(b); ui_pass(b); b.undo_move(true); b.save_game(TMP + "l2.json");
        Board c(19); c.load_game(TMP + "l2.json"); return c.get_turn() == b.get_turn() && c.get_pass() == 1;
    });
    TEST("A6-03", "Load a game with captures", "Capture counters restored", [] {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X); put(b, 1, 0, X); b.save_game(TMP + "l3.json");
        Board c(19); c.load_game(TMP + "l3.json"); return c.get_captured(1) == 1;
    });
    TEST("A6-04", "Load a game with timers", "Timers restored", [] {
        Board b(9); b.update_timer(42.0); b.save_game(TMP + "l4.json"); Board c(19); c.load_game(TMP + "l4.json");
        return same_double(c.get_timer(0), 42.0);
    });
    TEST("A6-05", "Load a 13x13 game into a 19x19 board", "Board size becomes 13", [] {
        Board b(13); b.save_game(TMP + "l5.json"); Board c(19); c.load_game(TMP + "l5.json"); return c.get_size() == 13;
    });
    TEST("A6-06", "Load a PvE Medium game", "Mode = PvE, difficulty = Medium", [] {
        Board b(9); b.set_mode(GameMode::PVE); b.set_difficulty(Difficulty::MEDIUM); b.save_game(TMP + "l6.json");
        Board c(19); c.load_game(TMP + "l6.json"); return c.get_mode() == GameMode::PVE && c.get_difficulty() == Difficulty::MEDIUM;
    });
    TEST("A6-07", "Load a game, then press Undo", "Last move is undone (history restored)", [] {
        Board b(9); b.place_stone(2, 2); b.place_stone(6, 6); b.save_game(TMP + "l7.json");
        Board c(19); c.load_game(TMP + "l7.json"); c.undo_move(true); return c.get_cell(6, 6) == 0 && c.get_cell(2, 2) == 1;
    });
    TEST("A6-08", "Load a file that does not exist", "Returns false, board unchanged", [] {
        Board b(9); b.place_stone(4, 4); auto s = snap(b); bool ok = b.load_game(TMP + "nope.json");
        return !ok && snap(b) == s;
    });
    TEST("A6-09", "Load a corrupted file (not JSON)", "Returns false (no crash)", [] {
        { std::ofstream f(TMP + "bad.json"); f << "this is not json {{{"; }
        Board b(9); return !b.load_game(TMP + "bad.json");
    });
    TEST("A6-10", "Load a JSON file with missing fields (like the UI: load into a copy)", "Returns false, current game unchanged", [] {
        { std::ofstream f(TMP + "missing.json"); f << "{\"current_size\": 13}"; }
        Board b(9); b.place_stone(4, 4); auto s = snap(b);
        Board loaded = b; bool ok = loaded.load_game(TMP + "missing.json");
        if (ok) b = loaded;
        return !ok && snap(b) == s && b.get_size() == 9;
    });

    // ---------- output ----------
    int passed = 0;
    std::ofstream out("tests/test_results.txt");
    for (auto &r : results) {
        out << r.id << "|" << r.desc << "|" << r.expected << "|" << (r.pass ? "PASS" : "FAIL") << "\n";
        std::cout << (r.pass ? "[PASS] " : "[FAIL] ") << r.id << "  " << r.desc << "\n";
        if (r.pass) passed++;
    }
    std::cout << "\n" << passed << " / " << results.size() << " tests passed\n";
    fs::remove_all(TMP);
    return passed == (int)results.size() ? 0 : 1;
}
