/*! \file initial_tictactoe.cpp
 * \brief implement the first tictactoe exercise in chapter 2.3
 */

#include <iostream>
#include <string>
using namespace std::literals;

class Board {
    // represent the board,
    // true means occupied
    // false means free
    bool upper_left_;
    bool upper_middle_;
    bool upper_right_;

    bool middle_left_;
    bool middle_middle_;
    bool middle_right_;

    bool lower_left_;
    bool lower_middle_;
    bool lower_right_;


    // helper function that gives reference to actually needed bool
    // only call it with valid numbers
    //
    // be careful what x and y really mean: x decides left/middle/right
    // y decides upper/middle/lower
    bool &get_bool(int x, int y) {
        if (x == 0) {
            if (y == 0)
                return upper_left_;
            else if (y == 1)
                return middle_left_;
            else
                return lower_left_;
        } else if (x == 1) {
            if (y == 0)
                return upper_middle_;
            else if (y == 1)
                return middle_middle_;
            else
                return lower_middle_;
        } else {
            if (y == 0)
                return upper_right_;
            else if (y == 1)
                return middle_right_;
            else
                return lower_right_;
        }
    }

public:
    Board() :
            upper_left_ {false}, upper_middle_ {false}, upper_right_ {false}, middle_left_ {false}, middle_middle_ {false},
            middle_right_ {false}, lower_left_ {false}, lower_middle_ {false}, lower_right_ {false} {}


    bool make_move(int x, int y) {
        // simple error handling;
        if (x < 0 || x > 2) return false;
        if (y < 0 || y > 2) return false;

        auto &field_value {get_bool(x, y)};

        if (field_value) return false;
        field_value = true;
        return true;
    }

    // use one long statement that returns true if (and only if) the game was won
    bool is_over() {

        // the comment below is that this code will not be automatically formatted...
        // clang-format off

            // check columns first
        return (upper_left_ && middle_left_ && lower_left_) ||
               (upper_middle_ && middle_middle_ && lower_middle_) ||
               (upper_right_ && middle_right_ && lower_right_) ||
            // then check rows
               (upper_left_ && upper_middle_ && upper_right_) ||
               (middle_left_ && middle_middle_ && middle_right_) ||
               (lower_left_ && lower_middle_ && lower_right_) ||
            // and now diagonally
               (upper_left_ && middle_middle_ && lower_right_) ||
               (upper_right_ && middle_middle_ && lower_left_);

        // clang-format on
    }

    // yes you can write private and public as often as you want
private:
    // helper function for a boolean
    void print_bool(bool value) {
        if (value)
            std::cout << "x"s;
        else
            std::cout << " "s;
    }

public:
    void print_board() {
        print_bool(upper_left_);
        print_bool(upper_middle_);
        print_bool(upper_right_);
        std::cout << std::endl;

        print_bool(middle_left_);
        print_bool(middle_middle_);
        print_bool(middle_right_);
        std::cout << std::endl;

        print_bool(lower_left_);
        print_bool(lower_middle_);
        print_bool(lower_right_);
        std::cout << std::endl;
    }
};


int main() {
    Board b;

    while (!b.is_over()) {
        std::cout << "current board"s << std::endl;
        b.print_board();

        std::cout << "set x and y coordinate for your move"s << std::endl;
        auto x {0};
        auto y {0};
        std::cin >> x >> y;

        // repeat if invalid move
        while (!b.make_move(x, y)) {
            std::cout << "this move was invalid, try again"s << std::endl;
            // read in again
            std::cin >> x >> y;
        }
    }

    std::cout << "the game has finished, so you won (against yourself...)"s << std::endl;
    std::cout << "final board result:"s << std::endl;
    b.print_board();

    return 0;
}