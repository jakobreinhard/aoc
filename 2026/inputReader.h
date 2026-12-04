#pragma once

#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <sstream>

template<typename T>
std::vector<T> readInput(const std::string& filePath){
    std::ifstream file(filePath);

    if(!file.is_open()){
        throw std::runtime_error("Input lesen fehlgeschlagen.");
    }

    std::vector<T> lines;
    std::string line;
    while (std::getline(file, line))
    {
        if constexpr (std::is_same_v<T, std::string>) {
            lines.push_back(line);
        }
        else if constexpr (std::is_same_v<T, int>) {
            lines.push_back(std::stoi(line));
        }
        else if constexpr (std::is_same_v<T, std::vector<int>>) {
            std::istringstream stream(line);
            std::vector<int> row;
            int value;

            while (stream >> value) {
                row.push_back(value);
            }

            lines.push_back(row);
        }
        else {
            static_assert(std::is_same_v<T, std::string>, "Unsupported data type.");
        }
    }

    return lines;
}