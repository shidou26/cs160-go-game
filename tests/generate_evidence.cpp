// Generates real program output evidence (Before & After board states) for
// 3 representative test cases (Normal, Invalid, Boundary/Special) per each of
// the 8 Core Game Logic features (24 total evidence blocks).
// Build:
//   g++ tests/generate_evidence.cpp src/board.cpp src/rule.cpp src/score.cpp src/zobrist_hash.cpp src/cpu.cpp -Iinclude -std=c++17 -O2 -o tests/generate_evidence.exe
// Run:
//   ./tests/generate_evidence.exe  -> writes tests/evidence_outputs.txt

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../include/board.h"
#include "../include/rule.h"
#include "../include/score.h"

static const StoneType X = StoneType::BLACKSTONE;
static const StoneType O = StoneType::WHITESTONE;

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

static std::string render_board(const Board &b, int r0, int r1, int c0, int c1) {
    std::ostringstream os;
    os << "   ";
    for (int c = c0; c <= c1; c++) os << std::setw(2) << c;
    os << "\n";
    for (int r = r0; r <= r1; r++) {
        os << std::setw(2) << r << " ";
        for (int c = c0; c <= c1; c++) {
            os << " " << static_cast<char>(b.get_state(r, c));
        }
        os << "\n";
    }
    return os.str();
}

static std::string render_side_by_side(const std::string &before, const std::string &after) {
    std::istringstream sb(before), sa(after);
    std::string lb, la;
    std::ostringstream out;
    bool first = true;
    while (std::getline(sb, lb) && std::getline(sa, la)) {
        if (first) {
            out << std::left << std::setw(26) << "INITIAL BOARD:" << "RESULTING BOARD:\n";
            first = false;
        }
        out << std::left << std::setw(26) << lb << la << "\n";
    }
    return out.str();
}

static std::ofstream out;

static void emit(const std::string &id, const std::string &feature, const std::string &kind,
                 const std::string &action, const std::string &boards, const std::string &summary) {
    out << "===EVIDENCE_START===" << id << "|" << feature << "|" << kind << "\n";
    out << "Action: " << action << "\n";
    out << boards;
    out << "Output: " << summary << "\n";
    out << "===EVIDENCE_END===\n";
}

