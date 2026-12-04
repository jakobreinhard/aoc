#include "inputReader.h"
#include <fstream>
#include <stdexcept>

std::vector<std::string> readInput(const std::string& filePath){
    std::ifstream file(filePath);

    if(!file.is_open()){
        throw std::runtime_error("Input lesen fehlgeschlagen.");
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)){
        lines.push_back(line);
    }

    return lines;
}