/*! \file better_tictactoe.cpp
* \brief A greatly improved version of simple_tictctoe.cpp, featuring a better opponent.
*/

#include <iostream>
#include <vector>
#include <random>
#include <string>
using namespace std::literals;

// We assume you have read and understood the simple solution,
// so we only explain new stuff in these comments.

enum class FieldState { EMPTY, O, X };

// A handy function that takes a symbol of a player and returns
// the symbol of another player.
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

    // later, we'll learn another way to write output functions.
    // All our indices start at 0, but we don't tell this to the user.
    std::string to_string() const {
        return "("s + std::to_string(row + 1) + ", "s + std::to_string(column + 1) + ")"s;
    }
};



struct Move {
    Position pos;
    FieldState player;
};


// Because we were careful not to use the "hard-coded" value of three (except for the constructor),
// we don't have to change any code in this class.
class Board {
    std::vector<std::vector<FieldState>> fields_;


    FieldState field_at(Position pos) const { return fields_.at(pos.row).at(pos.column); }
    FieldState &field_at(Position pos) { return fields_.at(pos.row).at(pos.column); }

    void update_win_var(Position pos, FieldState player, bool &maybe_won) const {
        maybe_won = maybe_won && field_at(pos) == player;
    }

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

    bool game_won_after(Move next_move) const {
        if (!is_move_valid(next_move)) { return false; }
        auto board_copy {Board {fields_}};
        board_copy.field_at(next_move.pos) = next_move.player;
        return board_copy.game_won_at(next_move.pos);
    }

    void print() const {
        auto i {0};
        std::cout << std::endl << std::endl;
        while (i < sidelength()) {
            std::cout << "  "s;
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
                if (j < sidelength() - 1) { std::cout << " | "s; }
                j = j + 1;
            }
            j = 0;
            std::cout << "   "s << i + 1 << std::endl << " "s;
            while (j < sidelength() * 4 - 1 && i < sidelength() - 1) {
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
        std::cout << std::endl << std::endl << std::endl;
    }
};

// An enum class is more readable than a simple int to represent the difficulty level.
enum class Difficulty { EASY, MEDIUM, HARD, INVINCIBLE };

class Opponent {
    std::mt19937 random_engine_;
    FieldState player_;
    Difficulty difficulty_;

    // This is essentially the same method as in the simple solution,
    // but by taking the moves as parameters, we use it in additional situations.
    Move make_random_move(Board board, std::vector<Move> moves) {
        int max_val {static_cast<int>(moves.size() - 1)};
        auto dist {std::uniform_int_distribution<int> {0, max_val}};
        return moves.at(dist(random_engine_));
    }

    // If we can win in this move, we do so. Else, we make a random move.
    Move find_winning_move(Board board, std::vector<Move> moves) {
        auto i {0};
        while (i < moves.size()) {
            if (board.game_won_after(moves.at(i))) { return moves.at(i); }
            i = i + 1;
        }
        return make_random_move(board, moves);
    }

    // If we can win in this move, we do so.
    // We simulate each possible move and test if the human player could win
    // by calling find_winning_move.
    // We store all moves that did not allow the human to win in a std::vector.
    // If there's any such move, we pick one at random.
    // Else, we pick random move from all possible moves, and the human player can win.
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

    // We declare the enum class inside Opponent because we don't use it outside of this class
    enum class Result { WIN, LOOSE, DRAW };

    // This function implements a simple (and slow) minimax algorithm:
    // For each move, we simulate the human player by analyzing all possible moves
    // and picking the one we like least.
    // To analyze a human move, we analyze all possible moves we can do in this situation
    // by analyzing all possible human moves, etc.
    Move make_best_move(Board board, std::vector<Move> moves) {
        auto i {0};
        auto winning_moves {std::vector<Move> {}};
        auto drawing_moves {std::vector<Move> {}};
        while (i < moves.size()) {
            if (board.game_won_after(moves.at(i))) { return moves.at(i); }
            auto new_board {board};
            new_board.change_state(moves.at(i));
            auto result_after_move {eval_min(new_board)};
            if (result_after_move == Result::WIN) {
                winning_moves.push_back(moves.at(i));
            } else if (result_after_move == Result::DRAW) {
                drawing_moves.push_back(moves.at(i));
            }
            i = i + 1;
        }
        if (!winning_moves.empty()) {
            std::cout << "Computer: You cannot avoid loosing! Better resign now."s << std::endl;
            return make_random_move(board, winning_moves);
        } else if (!drawing_moves.empty()) {
            return make_random_move(board, drawing_moves);
        } else {
            std::cout << "Computer: I cannot avoid loosing! This game is unfair."s << std::endl;
            return make_random_move(board, moves);
        }
    }

