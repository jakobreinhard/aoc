#include "inputReader.h"
#include <iostream>
#include <map>  

//anstatt die Werte händisch zu finden, besser map zurück als Vektor formatieren und diesen sortieren

void part1(const std::vector<int>& ids){
    std::map<int,int> occurrences;

    for(int i : ids){
        if(occurrences.contains(i)){
            occurrences[i]++;
        }
        else {
            occurrences.emplace(i,0);
        }
    }

    //print_map("", occurrences);
    std::pair<int, int> p1{0, 0}, p2{0, 0}, p3{0, 0};
    
    for(const auto& [key, value] : occurrences){
        if (value > p3.second){
            if(value > p2.second){
                if(value > p1.second){
                    p3 = p2;
                    p2 = p1;
                    p1 = {key, value};
                }
                else {
                    p3 = p2;
                    p2 = {key, value};
                }
            }
            else {
                p3 = {key, value};
            }
        }
    }
    
    std::cout << p1.first * p2.first * p3.first << std::endl;
}

void part2(const std::vector<int>& ids){
    std::map<int,int> occurrences;

    for(int i : ids){
        if(occurrences.contains(i)){
            occurrences[i]++;
        }
        else {
            occurrences.emplace(i,0);
        }
    }

    std::pair<int, int> p1{0, 10000}, p2{0, 10000}, p3{0, 10000};
    
    for(const auto& [key, value] : occurrences){
        if (value < p3.second){
            if(value < p2.second){
                if(value < p1.second){
                    p3 = p2;
                    p2 = p1;
                    p1 = {key, value};
                }
                else {
                    p3 = p2;
                    p2 = {key, value};
                }
            }
            else {
                p3 = {key, value};
            }
        }
    }
    
    std::cout << p1.first * p2.first * p3.first << std::endl;
}

int main(){
    std::vector<int> ids = readInput<int>("inputs/day_1.txt");

    part1(ids);
    
    part2(ids);

    return 0;
}