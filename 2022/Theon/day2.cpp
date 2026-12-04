#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <tuple>
#include "helperfunc/readInput.h"

using std::vector; using std::string;

int main() {
    std::ifstream file("day2.txt");
    vector<string> input = readByLines(file);
    vector<std::tuple<int, int>> rounds;

    for (string line : input) {
        rounds.push_back(std::make_tuple(int(line[0]) - int('A'), int(line[2]) - int('X')));
    }

    int points = 0;
    for (int i = 0; i < rounds.size(); i++)
    {
        points += std::get<1>(rounds[i]) + 1;
        points += ((std::get<1>(rounds[i]) - std::get<0>(rounds[i]) + 4) % 3) * 3;
    }
    std::cout << "Part 1: " << points << "\n";

    int points2 = 0;
    for (int i = 0; i < rounds.size(); i++)
    {
        points2 += (std::get<0>(rounds[i]) + std::get<1>(rounds[i]) + 2) % 3 + 1;
        points2 += std::get<1>(rounds[i]) * 3;
    }
    std::cout << "Part 2: " << points2 << "\n";
}