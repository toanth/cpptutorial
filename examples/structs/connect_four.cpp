/*! \file connect_four.cpp
 * \brief A feature-rich connect four game, based on the improved tic-tac-toe solution.
 */

#include <iostream>
#include <vector>
#include <random>
#include <string>
using namespace std::literals;

// This is based on the extended solution of the Tic-Tac-Toe exercise.
// The invincible difficulty has been removed as it would take too long to decide what to do.

enum class FieldState { EMPTY, O, X };

FieldState other_player(FieldState a_player) {
    if (a_player == FieldState::O) {
        return FieldState::X;
    } else {
        return FieldState::O;
    }
}


struct Position {
    int row;
    int column;
};



struct Move {
    int column;
    FieldState player;
};


class Board {
    std::vector<std::vector<FieldState>> fields_;
    const int winning_run_length_;


    FieldState field_at(Position pos) const { return fields_.at(pos.row).at(pos.column); }
    FieldState &field_at(Position pos) { return fields_.at(pos.row).at(pos.column); }

    // find the Position of the lowest empty field of a given column.
    // returns an invalid Position if the column is already full
    Position lowest_empty(int column) const {
        auto i {0};
        while (i < num_rows()) {
            auto pos {Position {num_rows() - 1 - i, column}};
            if (field_at(pos) == FieldState::EMPTY) {
                return pos;
            }
            i = i + 1;
        }
        // return an invalid position
        return Position {-1, -1};
    }

    // A run is a sequence of consecutive fields with the player's token
    // This function changes the run (that's why it's passed by reference)
    // and returns true if the game is won.
    bool update_run(Position pos, FieldState player, int &run) const {
        if (is_valid_position(pos)) {
            if (field_at(pos) == player) {
                run = run + 1;
                if (run >= winning_run_length()) {
                    return true;
                }
            } else {
                run = 0;
            }
        }
        return false;
    }

    // return true if the board contains a run of winning length that includes the given position.
    bool game_won_at(Position pos) const {
        auto player {field_at(pos)};
        auto row_run {0};
        auto column_run {0};
        auto main_diagonal_run {0};
        auto other_diagonal_run {0};
        bool won {false};

        auto i {-(winning_run_length() - 1)};
        while (i < winning_run_length()) {
            auto row_index {pos.row};
            auto column_index {pos.column + i};
            won = won || update_run(Position {row_index, column_index}, player, row_run);

            row_index = pos.row - i;
            won = won || update_run(Position {row_index, column_index}, player, other_diagonal_run);

            row_index = pos.row + i;
            won = won || update_run(Position {row_index, column_index}, player, main_diagonal_run);

            column_index = pos.column;
            won = won || update_run(Position {row_index, column_index}, player, column_run);
            i = i + 1;
        }
        return won;
    }

    bool is_valid_column(int column_number) const {
        return column_number >= 0 && column_number < num_columns();
    }

    // This constructor is unnecessary if you already know about *this
    Board(std::vector<std::vector<FieldState>> fields, int winning_run_length)
        : fields_ {fields}, winning_run_length_ {winning_run_length} {}

public:
    Board(int num_columns = 7, int num_rows = 6, int winning_run_length = 4)
        : fields_(num_rows, std::vector(num_columns, FieldState::EMPTY)),
            winning_run_length_ {winning_run_length} {}

    int num_rows() const { return fields_.size(); }

    int num_columns() const { return fields_.at(0).size(); }

    int winning_run_length() const {
        return winning_run_length_;
    }

    bool is_valid_position(Position pos) const {
        return pos.row >= 0 && pos.row < num_rows()
            && is_valid_column(pos.column);
    }

    bool is_empty(Position pos) const {
        return is_valid_position(pos) && field_at(pos) == FieldState::EMPTY;
    }

    bool is_move_valid(Move move) const {
        return is_valid_column(move.column) && is_valid_position(lowest_empty(move.column));
    }

    std::vector<Move> valid_moves(FieldState player) const {
        auto result {std::vector<Move> {}};
        if (player == FieldState::EMPTY) { return result; }
        auto i {0};
        while (i < num_columns()) {
            auto move {Move {i, player}};
            if (is_move_valid(move)) { result.push_back(move); }
            i = i + 1;
        }
        return result;
    }

    bool change_state(Move move) {
        if (is_move_valid(move)) {
            field_at(lowest_empty(move.column)) = move.player;
            return true;
        }
        return false;
    }

