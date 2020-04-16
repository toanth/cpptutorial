/*! \file ai2.cpp
 * \brief A feature-rich connect four game with an updated and challenging AI.
 */

#include <iostream>
#include <vector>
#include <random>
#include <string>
#include <map>
#include <chrono>
using namespace std::literals;

// This is based on the first connect four exercise, which in turn
// is based on the extended solution of the Tic-Tac-Toe exercise.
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


enum class GameState { PLAYING, DRAW, WON };

class Board {
    std::vector<std::vector<FieldState>> fields_;
    const int winning_run_length_;
    GameState state_;


    FieldState field_at(Position pos) const { return fields_.at(pos.row).at(pos.column); }
    FieldState &field_at(Position pos) { return fields_.at(pos.row).at(pos.column); }

    // find the Position of the lowest empty field of a given column.
    // returns an invalid Position if the column is already full
    Position lowest_empty(int column) const {
        for (auto i  {0}; i < num_rows(); ++i) {
            auto pos {Position {i, column}};
            if (field_at(pos) == FieldState::EMPTY) { return pos; }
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
                ++run;
                if (run >= winning_run_length()) { return true; }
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

        for (auto i {-(winning_run_length() - 1)}; i < winning_run_length(); ++i) {
            auto row_index {pos.row};
            auto column_index {pos.column + i};
            won = won || update_run(Position {row_index, column_index}, player, row_run);

            row_index = pos.row - i;
            won = won || update_run(Position {row_index, column_index}, player, other_diagonal_run);

            row_index = pos.row + i;
            won = won || update_run(Position {row_index, column_index}, player, main_diagonal_run);

            column_index = pos.column;
            won = won || update_run(Position {row_index, column_index}, player, column_run);
        }
        return won;
    }

    bool is_valid_column(int column_number) const {
        return column_number >= 0 && column_number < num_columns();
    }

public:
    // if this wasn't marked explicit, we could inadvertently convert
    // an int into a board, which we don't want.
    explicit Board(int num_columns = 7, int num_rows = 6, int winning_run_length = 4) :
            fields_(num_rows, std::vector(num_columns, FieldState::EMPTY)), winning_run_length_ {
                                                                                winning_run_length} {}

    int num_rows() const { return fields_.size(); }

    int num_columns() const { return fields_.at(0).size(); }

    int winning_run_length() const { return winning_run_length_; }

    bool is_valid_position(Position pos) const {
        return pos.row >= 0 && pos.row < num_rows() && is_valid_column(pos.column);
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
        for (auto i {0}; i < num_columns(); ++i) {
            auto move {Move {i, player}};
            if (is_move_valid(move)) { result.push_back(move); }
        }
        return result;
    }

    bool make_move(Move move) {
        if (is_move_valid(move)) {
            auto pos {lowest_empty(move.column)};
            field_at(pos) = move.player;
            if (game_won_at(pos)) {
                state_ = GameState::WON;
            } else if (valid_moves(other_player(move.player)).empty()) {
                state_ = GameState::DRAW;
            }
            return true;
        }
        return false;
    }

    Board after_move(Move move) const {
        auto copy {*this};
        copy.make_move(move);
        return copy;
    }

    GameState game_state() const {
        return state_;
    }

    bool game_over() const {
        return game_state() != GameState::PLAYING;
    }

    bool game_won() const {
        return game_state() == GameState::WON;
    }

    bool game_drawed() const { return game_state() == GameState::DRAW; }

    bool game_won_after(Move next_move) const {
        return after_move(next_move).game_state() == GameState::WON;
    }

    void print() const {
        std::cout << std::endl << std::endl;
        for (auto i {0}; i < num_rows(); ++i) {
            std::cout << " | "s;
            for (auto j {0}; j < num_columns(); ++j) {
                auto current_field {field_at(Position {num_rows() - 1 - i, j})};
                if (current_field == FieldState::X) {
                    std::cout << "X"s;
                } else if (current_field == FieldState::O) {
                    std::cout << "O"s;
                } else {
                    std::cout << "*"s;
                }
                std::cout << " | "s;
            }
            std::cout << "   "s << i + 1 << std::endl << " "s;
            for (auto j {0}; j < num_columns() * 4 + 1; ++j) {
                std::cout << "~"s;
            }
            std::cout << std::endl;
        }
        std::cout << " ";
        for (auto i {0}; i < num_columns(); ++i) {
            std::cout << "  "s << i + 1 << " "s;
        }
        std::cout << std::endl << std::endl << std::endl;
    }

    friend bool operator<(const Board& left, const Board& right) {
        return left.fields_ < right.fields_;
    }
};

struct Ratio {
    int q;
    int n;
};

bool operator<(Ratio left, Ratio right) {
    return left.q * right.n < right.q * left.n;
}



enum class Difficulty { HUMAN, VERY_EASY, EASY, MEDIUM, HARD };

class Player {
    std::mt19937 random_engine_;
    const FieldState player_;
    const Difficulty difficulty_;

