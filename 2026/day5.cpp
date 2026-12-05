#include "inputReader.h"
#include <iostream>
#include <unordered_map>  
#include <sstream>
#include <unordered_set>

std::vector<std::pair<int,int>> refineInput(std::string inputs){ //geht bestimmt effizienter die Instructions aufzubereiten
    std::vector<std::string> temp;
    std::stringstream ss(inputs);
    std::string s;
    getline(ss, s, '[');
    while(getline(ss, s, '[')){
        s.erase(s.find(']'));
        temp.push_back(s);
    }

    std::vector<std::pair<int,int>> instructions;
    for(std::string& s : temp){
        if (s[0] == '*'){
            instructions.push_back(std::pair {1,s[1]-'0'});
        }
        else if (s[0] == '/'){
            instructions.push_back(std::pair {2,s[1]-'0'});
        }
        else if (s[0] == 'b'){
            instructions.push_back(std::pair {3,0});
        }
        else if (s[0] == 'o'){
            instructions.push_back(std::pair {4,0});
        }
        else if (s[1] == '-'){
            instructions.push_back(std::pair {5,10*(s[0]-'0')+(s[3]-'0')});
        }
        else {
            instructions.push_back(std::pair {0,s[0]-'0'});
        }
    }
    
    return instructions;
}

int actInstruction (std::pair<int,int> instruction, int curr){
    if (instruction.first == 0){
        if (curr == 0){
            return instruction.second;
        }
        return 10*curr + instruction.second;
    }
    if (instruction.first == 1){
        return curr * instruction.second;
    }
    if (instruction.first == 2){
        return curr / instruction.second;
    }
    if (instruction.first == 3){
        return curr / 10;
    }
    if (instruction.first == 4){
        int result = 0, digit = 1;
        while(curr > 0){
            result += (curr % 8) * digit;
            curr /= 8;
            digit *= 10;
        }
        return result;
    }
    if (instruction.first == 5){
        int result = 0, digit = 1;
        do {
            int remainder = curr % 10;
            result += (remainder == (instruction.second/10) ? (instruction.second %10) : remainder) * digit;
            curr /= 10;
            digit *= 10;
        } while (curr > 0);
        return result;
    }
    return 0;
}

void part1(const std::vector<std::string>& buttons){
    std::vector<std::pair<int,int>> instructions = refineInput(buttons[0]);
    std::unordered_set<int> reached = {0};
    std::vector<int> thisRound = {0};
    std::vector<int> nextRound;
    for (int j = 0; j < 3; j++){
        for (int i : thisRound){
            for (std::pair<int,int> order : instructions){
                int temp = actInstruction(order,i);
                if (!reached.contains(temp)){
                    reached.emplace(temp);
                    nextRound.push_back(temp);
                }
            }
        }
        thisRound = nextRound;
        nextRound.clear();
    }

    int result = 0;
    for(int i : reached){
        result += i;
    }
    std::cout << result << std::endl;
}

void part2(const std::vector<std::string>& buttons){ 
    std::vector<std::pair<int,int>> instructions = refineInput(buttons[0]);
    std::unordered_set<int> reached = {0};
    std::vector<int> thisRound = {0};
    std::vector<int> nextRound;
    while (!thisRound.empty()){
        for (int i : thisRound){
            for (std::pair<int,int> order : instructions){
                int temp = actInstruction(order,i);
                if (!reached.contains(temp) && temp < 10000){
                    reached.emplace(temp);
                    nextRound.push_back(temp);
                }
            }
        }
        thisRound = nextRound;
        nextRound.clear();
    }

    int result = 0;
    for(int i : reached){
        result += i;
    }
    std::cout << result << std::endl;
}

int main(){
    std::vector<std::string> input = readInput<std::string>("inputs/day_5.txt");

    part1(input);
    
    part2(input);

    return 0;
}