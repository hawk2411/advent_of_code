#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <map>
#include <array>
#include <ranges>
#include <trim_functions.h>

static void shift_ids_right(std::array<std::pair<int,int>,3>& sorted_ids, int position) {
    if ( position >= sorted_ids.size() || position < 0 ) {
        return;
    }
    auto cp = sorted_ids.at(position);
    for (auto pos = position+1; pos < sorted_ids.size(); ++pos) {
        if (cp.second > sorted_ids.at(pos).second) {
            shift_ids_right(sorted_ids, pos);
            sorted_ids[pos] = cp;
            break;
        }
    }
}

int main() {

    std::array sorted_ids = { std::pair{0,0}, std::pair{0,0}, std::pair{0,0}};

    const std::string input_file = "./input_data.txt";
    std::ifstream input_data(input_file);
    if(!input_data.is_open()) {
        std::cerr << "cannot find file " << input_file << std::endl;
        return 1;
    }
    long sum  = 0;

    std::map<int, int> ids;

    std::string text_line;
    while(std::getline(input_data, text_line)) {
        string_trimmer::trim(text_line);
        if(text_line.empty()) {
            break;
        }
        std::size_t pos{0};
        auto number = std::stoi(text_line, &pos);

        auto insert_result = ids.insert(std::make_pair(number, 1));
        if(!insert_result.second) {
            auto count = ids.at(number);
            ids[number] = ++count;
        }
    }

    for( const auto& [id, count] : ids)    {
        for (auto i = 0; i < sorted_ids.size(); ++i) {
            if (count > sorted_ids[i].second) {
                shift_ids_right(sorted_ids, i);
                sorted_ids[i] = std::pair(id, count);
                break;
            }
        }
    }
    auto product = 1;
    for (const auto &key: sorted_ids | std::views::keys) {
        product *= key;
    }

    std::cout << "Solution: " << product << std::endl;
    return 0;
}


