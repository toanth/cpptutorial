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



enum class GameState { RUNNING, DRAW, WON };

// Because we were careful not to use the "hard-coded" value of three (except for the constructor)
// for the side length,
// we don't have to change any code in this class.
class Board {
    std::vector<std::vector<FieldState>> fields_;
    GameState state_;
    const int winning_run_length_;


    FieldState field_at(Position pos) const { return fields_.at(pos.row).at(pos.column); }
    FieldState &field_at(Position pos) { return fields_.at(pos.row).at(pos.column); }

    // find the Position of the lowest empty field of a given column.
    // returns an invalid Position if the column is already full
    Position lowest_empty(int column) const {
        auto i {0};
        while (i < num_rows()) {
            auto pos {Position {num_rows() - 1 - i, column}};
            if (field_at(pos) == FieldState::EMPTY) { return pos; }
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
            i   = i + 1;
        }
        return won;
    }

    bool game_drawed() const { return valid_moves(FieldState::O).empty(); }

    bool is_valid_column(int column_number) const {
        return column_number >= 0 && column_number < num_columns();
    }

    // This private constructor is unnecessary if you already know about *this.
    Board(std::vector<std::vector<FieldState>> fields, GameState state, int winning_run_length)
        : fields_ {fields}, state_ {state}, winning_run_length_ {winning_run_length} {}

public:
    Board(int num_columns = 7, int num_rows = 6, int winning_run_length = 4) :
            fields_(num_rows, std::vector(num_columns, FieldState::EMPTY)),
            state_ {GameState::RUNNING}, winning_run_length_ {winning_run_length} {}

