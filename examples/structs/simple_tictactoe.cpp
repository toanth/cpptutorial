#include <iostream>
#include <vector>
#include <random>
#include <string>
using namespace std::literals;



enum class FieldState { EMPTY, O, X };


struct Position {
    int row;
    int column;
};



struct Move {
    Position pos;
    FieldState player;
};



class Board {
    std::vector<std::vector<FieldState>> fields_;


    const FieldState &field_at(Position pos) const { return fields_.at(pos.row).at(pos.column); }
    FieldState &field_at(Position pos) { return fields_.at(pos.row).at(pos.column); }

    void update_win_var(Position pos, FieldState player, bool &maybe_won) const {
        maybe_won = maybe_won && field_at(pos) == player;
    }

    Board(std::vector<std::vector<FieldState>> fields) : fields_ {fields} {}

public:
    Board(int sidelength = 3) : fields_(sidelength, std::vector(sidelength, FieldState::EMPTY)) {}

    int sidelength() const { return fields_.size(); }

    bool is_valid_position(Position pos) const {
        return pos.row >= 0 && pos.row < sidelength() && pos.column >= 0 && pos.column < sidelength();
    }

    bool is_empty(Position pos) const {
        return is_valid_position(pos) && field_at(pos) == FieldState::EMPTY;
    }

    bool is_move_valid(Move move) const { return is_empty(move.pos); }

    std::vector<Move> valid_moves(FieldState player) const {
        auto result {std::vector<Move> {}};
        if (player == FieldState::EMPTY) { return result; }
        auto i {0};
        while (i < sidelength()) {
            auto j {0};
            while (j < sidelength()) {
                auto current_pos {Position {i, j}};
                if (is_empty(current_pos)) { result.push_back(Move {current_pos, player}); }
                j = j + 1;
            }
            i = i + 1;
        }
        return result;
    }

    bool change_state(Move move) {
        if (is_move_valid(move)) {
            field_at(move.pos) = move.player;
            return true;
        }
        return false;
    }

    bool game_drawed() const { return valid_moves(FieldState::O).empty(); }

    bool game_won_at(Position pos) const {
        auto player {field_at(pos)};
        auto win_row {true};
        auto win_column {true};
        auto win_main_diagonal {pos.row == pos.column};
        auto win_other_diagonal {pos.row == sidelength() - 1 - pos.column};
        auto current_position {pos};
        auto i {0};
        while (i < sidelength()) {
            current_position = Position {pos.row, i};
            update_win_var(current_position, player, win_row);
            current_position = Position {i, pos.column};
            update_win_var(current_position, player, win_column);
            current_position = Position {i, i};
            update_win_var(current_position, player, win_main_diagonal);
            current_position = Position {i, sidelength() - 1 - i};
            update_win_var(current_position, player, win_other_diagonal);
            i = i + 1;
        }
        return win_row || win_column || win_main_diagonal || win_other_diagonal;
    }

    bool game_won_after(Move next_move) const {
        if (!is_move_valid(next_move)) { return false; }
        auto board_copy {Board {fields_}};
        board_copy.field_at(next_move.pos) = next_move.player;
        return board_copy.game_won_at(next_move.pos);
    }

    void print() const {
        auto board_length {sidelength() * 4 + 2};
        std::cout << std::endl << std::endl << " "s;
        auto i {0};
        while (i < board_length) {
            std::cout << "~"s;
            i = i + 1;
        }
        std::cout << std::endl;
        i = 0;
        while (i < sidelength()) {
            std::cout << "  |"s;
            auto j {0};
            while (j < sidelength()) {
                auto current_state {field_at(Position {i, j})};
                if (current_state == FieldState::X) {
                    std::cout << "X"s;
                } else if (current_state == FieldState::O) {
                    std::cout << "O"s;
                } else {
                    std::cout << "*"s;
                }
                std::cout << " | "s;
                j = j + 1;
            }
            std::cout << "   "s << i + 1 << std::endl << " "s;
            j = 0;
            while (j < board_length) {
                std::cout << "~"s;
                j = j + 1;
            }
            std::cout << std::endl;
            i = i + 1;
        }
        i = 0;
        while (i < sidelength()) {
            std::cout << "  "s << i + 1 << " "s;
            i = i + 1;
        }
        std::cout << std::endl << std::endl;
    }
};

class Opponent {
    std::mt19937 random_engine_;
    FieldState player_;

public:
    Opponent(FieldState player = FieldState::X) :
            random_engine_ {std::random_device {}()}, player_ {player} {}

    Move next_move(const Board &board) {
        std::vector<Move> possible_moves {board.valid_moves(player_)};
        int max_val {static_cast<int>(possible_moves.size() - 1)};
        auto dist {std::uniform_int_distribution<int> {0, max_val}};
        return possible_moves.at(dist(random_engine_));
    }
};



Position input_position() {
    std::cout << "Please enter the row and column numbers of your next move: " << std::endl;
    auto i {0};
    auto j {0};
    std::cin >> i >> j;
    return Position {i - 1, j - 1};
}


Move input_move(const Board &board, FieldState human_symbol) {
    while (true) {
        auto pos {input_position()};
        if (board.is_empty(pos)) {
            return Move {pos, human_symbol};
        } else {
            std::cout << "Invalid move, please try again!" << std::endl;
        }
    }
}

void print_draw_message(const Board &board) {
    board.print();
    std::cout << "The game is over. No one won."s << std::endl << std::endl;
}


void play_game(Board board, Opponent opponent, FieldState human_symbol) {
    while (!board.game_drawed()) {
        board.print();
        auto move {input_move(board, human_symbol)};
        if (board.game_won_after(move)) {
            board.change_state(move);
            board.print();
            std::cout << "! ! !  V I C T O R Y  ! ! !"s << std::endl << std::endl;
            return;
        }
        board.change_state(move);
        if (board.game_drawed()) {
            print_draw_message(board);
            return;
        }
        move = opponent.next_move(board);
        if (board.game_won_after(move)) {
            board.change_state(move);
            board.print();
            std::cout << "Y O U   L O S T"s << std::endl << std::endl;
            return;
        }
        board.change_state(move);
    }
    print_draw_message(board);
}


int main() {
    auto board {Board {}};
    auto computer {Opponent {FieldState::O}};
    play_game(board, computer, FieldState::X);
}
