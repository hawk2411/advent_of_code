#include <fstream>
#include <iostream>
#include <string>
#include <trim_functions.h>
#include <vector>

std::vector<std::string> test_data;


int main() {

  const std::string input_file = "./test_data.txt";
  std::ifstream input_data(input_file);
  if (!input_data.is_open()) {
    std::cerr << "cannot find file " << input_file << std::endl;
    return 1;
  }
  unsigned long sum = 0;

  std::string text_line;

  while (std::getline(input_data, text_line)) {
    string_trimmer::trim(text_line);

    if (text_line.empty()) {
      break;
    }
    test_data.push_back(text_line);
  }

  input_data.close();
  for (const auto &data : test_data) {
    bool found = false;
  }

  std::cout << "Solution: " << sum << std::endl;
  return 0;
}
