#include <vector>
#include <random>

enum class Field { EMPTY, OBSTACLE };

struct Coordinates {
    int row;
    int column;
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
            auto pos {get_empty_field()};
            fields_.at(pos.row).at(pos.column) = Field::OBSTACLE;
        }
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
    Coordinates random_empty_field() {
        // Implement this member function!
    }
};

void draw_board(const Board& board, Coordinates character, Coordinates goal) {
    // Implement this function!
}
