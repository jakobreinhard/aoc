#include "inputReader.h"
#include <iostream>
#include <unordered_map>


void part1(const std::string& movement){
    const std::unordered_map<char, int> mapping = {
        {'r', 1},
        {'o', 2},
        {'y', 3},
        {'g', 4},
        {'b', 5},
        {'v', 6}
    };

    std::vector<int> mappedMovement;
    for (char c : movement){
        mappedMovement.push_back(mapping.at(c));
    }

    int steps = 0;
    int currentColor = 1;
    for (int i : mappedMovement){
        if (i > currentColor){      //noch effizienter nur im 2. Fall noch 6 dazuaddieren, sonst beides gleich
            steps += i - currentColor;
        }
        else {
            steps += (6 + i - currentColor);
        }
        currentColor = i;
    }
    
    std::cout << steps << std::endl;
}

void part2(const std::string& movement){
    const std::unordered_map<char, int> mapping = {     //für modulo hier Farbwahl eins verschoben
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    std::vector<int> mappedMovement;
    for (char c : movement){
        mappedMovement.push_back(mapping.at(c));
    }

    std::unordered_map<int, int> frequencies;

    for (int color : mappedMovement)
    {
        frequencies[color]++;
    }

    int steps = 0;
    int currentColor = 0;
    while (!frequencies.empty()) {
        steps += frequencies[currentColor] * 6;
        frequencies.erase(currentColor);

        int maxStep = 5;
        while (frequencies.find((currentColor + maxStep) % 6) == frequencies.end() && maxStep > 0) {
            maxStep--;
        }
        steps += maxStep;
        currentColor = (currentColor + maxStep) % 6;
        if(maxStep > 0){
            frequencies[currentColor]--;
        }
    }    
    
    std::cout << steps << std::endl;
}

int main(){
    std::vector<std::string> input = readInput<std::string>("inputs/day_2.txt");

    part1(input[0]);
    
    part2(input[0]);

    return 0;
}