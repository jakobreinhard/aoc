#include "inputReader.h"
#include <iostream>
#include <map>  

//anstatt die Werte händisch zu finden, besser map zurück als Vektor formatieren und diesen sortieren

void part1(const std::vector<std::string>& trees){
    std::vector<std::vector<bool>> treePos(trees.size(), std::vector<bool>(trees[0].size(), false));

    for (int i = 0; i < trees.size(); i++){
        for(int j = 0; j < trees[0].size(); j++){
            if (trees[i][j] == '#'){
                treePos[i][j] = true;
            }
        }
    }

    int counter = 0;
    for (int i = 0; i < trees.size()-1; i++){
        for(int j = 0; j < trees[0].size()-1; j++){
            if (treePos[i][j]){
                for (int i_inner = 1; i_inner < std::min(trees.size()-i, trees[0].size()-j); i_inner++){
                    if (treePos[i+i_inner][j] && treePos[i][j+i_inner] && treePos[i+i_inner][j+i_inner]){
                                counter++;
                    }
                }
            }
        }
    }
    
    std::cout << counter << std::endl;
}

void part2(const std::vector<std::string>& trees){
    std::vector<std::vector<bool>> treePos(trees.size(), std::vector<bool>(trees[0].size(), false));

    for (int i = 0; i < trees.size(); i++){
        for(int j = 0; j < trees[0].size(); j++){
            if (trees[i][j] == '#'){
                treePos[i][j] = true;
            }
        }
    }

    int counter = 0;
    for (int i = 0; i < trees.size()-1; i++){
        for(int j = 0; j < trees[0].size()-1; j++){
            if (treePos[i][j]){
                for (int i_inner = 1; i_inner < std::min(trees.size()-i, trees[0].size()-j); i_inner++){
                    for (int j_inner = 0; j_inner <= std::min(static_cast<int>(trees.size())-i-i_inner-1, j); j_inner++){
                        if (treePos[i+i_inner][j-j_inner] && treePos[i+j_inner][j+i_inner] && treePos[i+i_inner+j_inner][j+i_inner-j_inner]){
                                    counter++;
                        }
                    }
                }
            }
        }
    }
    
    std::cout << counter << std::endl;
}

int main(){
    std::vector<std::string> input = readInput<std::string>("inputs/day_3.txt");

    part1(input);
    
    part2(input);

    return 0;
}