#include <vector>
#include <random>
#include <iostream>
#include <string>
using namespace std;

enum class Field { EMPTY, OBSTACLE, EXPLORING, NOT_TAKEN};

enum class Direction {
    NORTH, EAST, SOUTH, WEST
};

struct Coordinates {
    int row;
    int column;

    Coordinates neighbor(Direction dir) const {
        switch(dir) {
        case Direction::NORTH: {
            return {row - 1, column};
        }
        case Direction::EAST: {
            return {row, column + 1};
        }
        case Direction::SOUTH: {
            return {row + 1, column};
        }
        default: { // GCC gives a warning if we use Direction::WEST instead of default here
            return {row, column - 1};
        }
        }
    }
};


class Board {
    std::vector<std::vector<Field>> fields_;
    std::mt19937 rand_;

public:
    Board(int width_ = 21, int height_ = 11)
            : fields_ {std::vector (height_, std::vector(width_, Field::EMPTY))},
             rand_ {std::random_device {}()} {
        for (auto& row : fields_) {
            row.at(0) = Field::OBSTACLE;
            row.at(width() - 1) = Field::OBSTACLE;
        }
        for (auto& field : fields_.at(0)) {
            field = Field::OBSTACLE;
        }
        for (auto& field : fields_.at(height() - 1)) {
            field = Field::OBSTACLE;
        }

        for (auto i {3}; i < height() - 3; i = i + 1) {
            fields_.at(i).at(width() / 2) = Field::OBSTACLE;
        }
        for (auto i {3}; i < width() - 3; i = i + 1) {
            fields_.at(height() / 2).at(i) = Field::OBSTACLE;
        }
        for (auto i {0}; i < 10; ++i) {
            auto pos {random_empty_field()};
            fields_.at(pos.row).at(pos.column) = Field::OBSTACLE;
        }
    }

    Coordinates random_empty_field() {
        auto row_dist {std::uniform_int_distribution {1, height() - 2}};
        auto column_dist {std::uniform_int_distribution {1, width() - 2}};
        auto point {Coordinates {}};
        do {
            point.row = row_dist(rand_);
            point.column = column_dist(rand_);
        } while (field_at(point) != Field::EMPTY);
        return point;
    }

    int width() const {
        return fields_.at(0).size();
    }
    int height() const {
        return fields_.size();
    }

    Field field_at(Coordinates pos) const {
        return fields_.at(pos.row).at(pos.column);
    }
    Field& field_at(Coordinates pos) {
        return fields_.at(pos.row).at(pos.column);
    }
};


void print_board(Board board, Coordinates character, Coordinates goal) {
    for (auto row {0}; row < board.height(); row = row + 1) {
        for (auto column {0}; column < board.width(); column = column + 1) {
            if (character.row == row && character.column == column) {
                std::cout << "X"s;
                continue;
            } else if (goal.row == row && goal.column == column) {
                std::cout << "O"s;
                continue;
            }
            switch (board.field_at(Coordinates {row, column})) {
            case Field::EMPTY: {
                std::cout << " "s;
                break;
            }
            case Field::OBSTACLE: {
                std::cout << "#"s;
                break;
            }
            case Field::EXPLORING: {
                std::cout << "+"s;
                break;
            }
            case Field::NOT_TAKEN: {
                std::cout << "/"s;
                break;
            }
            }
        }
        std::cout << std::endl;
    }
}

bool next_move(Board& board, Coordinates character, Coordinates goal) {
    board.field_at(character) = Field::EXPLORING;
    auto input {""s};
    std::cout << "Enter something to show the next move"s << std::endl;
    std::cin >> input;
    print_board(board, character, goal);
    if (character.row == goal.row && character.column == goal.column) {
        return true;
    }
    auto directions {std::vector {Direction::NORTH, Direction::EAST, Direction::SOUTH, Direction::WEST}};
    for (auto dir : directions) {
        if (board.field_at(character.neighbor(dir)) == Field::EMPTY) {
            if (next_move(board, character.neighbor(dir), goal)) {
                return true;
            }
        }
    }
    board.field_at(character) = Field::NOT_TAKEN;
    return false;
}

bool dfs(Board& board, Coordinates character, Coordinates goal) {
    auto directions {std:vector {Direction::WEST, Direction::SOUTH, Direction::EAST, Direction::NORTH}};
    auto stack {std::vector {character}};
    while(!stack.empty()) {
        auto current {stack.back()};
        stack.pop_back();
        board.field_at(current) = Field::EXPLORING;
        auto input {""s};
        std::cout << "Enter something to show the next move"s << std::endl;
        std::cin >> input;
        print_board(board, character, goal);
        if (current.row == goal.row && current.column == goal.column) {
            return true;
        }
        for (auto dir : directions) {
            if (board.field_at(current.neighbor(dir)) == Field::EMPTY){
                stack.push_back(current.neighbor(dir));
            }
        }
    }
    return false;
}

int main() {
    auto board {Board {}};
    auto character {board.random_empty_field()};
    auto goal {board.random_empty_field()};
    print_board(board, character, goal);
    // auto success {next_move(board, character, goal)};
    auto success {dfs(board, character, goal)};
    print_board(board, character, goal);
    if (!success) {
        std::cout << "It's not possible to reach the goal"s << std::endl;
    }

    return 0;
}
