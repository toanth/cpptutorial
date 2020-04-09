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
    Board(int width_in_cells = 20, int height_in_cells = 7)
            : fields_ {std::vector (2*height_in_cells+1, std::vector(2*width_in_cells+1, Field::OBSTACLE))},
             rand_ {std::random_device {}()} {

        for (int row = 1; row < height(); row += 2) {
            for (int column = 1; column < width(); column += 2) {
                fields_.at(row).at(column) = Field::EMPTY;
            }
        }
        auto directions {std::vector {Direction::NORTH, Direction::EAST, Direction::SOUTH, Direction::WEST}};
        // remember all visited cells
        auto visited {std::vector(height_in_cells, std::vector(width_in_cells, false))};
        auto stack {std::stack<Coordinates> {}};
        stack.push(Coordinates {0, width_in_cells / 2});

        while (!stack.empty()) {
            auto current {stack.top()};
            visited.at(current.row).at(current.column) = true;

            std::vector<Coordinates> neighbors {};
            for (auto dir : directions) {
                auto next {current.neighbor(dir)};
                if (next.row < 0 || next.row >= height_in_cells
                        || next.column < 0 || next.column >= width_in_cells) {
                    continue;
                }
                if (!visited.at(next.row).at(next.column)) {
                    neighbors.push_back(current.neighbor(dir));
                }
            }

            if(neighbors.empty()) {
                stack.pop();
            } else {
                std::uniform_int_distribution<int> dir_dist {0, static_cast<int>(neighbors.size()) - 1};
                Coordinates next {neighbors.at(dir_dist(rand_))};
                fields_.at(current.row + next.row+1).at(current.column + next.column+1) = Field::EMPTY;
                stack.push(next);
            }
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


struct Entry {
    Coordinates predecessor;
    Coordinates pos;
};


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
        }
    }
    return 0;
}