    Move input_move(Board board) {
        while (true) {
            std::cout << "Please enter the column number of your next move: "s;
            std::cout << "(between 1 and "s << board.num_columns() << ")"s << std::endl;
            auto column {0};
            std::cin >> column;
            auto result {Move {column-1, player_}};
            if (board.is_move_valid(result)) {
                return result;
            } else {
                std::cout << "Invalid move, please try again!"s << std::endl;
            }
        }
    }

    Move make_random_move(std::vector<Move> moves) {
        int max_val {static_cast<int>(moves.size()) - 1};
        auto dist {std::uniform_int_distribution<int> {0, max_val}};
        return moves.at(dist(random_engine_));
    }

    Move find_winning_move(Board board, std::vector<Move> moves) {
        for (auto move : moves) {
            if (board.game_won_after(move)) { return move; }
        }
        return make_random_move(moves);
    }

    Move make_sensible_move(Board board, std::vector<Move> moves) {
        auto result {find_winning_move(board, moves)};
        if (board.game_won_after(result)) { return result; }

        auto non_loosing_moves {std::vector<Move> {}};
        for (auto move : moves) {
            auto next_position {board.after_move(move)};
            if (next_position.game_over()) { return move; }

            auto opponent {Player {Difficulty::EASY, other_player(player_)}};
            auto opponents_move {opponent.next_move(next_position)};
            if (!next_position.game_won_after(opponents_move)) {
                non_loosing_moves.push_back(move);
            }
        }

        if (non_loosing_moves.empty()) {
            return make_random_move(moves);
        } else {
            return make_random_move(non_loosing_moves);
        }
    }

    void random_playthrough(Board board, Ratio& ratio) {
        ++ratio.n;
        auto current_player {player_};
        while(!board.game_over()) {
            current_player = other_player(current_player);
            board.make_move(make_random_move(board.valid_moves(current_player)));
        }
        if (board.game_drawed()) {
            ++ratio.q; // draw
        } else { // won or lost
            if (current_player == player_) {
                ratio.q += 2; // won
            }
        }
        return;
    }

    Move make_hard_move(Board board, std::vector<Move> moves) {
        std::vector<Ratio> results(moves.size(), Ratio {0, 0});
        auto start {std::chrono::steady_clock::now()};
        while (std::chrono::steady_clock::now() - start < 500ms) {
            for (auto i {0}; i < static_cast<int>(moves.size()); ++i) {
                if (board.game_won_after(moves.at(i))) {
                    return moves.at(i);
                }
                random_playthrough(board.after_move(moves.at(i)), results.at(i));
            }
        }
         // find the maximum element. We'll learn a better way shortly.
        auto max_index {0};
        for (auto i {0}; i < static_cast<int>(moves.size()); ++i) {
            if (results.at(max_index) < results.at(i)) {
                max_index = i;
            }
        }
        return moves.at(max_index);
    }

public:
    explicit Player(Difficulty difficulty, FieldState player = FieldState::X) :
            random_engine_ {std::random_device {}()}, player_ {player}, difficulty_ {difficulty} {}

    // Make a move according to some strategy defined by the difficulty level
    Move next_move(Board board) {
        std::vector<Move> possible_moves {board.valid_moves(player_)};
        switch (difficulty_) {
        case Difficulty::VERY_EASY:
            return make_random_move(possible_moves);
        case Difficulty::EASY:
            return find_winning_move(board, possible_moves);
        case Difficulty::MEDIUM:
            return make_sensible_move(board, possible_moves);
        case Difficulty::HARD:
            return make_hard_move(board, possible_moves);
        default: // let a human player input a move
            return input_move(board);
        }
    }

