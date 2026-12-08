#include "inputReader.h"
#include <iostream>
#include <bits/stdc++.h>
#include <math.h>


void part1(const std::vector<std::string>& input){
    auto pos = input[0].find(' ');
    std::string seed = input[0].substr(pos+1);
    pos = input[1].find(": ");
    int pwStart = std::stoi(input[1].substr(pos+2));
    pos = input[2].find(": ");
    int pwLength = std::stoi(input[2].substr(pos+2));

    int counter = 1;
    while (seed.length() < pwStart +pwLength) {
        std::string extension = seed.substr(counter-1, counter);
        std::reverse(extension.begin(), extension.end());
        seed += extension;
        counter++;
    }

    std::string password = seed.substr(pwStart-1, pwLength);
    
    std::cout << password << std::endl;
}

int reverseLetter(long long pos, long long start){
    if (pos <= start){
        return pos;
    }
    long iter = ceil(-0.5 + std::sqrt(0.25+2*(pos-start)));
    long shift = pos - start - (iter * (iter-1))/2;
    return reverseLetter(2*iter-shift, start);
}

void part2(const std::vector<std::string>& input){ 
    auto pos = input[0].find(' ');
    std::string seed = input[0].substr(pos+1);
    pos = input[1].find(": ");
    long long pwStart = std::stoll(input[1].substr(pos+2));
    pwStart += 100000000000000;
    pos = input[2].find(": ");
    long long pwLength = std::stoi(input[2].substr(pos+2));

    std::string password;
    for (int i = 0; i < pwLength; i++) {
        int pos = reverseLetter(i+pwStart, seed.length());
        password += seed[pos-1];
    }
    
    std::cout << password << std::endl;
}

int main(){
    std::vector<std::string> input = readInput<std::string>("inputs/day_8.txt");

    part1(input);
    
    part2(input);

    return 0;
}