    // We simulate ourselves in a given position by analyzing all possible moves
    // and picking one that gives us the best outcome:
    // If we can win the game, we're happy and return.
    // We first assume that we are going to loose, but as soon as we find a drawing move,
    // that's our new best outcome. We have to keep looking because we might find a winning move.
    Result eval_max(Board board) const {
        auto best_res {Result::LOOSE};
        auto moves {board.valid_moves(player_)};
        auto i {0};
        while (i < moves.size()) {
            Board board_copy {board};
            if (board_copy.game_won_after(moves.at(i))) { return Result::WIN; }

            board_copy.change_state(moves.at(i));
            if (board_copy.game_drawed()) {
                best_res = Result::DRAW;
            } else {
                auto result_after_opponent {eval_min(board_copy)};
                if (result_after_opponent == Result::WIN) {
                    return Result::WIN;
                } else if (result_after_opponent == Result::DRAW) {
                    best_res = Result::DRAW;
                }
            }
            i = i + 1;
        }
        return best_res;
    }

    // We simulate the human player in a given position by analyzing all possible moves
    // and picking one that gives us the worst outcome.
    Result eval_min(Board board) const {
        auto worst_res {Result::WIN};
        auto moves {board.valid_moves(other_player(player_))};
        auto i {0};
        while (i < moves.size()) {
            Board board_copy {board};
            if (board_copy.game_won_after(moves.at(i))) { return Result::LOOSE; }

            board_copy.change_state(moves.at(i));
            if (board_copy.game_drawed()) {
                worst_res = Result::DRAW;
            } else {
                auto result_after_opponent {eval_max(board_copy)};
                if (result_after_opponent == Result::LOOSE) {
                    return Result::LOOSE;
                } else if (result_after_opponent == Result::DRAW) {
                    worst_res = Result::DRAW;
                }
            }
            i = i + 1;
        }
        return worst_res;
    }

public:
    Opponent(Difficulty difficulty, FieldState player = FieldState::X) :
            random_engine_ {std::random_device {}()}, player_ {player}, difficulty_ {difficulty} {}

    // The only public method (aside from the constructor);
    // we make a move according to some strategy defined though the difficulty level
    Move next_move(Board board) {
        std::vector<Move> possible_moves {board.valid_moves(player_)};
        if (difficulty_ == Difficulty::EASY) {
            return make_random_move(board, possible_moves);
        } else if (difficulty_ == Difficulty::MEDIUM) {
            return find_winning_move(board, possible_moves);
        } else if (difficulty_ == Difficulty::HARD) {
            return make_hard_move(board, possible_moves);
        } else {
            return make_best_move(board, possible_moves);
        }
    }
};



Position input_position() {
    std::cout << "Please enter the row and column numbers of your next move: " << std::endl;
    auto i {0};
    auto j {0};
    std::cin >> i >> j;
    return Position {i - 1, j - 1};
}


Move input_move(Board board, FieldState human_symbol) {
    while (true) {
        auto move {input_position(), human_symbol};
        if (board.is_move_valid(move)) {
            return move;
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
        std::cout << "Computer: I play "s << move.pos.to_string() << std::endl;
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
    } else if (value == 3) {
        difficulty = Difficulty::HARD;
        std::cout << "HARD"s << std::endl;
    } else if (value >= 4) {
        difficulty = Difficulty::INVINCIBLE;
        std::cout << " I N V I N C I B L E !"s << std::endl;
    } else {
        std::cout << "EASY? You should try something harder!"s << std::endl;
    }
    return difficulty;
}

int input_board_side_length(int max_value) {
    auto input {0};
    while (true) {
        std::cout << "Enter the side length of the board: (the side length "s;
        std::cout << "should not be greater than "s << max_value << ")"s << std::endl;
        std::cin >> input;
        if (input <= 1 || input > max_value) {
            std::cout << "That's not a good side length. Try again!"s << std::endl;
        } else {
            return input;
        }
    }
}

// A simple struct to keep all changeable settings in one place.
struct Settings {
    Difficulty difficulty;
    bool human_start;
    FieldState human_symbol;
    int board_side_length;
};

Settings change_settings() {
    auto new_settings {Settings {Difficulty::EASY, true, FieldState::X, 3}};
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
    if (new_settings.difficulty == Difficulty::INVINCIBLE) {
        std::cout << "The invincible opponent will take too long on a large board, "s;
        std::cout << "so you can only enter small side lengths." << std::endl;
        new_settings.board_side_length = input_board_side_length(3);
    } else {
        new_settings.board_side_length = input_board_side_length(9);
    }
    std::cout << std::endl << std::endl;
    return new_settings;
}

int main() {
    auto settings {Settings {Difficulty::MEDIUM, true, FieldState::X, 3}};
    auto input {0};
    std::cout << "Please enter the difficulty level (between 1 and 4) or another value "s
              << "to go to all settings:"s << std::endl;
    std::cin >> input;
    if (input < 1 || input > 4) {
        settings = change_settings();
    } else {
        settings.difficulty = set_difficulty(input);
    }
    auto board {Board {settings.board_side_length}};
    auto computer {Opponent {settings.difficulty, other_player(settings.human_symbol)}};
    if (!settings.human_start) {
        auto first_move {computer.next_move(board)};
        std::cout << "Computer: My first move is " << first_move.pos.to_string() << std::endl;
        board.change_state(first_move);
    }
    play_game(board, computer, settings.human_symbol);
    return 0;
}