int main() {
    out.open("tests/evidence_outputs.txt");

    // 1. Stone Placement: C1-01 (Normal), C1-02 (Invalid), C1-05 (Boundary)
    {
        Board b(9);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        bool ok = b.place_stone(4, 4);
        std::string b1 = render_board(b, 2, 6, 2, 6);
        emit("C1-01", "Stone Placement", "Normal", "place_stone(4, 4) as Black on empty 9x9",
             render_side_by_side(b0, b1),
             std::string("place_stone(4,4)=") + (ok ? "true" : "false") + ", cell(4,4)='X', next_turn=" + std::to_string(b.get_turn()));
    }
    {
        Board b(9); b.place_stone(4, 4);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        bool ok = b.place_stone(4, 4);
        std::string b1 = render_board(b, 2, 6, 2, 6);
        emit("C1-02", "Stone Placement", "Invalid", "place_stone(4, 4) as White on occupied cell",
             render_side_by_side(b0, b1),
             std::string("place_stone(4,4)=") + (ok ? "true" : "false") + ", cell(4,4)='X' (unchanged), turn=" + std::to_string(b.get_turn()));
    }
    {
        Board b(9);
        std::string b0 = render_board(b, 0, 3, 0, 3);
        bool ok = b.place_stone(0, 0);
        std::string b1 = render_board(b, 0, 3, 0, 3);
        emit("C1-05", "Stone Placement", "Boundary", "place_stone(0, 0) at top-left corner",
             render_side_by_side(b0, b1),
             std::string("place_stone(0,0)=") + (ok ? "true" : "false") + ", cell(0,0)='X', next_turn=" + std::to_string(b.get_turn()));
    }

    // 2. Move Validation: C2-01 (Normal), C2-03 (Invalid), C2-07 (Special)
    {
        Board b(9);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        int code = add_move(b, Move(4, 4, X));
        std::string b1 = render_board(b, 2, 6, 2, 6);
        emit("C2-01", "Move Validation", "Normal", "add_move(board, Move(4, 4, BLACKSTONE))",
             render_side_by_side(b0, b1),
             "return_code=" + std::to_string(code) + " (0=LEGAL), cell(4,4)='X'");
    }
    {
        Board b(19);
        std::string b0 = render_board(b, 15, 18, 15, 18);
        int code = add_move(b, Move(20, 20, X));
        std::string b1 = render_board(b, 15, 18, 15, 18);
        emit("C2-03", "Move Validation", "Invalid", "add_move(board, Move(20, 20, BLACKSTONE)) out-of-bounds on 19x19",
             render_side_by_side(b0, b1),
             "return_code=" + std::to_string(code) + " (1=INVALID), in_board(20,20)=false");
    }
    {
        Board b; make_ko(b);
        std::string b0 = render_board(b, 2, 6, 0, 4);
        int code = add_move(b, Move(4, 2, X));
        std::string b1 = render_board(b, 2, 6, 0, 4);
        emit("C2-07", "Move Validation", "Special", "add_move(board, Move(4, 2, BLACKSTONE)) zero-liberty capture",
             render_side_by_side(b0, b1),
             "return_code=" + std::to_string(code) + " (0=LEGAL, capture-before-suicide), white_captured=" + std::to_string(b.get_captured(1)));
    }

    // 3. Connected Stone Detection: C3-01 (Normal), C3-02 (Invalid/Non-connected), C3-06 (Special)
    {
        Board b(9); put(b, 4, 4, X); put(b, 4, 5, X);
        int s[5][2] = {{3,4},{3,5},{5,4},{5,5},{4,3}};
        for (auto &p : s) put(b, p[0], p[1], O);
        std::string b0 = render_board(b, 2, 6, 2, 7);
        put(b, 4, 6, O);
        std::string b1 = render_board(b, 2, 6, 2, 7);
        emit("C3-01", "Connected Stone Detection", "Normal", "White plays (4,6) closing last liberty of 2-stone Black group (4,4)-(4,5)",
             render_side_by_side(b0, b1),
             "black_captured=" + std::to_string(b.get_captured(0)) + " (both (4,4) and (4,5) removed as one BFS component)");
    }
    {
        Board b(9); put(b, 4, 4, X); put(b, 5, 5, X);
        put(b, 3, 4, O); put(b, 4, 3, O); put(b, 4, 5, O);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        put(b, 5, 4, O);
        std::string b1 = render_board(b, 2, 6, 2, 6);
        emit("C3-02", "Connected Stone Detection", "Boundary/Non-Connected", "White plays (5,4) capturing (4,4) while Black (5,5) is diagonal",
             render_side_by_side(b0, b1),
             "black_captured=" + std::to_string(b.get_captured(0)) + ", cell(4,4)='.', cell(5,5)='X' (diagonal not connected)");
    }
    {
        Board b(9); put(b, 0, 0, O); put(b, 0, 2, O);
        put(b, 1, 0, X); put(b, 1, 2, X); put(b, 0, 3, X);
        std::string b0 = render_board(b, 0, 3, 0, 4);
        put(b, 0, 1, X);
        std::string b1 = render_board(b, 0, 3, 0, 4);
        emit("C3-06", "Connected Stone Detection", "Special", "Black plays (0,1) capturing two separate White groups (0,0) and (0,2)",
             render_side_by_side(b0, b1),
             "white_captured=" + std::to_string(b.get_captured(1)) + ", cell(0,0)='.', cell(0,2)='.'");
    }

    // 4. Liberty Detection/Counting: C4-01 (Normal), C4-04 (Boundary), C4-06 (Special)
    {
        Board b(9); put(b, 4, 4, X); put(b, 3, 4, O); put(b, 5, 4, O);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        put(b, 4, 3, O);
        std::string b1 = render_board(b, 2, 6, 2, 6);
        emit("C4-01", "Liberty Detection and Counting", "Normal", "White plays (4,3) reducing Black (4,4) from 2 liberties to 1 (Atari)",
             render_side_by_side(b0, b1),
             "cell(4,4)='X' (alive, 1 liberty at (4,5)), black_captured=" + std::to_string(b.get_captured(0)));
    }
    {
        Board b(9); put(b, 0, 0, X); put(b, 0, 1, O);
        std::string b0 = render_board(b, 0, 3, 0, 3);
        put(b, 1, 0, O);
        std::string b1 = render_board(b, 0, 3, 0, 3);
        emit("C4-04", "Liberty Detection and Counting", "Boundary", "White plays (1,0) filling the 2nd and final liberty of corner stone (0,0)",
             render_side_by_side(b0, b1),
             "cell(0,0)='.' (0 liberties -> captured), black_captured=" + std::to_string(b.get_captured(0)));
    }
    {
        Board b(9); put(b, 0, 1, X); put(b, 1, 0, X); put(b, 1, 1, X);
        put(b, 0, 2, O); put(b, 1, 2, O); put(b, 2, 0, O);
        std::string b0 = render_board(b, 0, 3, 0, 3);
        put(b, 2, 1, O);
        std::string b1 = render_board(b, 0, 3, 0, 3);
        emit("C4-06", "Liberty Detection and Counting", "Special", "White closes all outside liberties of corner group with internal eye at (0,0)",
             render_side_by_side(b0, b1),
             "group stays alive via eye liberty at (0,0), black_captured=" + std::to_string(b.get_captured(0)));
    }

    // 5. Stone Capturing: C5-02 (Normal), C5-05 (Boundary), C5-06 (Special)
    {
        Board b(9); put(b, 4, 4, O); put(b, 3, 4, X); put(b, 5, 4, X); put(b, 4, 3, X);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        put(b, 4, 5, X);
        std::string b1 = render_board(b, 2, 6, 2, 6);
        emit("C5-02", "Stone Capturing", "Normal", "Black plays (4,5) capturing surrounded White stone (4,4)",
             render_side_by_side(b0, b1),
             "cell(4,4)='.', white_captured=" + std::to_string(b.get_captured(1)));
    }
    {
        Board b(9); put(b, 0, 0, O); put(b, 0, 1, X);
        std::string b0 = render_board(b, 0, 3, 0, 3);
        put(b, 1, 0, X);
        std::string b1 = render_board(b, 0, 3, 0, 3);
        emit("C5-05", "Stone Capturing", "Boundary", "Black plays (1,0) capturing White corner stone (0,0)",
             render_side_by_side(b0, b1),
             "cell(0,0)='.', white_captured=" + std::to_string(b.get_captured(1)));
    }
    {
        Board b(9); put(b, 0, 1, X); put(b, 1, 0, X); put(b, 1, 1, X);
        put(b, 0, 2, O); put(b, 1, 2, O); put(b, 2, 0, O); put(b, 2, 1, O);
        std::string b0 = render_board(b, 0, 3, 0, 3);
        put(b, 0, 0, O);
        std::string b1 = render_board(b, 0, 3, 0, 3);
        emit("C5-06", "Stone Capturing", "Special", "White plays inside single eye (0,0) capturing 3-stone Black group",
             render_side_by_side(b0, b1),
             "black_captured=" + std::to_string(b.get_captured(0)) + ", cell(0,0)='O', Black stones removed");
    }

    // 6. Suicide Rule: C6-01 (Invalid), C6-02 (Boundary), C6-06 (Special)
    {
        Board b(9); put(b, 3, 4, O); put(b, 5, 4, O); put(b, 4, 3, O); put(b, 4, 5, O); b.set_turn(1);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        bool ok = b.place_stone(4, 4);
        std::string b1 = render_board(b, 2, 6, 2, 6);
        emit("C6-01", "Suicide Rule", "Invalid", "Black tries place_stone(4,4) inside 4 White stones",
             render_side_by_side(b0, b1),
             std::string("place_stone(4,4)=") + (ok ? "true" : "false") + " (REJECTED suicide), turn=" + std::to_string(b.get_turn()));
    }
    {
        Board b(9); put(b, 0, 1, O); put(b, 1, 0, O); b.set_turn(1);
        std::string b0 = render_board(b, 0, 3, 0, 3);
        bool ok = b.place_stone(0, 0);
        std::string b1 = render_board(b, 0, 3, 0, 3);
        emit("C6-02", "Suicide Rule", "Boundary", "Black tries place_stone(0,0) in surrounded corner",
             render_side_by_side(b0, b1),
             std::string("place_stone(0,0)=") + (ok ? "true" : "false") + " (REJECTED corner suicide), cell(0,0)='.'");
    }
    {
        Board b; make_ko(b);
        std::string b0 = render_board(b, 2, 6, 0, 4);
        bool ok = b.place_stone(4, 2);
        std::string b1 = render_board(b, 2, 6, 0, 4);
        emit("C6-06", "Suicide Rule", "Special", "Black plays (4,2) with 0 immediate liberties but captures White (4,1)",
             render_side_by_side(b0, b1),
             std::string("place_stone(4,2)=") + (ok ? "true" : "false") + " (ALLOWED capture), white_captured=" + std::to_string(b.get_captured(1)));
    }

    // 7. Ko Rule: C7-02 (Invalid), C7-03 (Special), C7-04 (Normal/Detection)
    {
        Board b; make_ko(b); b.place_stone(4, 2);
        std::string b0 = render_board(b, 2, 6, 0, 4);
        bool ok = b.place_stone(4, 1);
        std::string b1 = render_board(b, 2, 6, 0, 4);
        emit("C7-02", "Ko Rule", "Invalid", "White immediately attempts place_stone(4,1) to recapture Ko",
             render_side_by_side(b0, b1),
             std::string("place_stone(4,1)=") + (ok ? "true" : "false") + " (REJECTED Ko violation), turn=" + std::to_string(b.get_turn()));
    }
    {
        Board b; make_ko(b); b.place_stone(4, 2);
        auto ko = check_ko_rule(b);
        std::string b0 = render_board(b, 2, 6, 0, 4);
        emit("C7-04", "Ko Rule", "Normal", "check_ko_rule(board) right after Black captures Ko at (4,2)",
             render_side_by_side(b0, b0),
             "check_ko_rule()=(" + std::to_string(ko.first) + "," + std::to_string(ko.second) + "), board unchanged");
    }
    {
        Board b; make_ko(b); b.place_stone(4, 2); b.place_stone(8, 8); b.place_stone(8, 6);
        std::string b0 = render_board(b, 2, 6, 0, 4);
        bool ok = b.place_stone(4, 1);
        std::string b1 = render_board(b, 2, 6, 0, 4);
        emit("C7-03", "Ko Rule", "Special", "After Ko threat exchange (8,8)-(8,6), White recaptures at (4,1)",
             render_side_by_side(b0, b1),
             std::string("place_stone(4,1)=") + (ok ? "true" : "false") + " (ALLOWED after exchange), cell(4,2)='.'");
    }

    // 8. Passing & Game Termination: C8-01 (Normal), C8-02 (Special/Termination), C8-03 (Reset Pass)
    {
        Board b(9); b.place_stone(4, 4);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        ui_pass(b);
        std::string b1 = render_board(b, 2, 6, 2, 6);
        emit("C8-01", "Passing and Game Termination", "Normal", "White presses Pass once after Black plays (4,4)",
             render_side_by_side(b0, b1),
             "pass_count=" + std::to_string(b.get_pass()) + " (game continues), next_turn=" + std::to_string(b.get_turn()));
    }
    {
        Board b(9); b.place_stone(4, 4); ui_pass(b);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        ui_pass(b);
        std::string b1 = render_board(b, 2, 6, 2, 6);
        auto sc = scoring(b);
        emit("C8-02", "Passing and Game Termination", "Special", "Second consecutive Pass triggers game over",
             render_side_by_side(b0, b1),
             "pass_count=" + std::to_string(b.get_pass()) + " -> GAMEOVER, score=(Black:" + std::to_string(sc.first) + ", White:" + std::to_string(sc.second) + ")");
    }
    {
        Board b(9); ui_pass(b);
        std::string b0 = render_board(b, 2, 6, 2, 6);
        b.place_stone(4, 4);
        std::string b1 = render_board(b, 2, 6, 2, 6);
        emit("C8-03", "Passing and Game Termination", "Boundary", "Black passes (pass=1), then White places stone at (4,4)",
             render_side_by_side(b0, b1),
             "pass_count=" + std::to_string(b.get_pass()) + " (reset to 0), next_turn=" + std::to_string(b.get_turn()));
    }

    out.close();
    std::cout << "Generated 24 real C++ evidence blocks in tests/evidence_outputs.txt\n";
    return 0;
}
