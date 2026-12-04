#include "readInput.h"

using std::string; using std::vector;

std::vector<string> readByLines(std::ifstream& ifs){
    std::vector<string> input;
    string s;
    while (std::getline(ifs, s)){
        input.push_back(s);
    };
    return input;
}