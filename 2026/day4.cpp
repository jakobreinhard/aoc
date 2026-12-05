#include "inputReader.h"
#include <iostream>
#include <unordered_map>  

//anstatt die Werte händisch zu finden, besser map zurück als Vektor formatieren und diesen sortieren

void part1(const std::vector<std::string>& barcodes){
    
    int totalInstructions = 0;

    for (const std::string& code : barcodes){
        int instructions = 0;
        bool doable = false;

        while(!doable){
            instructions++;
            doable = true;
            std::string knownLetters (instructions, '?');

            for (int i = 0; i < code.size() && doable; i++){
                if (code[i] != '?'){
                    int position = i % instructions;
                    if (knownLetters[position] == '?'){
                        knownLetters[position] = code[i];
                    }
                    else {
                        doable = (knownLetters[position] == code[i]);
                    }
                }
            }
        }

        totalInstructions += instructions;
    }

    std::cout << totalInstructions << std::endl;
}

void part2(const std::vector<std::string>& barcodes){ 
    std::string bigBarcode;
    for (const std::string& code : barcodes){
        bigBarcode += code;
    }

    int instructions = 0;
    bool doable = false;

    while(!doable){
        instructions++;
        doable = true;
        std::string knownLetters (instructions, '?');

        for (int i = 0; i < bigBarcode.size() && doable; i++){ //hier könnte man stark optimieren, indem man nur über nicht ? iteriert
            if (bigBarcode[i] != '?'){
                int position = i % instructions;
                if (knownLetters[position] == '?'){
                    knownLetters[position] = bigBarcode[i];
                }
                else {
                    doable = (knownLetters[position] == bigBarcode[i]);
                }
            }
        }
    }

    std::cout << instructions << std::endl;
}

int main(){
    std::vector<std::string> input = readInput<std::string>("inputs/day_4.txt");

    part1(input);
    
    part2(input);

    return 0;
}