    bool game_drawed() const { return valid_moves(FieldState::O).empty(); }

    bool game_won_after(Move next_move) const {
        if (!is_move_valid(next_move)) { return false; }
        auto board_copy {Board {fields_, winning_run_length_}};
        board_copy.change_state(next_move);
        return board_copy.game_won_at(lowest_empty(next_move.column));
    }

    void print() const {
        auto i {0};
        std::cout << std::endl << std::endl;
        while (i < num_rows()) {
            std::cout << " | "s;
            auto j {0};
            while (j < num_columns()) {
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
            j = 0;
            std::cout << "   "s << i + 1 << std::endl << " "s;
            while (j < num_columns() * 4 + 1) {
                std::cout << "~"s;
                j = j + 1;
            }
            std::cout << std::endl;
            i = i + 1;
        }
        std::cout << " ";
        i = 0;
        while (i < num_columns()) {
            std::cout << "  "s << i + 1 << " "s;
            i = i + 1;
        }
        std::cout << std::endl << std::endl << std::endl;
    }
};

// No more invincible difficulty.
// It would take far too long on normal-sized boards
enum class Difficulty { EASY, MEDIUM, HARD };

class Opponent {
    std::mt19937 random_engine_;
    const FieldState player_;
    const Difficulty difficulty_;

    Move make_random_move(Board board, std::vector<Move> moves) {
        int max_val {static_cast<int>(moves.size() - 1)};
        auto dist {std::uniform_int_distribution<int> {0, max_val}};
        return moves.at(dist(random_engine_));
    }

    Move find_winning_move(Board board, std::vector<Move> moves) {
        auto i {0};
        while (i < moves.size()) {
            if (board.game_won_after(moves.at(i))) { return moves.at(i); }
            i = i + 1;
        }
        return make_random_move(board, moves);
    }

    Move make_hard_move(Board board, std::vector<Move> moves) {
        auto result {find_winning_move(board, moves)};
        if (board.game_won_after(result)) { return result; }

        auto non_loosing_moves {std::vector<Move> {}};
        auto i {0};
        while (i < moves.size()) {
            auto board_copy {board};
            board_copy.change_state(moves.at(i));
            if (board_copy.game_drawed()) { return moves.at(i); }
            Opponent human {Difficulty::MEDIUM, other_player(player_)};
            auto human_move {human.next_move(board_copy)};
            if (!board_copy.game_won_after(human_move)) {
                non_loosing_moves.push_back(moves.at(i));
            }
            i = i + 1;
        }
        if (non_loosing_moves.empty()) {
            return make_random_move(board, moves);
        } else {
            return make_random_move(board, non_loosing_moves);
        }
    }

public:
    Opponent(Difficulty difficulty, FieldState player = FieldState::X) :
            random_engine_ {std::random_device {}()}, player_ {player}, difficulty_ {difficulty} {}

