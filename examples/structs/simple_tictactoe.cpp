/*! \file simple_tictactoe.cpp
 * \brief A simple game of Tic-Tac-Toe, played against an opponent that moves randomly.
 */

// The usual includes. Don't forget them.
#include <iostream>
#include <vector>
#include <random>
#include <string>
using namespace std::literals;


// A Field can have these three states.
// The last two values identify players.
enum class FieldState { EMPTY, O, X };

// The position of a field is given by its row and column number.
struct Position {
    int row;
    int column;
};

// A move is defined through the player and the field position.
struct Move {
    Position pos;
    FieldState player;
};


// A newly created Board is RUNNING.
// After every move, it might change its state to DRAW or WON.
// Note that WON means that one of the players won, not necessarily the human.
enum class GameState { RUNNING, DRAW, WON };


// This is the largest and most important class in our program.
// It has a private 2-dimensional std::vector of fields;
// the only way to change anything in this std::vector from the outside is through
// the public change_state method.
class Board {
    // std::vector's indices start at 0, which is why we use 0 based indices everywhere.
    // We convert them to 1 based indices in the input and output functions.
    std::vector<std::vector<FieldState>> fields_;

    // Can be read, but not changed from the outside.
    GameState state_;

    // We have a const and a non-const version. The const version returns by value,
    // thereby creating a copy. The non-const version returns a reference, which would
    // allow the caller to change a field state, so it can't be const.
    FieldState field_at(Position pos) const { return fields_.at(pos.row).at(pos.column); }
    FieldState &field_at(Position pos) { return fields_.at(pos.row).at(pos.column); }

    // This method exists only to make the game_won_at method slightly less redundant
    void update_win_var(Position pos, FieldState player, bool &maybe_won) const {
        maybe_won = maybe_won && field_at(pos) == player;
    }

    // This is a pretty short way to define this method, but it's no problem
    // if your method is larger - readability is important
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

    // Iff it's not possible to make another move, the game is a draw.
    bool game_drawed() const { return valid_moves(FieldState::O).empty(); }

public:
    // Constructor of our Board class. The defaulted sidelength parameter
    // would allow us to create Boards of different sizes; we do so in the extended solution.
    Board(int sidelength = 3) : fields_(sidelength, std::vector(sidelength, FieldState::EMPTY)),
            state_ {GameState::RUNNING} {}

    // The state can be read, but not changed through this method
    GameState state() const {
        return state_;
    }

    // If we want to change the size later on, this saves us a lot of trouble.
    int sidelength() const { return fields_.size(); }

    bool is_valid_position(Position pos) const {
        return pos.row >= 0 && pos.row < sidelength() && pos.column >= 0 && pos.column < sidelength();
    }

    bool is_empty(Position pos) const {
        return is_valid_position(pos) && field_at(pos) == FieldState::EMPTY;
    }

    bool is_move_valid(Move move) const { return is_empty(move.pos); }

    // This function, together with is_move_valid, game_drawed and game_won_at,
    // describes the rules of our game.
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

    // This is the only public method that is not const.
    // It calls the non-const field_at method, which allows it to change the field state.
    bool make_move(Move move) {
        if (!is_move_valid(move)) {
            return false;
        }
        field_at(move.pos) = move.player;
        // make sure to count a game as won even there are no possible moves anymore
        if (game_won_at(move.pos)) {
            state_ = GameState::WON;
        } else if (game_drawed()){
            state_ = GameState::DRAW;
        }
        return true;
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

// This is an "AI" that can in theory play almost any deterministic turned-based game.
// However, in this simple solution, it only makes random moves.
class ComputerPlayer {
    std::mt19937 random_engine_;
    // The symbol of this computer player. const because we never change it.
    const FieldState player_;

public:
    // In the constructor, we initialize our random engine with a truly random number,
    // so games will actually play out differently.
    // By initializing the random engine with a fixed values instead, you can make it
    // always play the same moves - this is great for debugging
    ComputerPlayer(FieldState player = FieldState::X) :
            random_engine_ {std::random_device {}()}, player_ {player} {}

    // Return a random possible move.
    // Because the size method returns an unsigned type, we have to cast it to int
    // before we can use it.
    Move next_move(Board board) {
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


Move input_move(Board board, FieldState human_symbol) {
    while (true) {
        auto move {Move {input_position(), human_symbol}};
        if (board.is_move_valid(move)) {
            return move;
        } else {
            std::cout << "Invalid move, please try again!" << std::endl;
        }
    }
}

void print_draw_message(Board board) {
    board.print();
    std::cout << " The game is over. No one won."s << std::endl << std::endl;
}


void play_game(Board board, ComputerPlayer opponent, FieldState human_symbol) {
    while (board.state() == GameState::RUNNING) {
        board.print();

        board.make_move(input_move(board, human_symbol));
        if (board.state() == GameState::WON) {
            board.print();
            std::cout << " ! ! !  V I C T O R Y  ! ! !"s << std::endl << std::endl;
            return;
        } else if (board.state() == GameState::DRAW) {
            print_draw_message(board);
            return;
        }

        board.make_move(opponent.next_move(board));
        if (board.state() == GameState::WON) {
            board.print();
            std::cout << " Y O U   L O S T"s << std::endl << std::endl;
            return;
        }
    }
    print_draw_message(board);
}

// In the additional exercise, you can add many more capabilities
// such as choosing the difficulty of the opponent and
// deciding who makes the first move.
int main() {
    auto board {Board {}};
    auto computer {ComputerPlayer {FieldState::O}};
    play_game(board, computer, FieldState::X);
    return 0;
}
