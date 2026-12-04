#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include "../helperfunc/readInput.h"

using std::vector;using std::string;

int bigThree(vector<int> a) {
    int sum = 0;
    for (int i = 1; i < 4; i++)
    {
        int max = 0;
        for (int j = 1; j < a.size(); j++) {
            if (a[max] < a[j]) {
                max = j;
            }
        }
        sum += a[max];
        a[max] = 0;
    }
    return sum;
}

int main(){
    std::ifstream file("day1.txt");
    vector<string> input = readByLines(file);
    vector<int> calories (1);
    
    for (string line : input) {
        if (line == "") {
            calories.push_back(0);
        }
        else {
            std::istringstream stream(line);
            int t;
            stream >> t;
            calories.back() += t;
        }
    }
    int max = 0;
    for (int i = 1; i < calories.size(); i++)
    {
        if (calories[max] < calories[i]) {
            max = i;
        }
    }
    std::cout << "Part 1: " << calories[max] << "\n";
    std::cout << "Part 2: " << bigThree(calories) << "\n";
    return 0;
}