    // The only public method (aside from the constructor);
    // we make a move according to some strategy defined by the difficulty level
    Move next_move(Board board) {
        std::vector<Move> possible_moves {board.valid_moves(player_)};
        if (difficulty_ == Difficulty::EASY) {
            return make_random_move(board, possible_moves);
        } else if (difficulty_ == Difficulty::MEDIUM) {
            return find_winning_move(board, possible_moves);
        } else {
            return make_hard_move(board, possible_moves);
        }
    }
};



int input_column() {
    std::cout << "Please enter the column number of your next move: " << std::endl;
    auto i {0};
    std::cin >> i;
    return i - 1;
}


Move input_move(Board board, FieldState human_symbol) {
    while (true) {
        auto result {Move {input_column(), human_symbol}};
        if (board.is_move_valid(result)) {
            return result;
        } else {
            std::cout << "Invalid move, please try again!" << std::endl;
        }
    }
}

// Improved formatting of game ending messages.
void print_message(Board board, std::string message) {
    board.print();
    auto bar {std::string(message.size() + 7, '-')};
    bar.at(0)              = ' ';
    bar.at(1)              = '+';
    bar.at(bar.size() - 1) = '+';
    std::cout << std::endl << bar << std::endl;
    std::cout << " |  "s << message << "  |"s << std::endl;
    std::cout << bar << std::endl << std::endl << std::endl;
}

void print_draw_message(Board board) {
    print_message(board, "The game is over. No one won."s);
}


void play_game(Board board, Opponent opponent, FieldState human_symbol) {
    while (!board.game_drawed()) {
        board.print();
        auto move {input_move(board, human_symbol)};
        if (board.game_won_after(move)) {
            board.change_state(move);
            print_message(board, "! ! !  V I C T O R Y  ! ! !"s);
            return;
        }
        board.change_state(move);
        if (board.game_drawed()) {
            print_draw_message(board);
            return;
        }
        move = opponent.next_move(board);
        std::cout << "Computer: I play "s << std::to_string(move.column + 1) << std::endl;
        if (board.game_won_after(move)) {
            board.change_state(move);
            print_message(board, "Y O U   L O S T"s);
            return;
        }
        board.change_state(move);
    }
    print_draw_message(board);
}

// By taking the difficulty as int instead of inputting it in this function,
// we can use this in different functions where we handle invalid input differently
Difficulty set_difficulty(int value) {
    auto difficulty {Difficulty::EASY};
    std::cout << "Setting the difficulty to "s;
    if (value == 2) {
        difficulty = Difficulty::MEDIUM;
        std::cout << "MEDIUM"s << std::endl;
    } else if (value >= 3) {
        difficulty = Difficulty::HARD;
        std::cout << "HARD"s << std::endl;
    } else {
        std::cout << "EASY? You should try something harder!"s << std::endl;
    }
    return difficulty;
}

void input_board_side_length(int& width, int& height, int max_value) {
    while (true) {
        std::cout << "Enter the width and height of the board: (they "s;
        std::cout << "should not be greater than "s << max_value << ")"s << std::endl;
        std::cin >> width >> height;
        if (width <= 1 || width > max_value || height <= 1 || height >= max_value) {
            std::cout << "That's not a good board size. Try again!"s << std::endl;
        } else {
            return;
        }
    }
}

int input_winning_run_length(int max_value) {
    while(true) {
        std::cout << "Enter how many consecutive pieces are necessary to win: "s;
        std::cout << "(should not be greater than "s << max_value << ")"s << std::endl;
        auto length {0};
        std::cin >> length;
        if (length <= 1 || length > max_value) {
            std::cout << "That's not a good length, try again!"s << std::endl;
        } else {
            return length;
        }
    }
}

// A simple struct to keep all changeable settings in one place.
struct Settings {
    Difficulty difficulty;
    bool human_start;
    FieldState human_symbol;
    int board_width;
    int board_height;
    int winning_run_length;
};

Settings change_settings() {
    auto new_settings {Settings {Difficulty::EASY, true, FieldState::X, 7, 6, 4}};
    auto input {0};
    std::cout << std::endl << " S E T T I N G S"s << std::endl;
    std::cout << std::endl << "Enter the difficulty level:"s << std::endl;
    std::cin >> input;
    new_settings.difficulty = set_difficulty(input);

    std::cout << "Enter 1 to be the first player, or another number to let the computer start:"s << std::endl;
    std::cin >> input;
    new_settings.human_start = input == 1;

    std::cout << "Enter 1 to use 'o' as your symbol, or another number to use 'x':"s << std::endl;
    std::cin >> input;
    if (input == 1) { new_settings.human_symbol = FieldState::O; }

    input_board_side_length(new_settings.board_width, new_settings.board_height, 9);

    new_settings.winning_run_length =
         input_winning_run_length(std::min(new_settings.board_width, new_settings.board_height));

    std::cout << std::endl << std::endl;
    return new_settings;
}

int main() {
    auto settings {Settings {Difficulty::MEDIUM, true, FieldState::X, 7, 6, 4}};
    auto input {0};
    std::cout << "Please enter the difficulty level (between 1 and 3) or another value "s
              << "to go to all settings:"s << std::endl;
    std::cin >> input;
    if (input < 1 || input > 3) {
        settings = change_settings();
    } else {
        settings.difficulty = set_difficulty(input);
    }
    auto board {Board {settings.board_width, settings.board_height, settings.winning_run_length}};
    auto computer {Opponent {settings.difficulty, other_player(settings.human_symbol)}};
    if (!settings.human_start) {
        auto first_move {computer.next_move(board)};
        std::cout << "Computer: My first move is " << std::to_string(first_move.column + 1) << std::endl;
        board.change_state(first_move);
    }
    play_game(board, computer, settings.human_symbol);
    return 0;
}