    Difficulty get_difficulty() {
        return difficulty_;
    }
};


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


void play_game(Board board, std::vector<Player> players) {
    auto game_with_human_player {false};
    for (auto& player: players) {
        if (player.get_difficulty() == Difficulty::HUMAN) {
            game_with_human_player = true;
        }
    }
    while (true) {
        // need to use a reference:
        // Else, we create a copy with the same random_engine -
        // the player would always choose the same "random" numbers
        for (auto& player: players) {
            board.print();
            if (board.game_drawed()) {
                print_message(board, "The game is over. No one won."s);
                return;
            }
            auto move {player.next_move(board)};
            if (player.get_difficulty() != Difficulty::HUMAN) {
                std::cout << "Computer: I play "s << std::to_string(move.column + 1) << std::endl;
            }
            board.make_move(move);
            if (board.game_won()) {
                if (player.get_difficulty() == Difficulty::HUMAN) {
                    print_message(board, "! ! !  V I C T O R Y  ! ! !"s);
                } else if (game_with_human_player) {
                    print_message(board, "Y O U   L O S T"s);
                } else {
                    print_message(board, "The game is over."s);
                }
                return;
            }
        }
    }
}

// By taking the difficulty as int instead of inputting it in this function,
// we can use this in different functions where we handle invalid input differently
Difficulty set_difficulty(int value) {
    std::cout << "Setting the difficulty to "s;
    if (value == 1) {
        std::cout << "VERY EASY? You should try something harder!"s << std::endl;
        return Difficulty::VERY_EASY;
    } else if (value == 2) {
        std::cout << "EASY"s << std::endl;
        return Difficulty::EASY;
    } else if (value == 3) {
        std::cout << "MEDIUM"s << std::endl;
        return Difficulty::MEDIUM;
    } else if (value >= 4) {
        std::cout << "HARD!"s << std::endl;
        return Difficulty::HARD;
    } else {
        std::cout << "Human"s << std::endl;
        return Difficulty::HUMAN;
    }
}

void input_board_side_length(int &width, int &height, int max_value) {
    std::cout << "Enter the width and height of the board: (they "s;
    std::cout << "should not be greater than "s << max_value << ", the default is "s <<
    width << " "s << height << ")"s << std::endl;
    while (true) {
        std::cin >> width >> height;
        if (width <= 1 || width > max_value || height <= 1 || height > max_value) {
            std::cout << "That's not a good board size. Try again!"s << std::endl;
        } else {
            return;
        }
    }
}

int input_winning_run_length(int max_value) {
    while (true) {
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
    Difficulty player1_difficulty;
    Difficulty player2_difficulty;
    FieldState player1_symbol;
    int board_width;
    int board_height;
    int winning_run_length;
};

Settings change_settings() {
    auto new_settings {Settings {Difficulty::HUMAN, Difficulty::MEDIUM, FieldState::X, 7, 6, 4}};
    auto input {0};
    std::cout << std::endl << " S E T T I N G S"s << std::endl;
    std::cout << std::endl << "Enter the difficulty level of the first player: "s;
    std::cout << " (default: 0 for human)"s << std::endl;
    std::cin >> input;
    new_settings.player1_difficulty = set_difficulty(input);

    std::cout << "Enter 1 to use 'o' as the first player's symbol, or another number to use 'x':"s << std::endl;
    std::cin >> input;
    if (input == 1) { new_settings.player1_symbol = FieldState::O; }

    std::cout << std::endl << "Enter the difficulty level of the second player: "s;
    std::cout << " (default: 3 for medium):"s << std::endl;
    std::cin >> input;
    new_settings.player2_difficulty = set_difficulty(input);

    input_board_side_length(new_settings.board_width, new_settings.board_height, 9);

    new_settings.winning_run_length =
        input_winning_run_length(std::min(new_settings.board_width, new_settings.board_height));

    std::cout << std::endl << std::endl;
    return new_settings;
}


int main() {
    auto settings {Settings {Difficulty::HUMAN, Difficulty::MEDIUM, FieldState::X, 7, 6, 4}};
    auto input {0};
    std::cout << "Please enter the difficulty level (between 1 and 4 or 0 for PvP) or another value "s
              << "to go to all settings:"s << std::endl;
    std::cin >> input;
    if (input < 0 || input > 4) {
        settings = change_settings();
    } else {
        settings.player2_difficulty = set_difficulty(input);
    }
    auto board {Board {settings.board_width, settings.board_height, settings.winning_run_length}};
    auto player1 {Player {settings.player1_difficulty, settings.player1_symbol}};
    auto player2 {Player {settings.player2_difficulty, other_player(settings.player1_symbol)}};

    play_game(board, std::vector {player1, player2});
    return 0;
}
