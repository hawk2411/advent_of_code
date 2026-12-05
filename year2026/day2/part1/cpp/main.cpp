#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <map>
#include <array>
#include <ranges>
#include <trim_functions.h>

constexpr std::array way  {'r', 'o', 'y', 'g', 'b','v'};

int main() {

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
        break;
    }
    input_data.close();

    auto current_pos = 0;
    auto step_distance = 0;
    auto all_distance = 0;

    for (const auto& color : text_line) {
        while (way[current_pos] != color || step_distance == 0)  {
            ++step_distance;
            ++current_pos;
            if (current_pos >= way.size()) {
                current_pos = 0;
            }
        }
        all_distance += step_distance;
        step_distance = 0;
    }
    std::cout << "Solution: " << all_distance << std::endl;
    return 0;
}