    GameState game_state() const { return state_; }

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
        auto i {0};
        while (i < num_columns()) {
            auto move {Move {i, player}};
            if (is_move_valid(move)) { result.push_back(move); }
            i = i + 1;
        }
        return result;
    }

    bool make_move(Move move) {
        if (!is_move_valid(move)) {
            return false;
        }
        auto changed_pos {lowest_empty(move.column)};
        field_at(changed_pos) = move.player;
        if (game_won_at(changed_pos)) {
            state_ = GameState::WON;
        } else if (game_drawed()){
            state_ = GameState::DRAW;
        }
        return true;
    }

    // Returns a new board where the move has been made.
    // This board remains unchanged.
    Board after_move(Move move) const {
        auto board_copy {Board {fields_, state_, winning_run_length_}};
        board_copy.make_move(move);
        return board_copy;
    }


    bool game_won_after(Move next_move) const {
        return after_move(next_move).game_state() == GameState::WON;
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



// An enum class is more readable than a simple int to represent the difficulty level.
enum class Difficulty { HUMAN, VERY_EASY, EASY, MEDIUM };

class Player {
    std::mt19937 random_engine_;
    const FieldState player_;
    const Difficulty difficulty_;

    // This is essentially the same method as in the simple solution,
    // but by taking the moves as parameters, we use it in additional situations.
    Move find_random_move(std::vector<Move> moves) {
        int max_val {static_cast<int>(moves.size() - 1)};
        auto dist {std::uniform_int_distribution<int> {0, max_val}};
        return moves.at(dist(random_engine_));
    }

    // If we can win in this move, we do so. Else, we make a random move.
    Move find_winning_move(Board board, std::vector<Move> moves) {
        auto i {0};
        while (i < static_cast<int>(moves.size())) {
            if (board.game_won_after(moves.at(i))) { return moves.at(i); }
            i = i + 1;
        }
        return find_random_move(moves);
    }

    // If we can win in this move, we do so.
    // We simulate each possible move and test if the opponent could win
    // by calling find_winning_move.
    // We store all moves that did not allow the opponent to win in a std::vector.
    // If there's any such move, we pick one at random.
    // Else, we pick random move from all possible moves, and the opponent can win.
    Move find_sensible_move(Board board, std::vector<Move> moves) {
        auto result {find_winning_move(board, moves)};
        if (board.game_won_after(result)) { return result; }

        auto non_loosing_moves {std::vector<Move> {}};
        auto i {0};
        while (i < static_cast<int>(moves.size())) {
            auto next_position {board.after_move(moves.at(i))};
            if (next_position.game_state() != GameState::RUNNING) {
                return moves.at(i);
            }
            Player opponent {Difficulty::EASY, other_player(player_)};
            auto opponents_move {opponent.next_move(next_position)};
            if (!next_position.game_won_after(opponents_move)) {
                non_loosing_moves.push_back(moves.at(i));
            }
            i = i + 1;
        }
        if (non_loosing_moves.empty()) {
            return find_random_move(moves);
        } else {
            return find_random_move(non_loosing_moves);
        }
    }

public:
    Player(Difficulty difficulty, FieldState player = FieldState::X) :
            random_engine_ {std::random_device {}()}, player_ {player}, difficulty_ {difficulty} {}

    // Make a move according to some strategy defined by the difficulty level
    Move next_move(Board board) {
        std::vector<Move> possible_moves {board.valid_moves(player_)};
        if (difficulty_ == Difficulty::VERY_EASY) {
            return find_random_move(possible_moves);
        } else if (difficulty_ == Difficulty::EASY) {
            return find_winning_move(board, possible_moves);
        } else if (difficulty_ == Difficulty::MEDIUM) {
            return find_sensible_move(board, possible_moves);
        } else {
            return input_move(board, player_);
        }
    }

    Difficulty difficulty() const { return difficulty_; }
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


// Need to use a reference:
// Else, we create a copy with the same random_engine -
// the player would always choose the same "random" numbers
void make_move(Board& board, Player& player) {
    board.print();
    auto move {player.next_move(board)};
    if (player.difficulty() != Difficulty::HUMAN) {
        std::cout << "Computer: I play "s << move.column + 1 << std::endl;
    }
    board.make_move(move);
    if (board.game_state() == GameState::WON) {
        if (player.difficulty() == Difficulty::HUMAN) {
            print_message(board, "! ! !  V I C T O R Y  ! ! !"s);
        } else {
            print_message(board, "Y O U   L O S T"s);
        }
    } else if (board.game_state() == GameState::DRAW) {
        print_message(board, "The game is over. No one won."s);
    }
}

void play_game(Board board, Player player1, Player player2) {
    while (board.game_state() == GameState::RUNNING) {
        make_move(board, player1);
        if (board.game_state() != GameState::RUNNING) {
            return;
        }
        make_move(board, player2);
    }
}

// By taking the difficulty as int instead of inputting it in this function,
// we can use this in different functions where we handle invalid input differently
Difficulty set_difficulty(int value) {
    auto difficulty {Difficulty::MEDIUM};
    std::cout << "Setting the difficulty to "s;
    if (value == 1) {
        difficulty = Difficulty::VERY_EASY;
        std::cout << "VERY EASY? You should try something harder!"s << std::endl;
    } else if (value == 2) {
        difficulty = Difficulty::EASY;
        std::cout << "EASY"s << std::endl;
    } else if (value >= 3) {
        difficulty = Difficulty::MEDIUM;
        std::cout << "MEDIUM"s << std::endl;
    } else {
        difficulty = Difficulty::HUMAN;
        std::cout << "Human"s << std::endl;
    }
    return difficulty;
}

void input_board_side_length(int &width, int &height, int max_value) {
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
    std::cout << "Please enter the difficulty level (between 1 and 3) or another value "s
              << "to go to all settings:"s << std::endl;
    std::cin >> input;
    if (input < 0 || input > 3) {
        settings = change_settings();
    } else {
        settings.player2_difficulty = set_difficulty(input);
    }
    auto board {Board {settings.board_width, settings.board_height, settings.winning_run_length}};
    auto player1 {Player {settings.player1_difficulty, settings.player1_symbol}};
    auto player2 {Player {settings.player2_difficulty, other_player(settings.player1_symbol)}};
    play_game(board, player1, player2);
    return 0;
}
