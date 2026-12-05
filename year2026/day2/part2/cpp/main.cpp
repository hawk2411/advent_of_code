#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <map>
#include <array>
#include <ranges>
#include <trim_functions.h>


static bool do_swap(std::string & program, int current_pos, char color) {
    for (auto i = current_pos+1; i < program.size(); ++i) {
        if (program[i] == color) {
            program[i] = program[current_pos];
            program[current_pos] = color;
            return true;
        }
    }
    return false;
}

static int resort_input(std::string & program, int position, const char color) {
    int i;
    for ( i = position; i < program.length(); ++i ) {
        if (program[i] == color) {
            continue;
        }
        if ( false == do_swap( program, i, color ) ) {
            return i;
        }
    }
    return i;
}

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
    for (constexpr std::array resorted_way  {'r', 'v', 'b', 'g', 'y', 'o'}; const auto color : resorted_way) {
        current_pos = resort_input( text_line, current_pos, color );
        if (current_pos >= text_line.size()) {
            break;
        }
    }

    std::cout << "Sorted program: " << text_line << std::endl;

    current_pos = 0;
    auto step_distance = 0;
    auto all_distance = 0;

    for (const auto& color : text_line) {
        constexpr std::array way  {'r', 'o', 'y', 'g', 'b','v'};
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
