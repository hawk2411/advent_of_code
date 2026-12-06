#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <map>
#include <array>
#include <ranges>
#include <trim_functions.h>


struct direction_t  {
    int v_x{0};
    int v_y{0};
};

struct position_t {
    int x{0};
    int y{0};

    [[nodiscard]] bool is_valid(const int width, const int height) const {
        if (x < 0 || x >= width) {
            return false;
        }
        if (y < 0 || y >= height) {
            return false;
        }
        return true;
    };
    void move_to(const direction_t direction, const auto steps = 1) {
        x += direction.v_x*steps;
        y += direction.v_y*steps;
    }
};
struct forest_map_t {
    std::vector<std::string> _forest_map;
    int _width{0};
    int _height{0};

    explicit forest_map_t(const std::vector<std::string>& forest_map) :
    _forest_map(forest_map),
    _width (static_cast<int>(_forest_map[0].size())) ,
    _height (static_cast<int>(_forest_map.size())) {

    }
    [[nodiscard]] bool is_valid(position_t position) const {
        if (position.x < 0 || position.x >= _width) {
            return false;
        }
        if (position.y < 0 || position.y >= _height) {
            return false;
        }
        return true;
    }

    bool is_tree(position_t position) const {
        if (false == is_valid(position) ) {
            return false;
        }
        if (_forest_map[position.y][position.x] == '#') {
            return true;
        }
        return false;
    }

    [[nodiscard]] int count_steps_to_next_tree(position_t position, direction_t direction, int steps = 0) const {
        auto count_steps = steps;
        position.move_to(direction, count_steps);
        do {
            count_steps++;
            position.move_to(direction, 1);
        } while (false ==is_tree(position) && true == is_valid(position) );
        if (false == is_valid(position)) {
            return 0;
        }
        return count_steps;
    }
    [[nodiscard]] bool is_there_tree(position_t position, direction_t direction, const int steps) const {
        position.move_to(direction, steps);
        if (false == is_valid(position)) {
            return false;
        }
        return is_tree(position);
    }

    [[nodiscard]] std::pair<bool, int> is_square(position_t position, const int steps = 0) const {
        if (false == is_valid(position)) {
            return {false, 0};
        }
        if ( false == is_tree(position) ) {
            return {false, 0};
        }
        //upper left corner cannot be on right or bottom border
        if (false == position.is_valid(_width-1, _height-1)) {
            return {false,0};
        }
        constexpr direction_t direction {.v_x = 1,.v_y = 0};
        const auto distance = count_steps_to_next_tree(position, direction, steps);
        if ( distance != 0
            && is_there_tree(position, {.v_x = 1,.v_y = 1}, distance)
            && is_there_tree(position, {.v_x = 0,.v_y = 1}, distance)) {
                return {true, distance};
            }

        return {false, distance};
    }

};




int main() {
    std::vector<std::string> forest;

    const std::string input_file = "./input_data.txt";
    std::ifstream input_data(input_file);
    if(!input_data.is_open()) {
        std::cerr << "cannot find file " << input_file << std::endl;
        return 1;
    }

    std::string text_line;
    while(std::getline(input_data, text_line)) {
        string_trimmer::trim(text_line);
        if(text_line.empty()) {
            break;
        }
        forest.push_back(text_line);
    }
    input_data.close();

    forest_map_t forest_map(forest);

    auto count_squares = 0;
    for (auto y = 0; y < forest_map._height; ++y) {
        for (auto x = 0; x < forest_map._height; ++x) {
            auto is_square_result = forest_map.is_square({.x = x, .y = y});
            while (is_square_result.second > 0) {
                if (true == is_square_result.first) {
                    ++count_squares;
                }
                is_square_result = forest_map.is_square({.x = x, .y = y}, is_square_result.second);
            }
        }
    }


    std::cout << "Solution: " << count_squares << std::endl;
    return 0;
}


