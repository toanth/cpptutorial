#include <vector>
#include <random>
#include <iostream>
#include <string>
#include <queue>
#include <stack>
using namespace std;

enum class Field { EMPTY, OBSTACLE, EXPLORING};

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
            }
        }
        std::cout << std::endl;
    }
}

bool path_between_bfs(Board board, Coordinates start, Coordinates dest) {
    auto directions {std:vector {Direction::WEST, Direction::SOUTH,
            Direction::EAST, Direction::NORTH}};
    auto queue {std::queue<Coordinates> {}};
    queue.push(start);
    while(!queue.empty()) {
        auto current {queue.front()};
        queue.pop();
        if (board.field_at(current) != Field::EMPTY) { continue; }
        board.field_at(current) = Field::EXPLORING;
        auto input {""s};
        std::cout << "Enter something to show the next move"s << std::endl;
        std::cin >> input;
        print_board(board, start, dest);
        if (current.row == dest.row && current.column == dest.column) {
            return true;
        }
        for (auto dir : directions) {
            queue.push(current.neighbor(dir));
        }
    }
    return false;
}

struct Entry {
    Coordinates predecessor;
    Coordinates pos;
};

auto dfs(Board board, Coordinates start, Coordinates dest) {
    auto predecessors {std::vector(board.height(), std::vector(board.width(), Coordinates {-1, -1}))};
    auto directions {std:vector {Direction::WEST, Direction::SOUTH,
            Direction::EAST, Direction::NORTH}};
    auto stack {std::stack<Entry> {}};
    stack.push(Entry {start, start});
    while(!stack.empty()) {
        auto current {stack.top()};
        stack.pop();
        if (board.field_at(current.pos) != Field::EMPTY) { continue; }

        board.field_at(current.pos) = Field::EXPLORING;
        predecessors.at(current.pos.row).at(current.pos.column) = current.predecessor;

        if (current.pos.row == dest.row && current.pos.column == dest.column) {
            return predecessors;
        }
        for (auto dir : directions) {
            stack.push(Entry {current.pos, current.pos.neighbor(dir)});
        }
    }
    return predecessors;
}

auto bfs(Board board, Coordinates start, Coordinates dest) {
    auto predecessors {std::vector(board.height(), std::vector(board.width(), Coordinates {-1, -1}))};
    auto directions {std:vector {Direction::NORTH, Direction::EAST,
            Direction::SOUTH, Direction::WEST}};
    auto queue {std::queue<Entry> {}};
    queue.push(Entry {start, start});
    while(!queue.empty()) {
        auto current {queue.front()};
        queue.pop();
        if (board.field_at(current.pos) != Field::EMPTY) { continue; }

        board.field_at(current.pos) = Field::EXPLORING;
        predecessors.at(current.pos.row).at(current.pos.column) = current.predecessor;

        if (current.pos.row == dest.row && current.pos.column == dest.column) {
            return predecessors;
        }
        for (auto dir : directions) {
            queue.push(Entry {current.pos, current.pos.neighbor(dir)});
        }
    }
    return predecessors;
}

int main() {
    auto board {Board {}};
    auto character {board.random_empty_field()};
    auto goal {board.random_empty_field()};
    print_board(board, character, goal);
    // path_between_bfs(board, character, goal)};

    // copy the board so we can print the final path
    auto board_copy{board};
    // copy the characters starting position
    auto start {character};

    auto path {bfs(board, goal, character)};
    if (path.at(character.row).at(character.column).row < 0) {
        std::cout << "It's not possible to reach the goal"s << std::endl;
    } else {
        while (!(character.row == goal.row && character.column == goal.column)) {
            auto input {""s};
            std::cout << "Enter something to show the next move"s << std::endl;
            std::cin >> input;
            character = path.at(character.row).at(character.column);
            print_board(board, character, goal);

            // remember this position
            board_copy.field_at(character) = Field::EXPLORING;
        }
    }

    std::cout << "the whole path is:" << std::endl;
    print_board(board_copy, start, goal);
    return 0;
}
