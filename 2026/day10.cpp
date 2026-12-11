#include "inputReader.h"
#include <iostream>
#include <set>
#include <climits>
#include <array>
#include <algorithm>
#include <cstdint>
#include <unordered_set>
#include <bit>
#include <utility>
#include <functional>
#include <queue>


using Coordinate = std::pair<int,int>;
std::array<Coordinate,4> directions = {std::pair{-1,0},{0,1},{1,0},{0,-1}};
using uint128_t = __uint128_t;

int distanceToS(const std::vector<std::string>& map, Coordinate loc, int dist = 0, int dir = 0){
    const auto [y,x] = loc;
    if (map[y][x] == '#'){
        return INT_MAX;
    }
    if (map[y][x] == 'S'){
        return dist;
    }
    int min_dist = INT_MAX;
    for (int i = 0; i < 4; i++){
        if(i == dir){
            continue;
        }
        const auto [dy,dx] = directions[i];
        int temp = distanceToS(map, {y+dy,x+dx}, dist + 1, (i+2)%4);
        if (temp < min_dist){
            min_dist = temp;
        }
    }
    return min_dist;
}


void part1(const std::vector<std::string>& input){
    std::set<Coordinate> robots;

    long long result = 1;
    auto start = input.begin();
    while (start != input.end()) {
        int steps = 0;
        auto end = std::find(start, input.end(), "");
        std::vector<std::string> map(start, end);
        for (int y = 0; y < map.size(); ++y) {
            for (int x = 0; x < map[y].size(); ++x) {
                if (map[y][x] == '@') {
                    robots.emplace(Coordinate{y,x});
                }
            }
        }
        for (Coordinate robot : robots){
            steps += distanceToS(map, robot);
        }
        result *= steps;
        robots.clear();

        if (end == input.end())
            break;
        start = end + 1;
    }    

    std::cout << result << std::endl;
}




struct Hash128 {
    size_t operator()(uint128_t n) const noexcept {
        return std::hash<uint64_t>{}(uint64_t(n)) ^
              (std::hash<uint64_t>{}(uint64_t(n >> 64)) << 1);
    }
};

uint128_t encode(const std::vector<Coordinate>& coords,
                 int width, int bits) {

    uint128_t id = 0;

    for (const auto& [y, x] : coords)
        id = (id << bits) | (y * width + x);

    return id;
}

void part2(const std::vector<std::string>& input){ 
    long long result = 1;
    auto start = input.begin();
    int mapCounter = 1;
    while (start != input.end()) {
        int steps = 0;
        auto end = std::find(start, input.end(), "");
        std::vector<std::string> map(start, end);

        
        std::vector<Coordinate> robots, shelter;
        int width = map[0].size();
        int height = map.size();

        std::vector<std::array<int, 4>> next(width * height);
        int bits = std::bit_width(unsigned(width * height - 1));

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (map[y][x] == '@') {
                    robots.push_back(Coordinate{y,x});
                }
                else if (map[y][x] == 'S') {
                    shelter.push_back(Coordinate{y,x});
                }
            }
        }
        for (int y = 1; y < height - 1; ++y) {
            for (int x = 1; x < width - 1; ++x) {
                if (map[y][x] == '#') {
                    continue;
                }

                int pos = y * width + x;
                for (int d = 0; d < 4; ++d) {
                    auto [dy, dx] = directions[d];

                    next[pos][d] = map[y+dy][x+dx] == '#' ? pos : (y+dy)*width + x+dx;
                }
            }
        }

        uint128_t mask = (uint128_t{1} << bits) - 1;
        auto getNext = [&](uint128_t curr) {
            std::array<uint128_t, 4> states{};

            for (int i = 0; i < robots.size(); ++i) {
                int pos = int(curr & mask);
                curr >>= bits;

                for (int d = 0; d < 4; ++d) {
                    states[d] |= uint128_t(next[pos][d]) << (i * bits);
                }
            }

            return states;
        };

        std::unordered_set<uint128_t, Hash128> visited;
        uint128_t finalPos = encode(shelter,width,bits);
        std::queue<uint128_t> q, nextDist;
        int dist = 0;
        q.push(encode(robots,width,bits));
        visited.insert(encode(robots, width, bits));
        bool found = false;
        while(!found && !q.empty()){
            while(!q.empty()){
                uint128_t curr = q.front();
                q.pop();
                if(curr == finalPos){
                    result *= dist;
                    found = true;
                    break;
                }
                 for (auto nextState : getNext(curr)) {
                    if (visited.insert(nextState).second){
                        nextDist.push(nextState);
                    }
                }
            }
            q.swap(nextDist);
            nextDist = {};
            //std::cout << "Map " << mapCounter << " bei Distanz " << dist << " mit " << q.size() << " Elementen." << std::endl;
            dist++;
        }

        if (!found){
            std::cout << "Keine Lösung gefunden!" << std::endl;
        }

        if (end == input.end())
            break;
        start = end + 1;
        mapCounter++;
    }    

    std::cout << result << std::endl;
}

int main(){
    std::vector<std::string> input = readInput<std::string>("inputs/day_10.txt");

    part1(input);
    
    part2(input);

    return 0;
}