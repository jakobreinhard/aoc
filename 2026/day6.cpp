#include "inputReader.h"
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <array>

std::unordered_map<int, std::vector<int>> refineInput(const std::vector<std::string>& inputs){
    std::unordered_map<int, std::vector<int>> connections;
    for (std::string s : inputs){
        std::stringstream ss(s);
        std::string temp;
        getline(ss, s, '-');
        int j = std::stoi(s);
        connections.try_emplace(j);
        while(getline(ss, s, ',')){
            int i = std::stoi(s);
            connections.try_emplace(i);
            connections[i].push_back(j);
            connections[j].push_back(i);
        }
    }

    return connections;
}

std::unordered_map<int, int> dijkstra(int src, std::unordered_map<int, std::vector<int>>& connections){ //nicht exakte dijkstra da LIFO
    std::unordered_map<int, int> distance;
    for (const auto& entry : connections) {
        distance.emplace(entry.first, 10000);
    }

    distance[src] = 0;
    std::vector<int> queue = {src};
    while(!queue.empty()){
        int u = queue.back();
        queue.pop_back();
        for(int neighbor : connections[u]){
            if(distance[u] + 1 < distance[neighbor]){
                distance[neighbor] = distance[u]+1;
                queue.push_back(neighbor);
            }
        }
    }

    return distance;
}

void part1(const std::vector<std::string>& wires){
    std::unordered_map<int, std::vector<int>> connections = refineInput(wires);

    int neededDist = std::sqrt(connections.size())-1;
    std::unordered_set<int> ids;
    for (const auto& entry : connections) {
        ids.emplace(entry.first);
    }
    for (const auto& [key, values] : connections) {
        if (values.size() == 2){
            std::unordered_map<int, int> dist = dijkstra(key, connections);
            std::unordered_set<int> temp;
            for(const auto& [a, b] : dist){
                if (b == neededDist && ids.contains(a)){
                    temp.emplace(a);
                }
            }
            ids.swap(temp);
            temp.clear();
        }
    }

    for (int x : ids) {
        std::cout << x << std::endl;
    }
}

void part2(const std::vector<std::string>& wires){ 
    std::unordered_map<int, std::vector<int>> connections = refineInput(wires);

    int neededId = 2026;
    std::vector<int> distToId = {0,0,0,0};
    for (int i = 1; i < 4; i++) {
        std::unordered_map<int, int> dist = dijkstra(i, connections);
        distToId[i] = dist[neededId];           
    }
    int x1 = 47, x2 = 29, x3 = 56;  
    int y1 = 30, y2 = 59, y3 = 35;
    int d1 = distToId[1];
    int d2 = distToId[2];
    int d3 = distToId[3];

    for (int x = x1 - d1; x <= x1 + d1; ++x) {  //geschummelt und Triliteration für Manhattan-Distanz gegoogelt (Lösung ist halt nicht eindeutig)
        int dy = d1 - std::abs(x - x1);
        for (int y : {y1 + dy, y1 - dy}) {
            if (std::abs(x - x2) + std::abs(y - y2) == d2 &&
                std::abs(x - x3) + std::abs(y - y3) == d3) {

                std::cout << "(" << x << ", " << y << ")\n";
            }
            if (dy == 0) break;
        }
    }
}


//Ab hier KI !!!!!!!! Es werden alle Orientierungen anhand von ID 1,2 und 3 ausprobiert und dann Koordinaten von 2 Ecken aus berechnet
#include <queue>
using Graph = std::unordered_map<int, std::vector<int>>;
using Distances = std::unordered_map<int, int>;
using Point = std::pair<int, int>;

Point getRelativeCoords(int id, Distances& distA,
                        Distances& distB, int L) {
    int dA = distA.at(id);
    int dB = distB.at(id);

    int x = (dA - dB + L) / 2;
    int y = dA - x;

    return {x, y};
}

Point getCoords(int neededId, Graph& connections) {

    // 1. Ecken finden
    std::vector<int> corners;

    for (const auto& [id, neighbours] : connections) {
        if (neighbours.size() == 2) {
            corners.push_back(id);
        }
    }

    if (corners.size() != 4)
        throw std::runtime_error("Invalid grid");

    // 2. Zwei benachbarte Ecken bestimmen
    int a = corners[0];
    auto distA = dijkstra(a, connections);

    int b = corners[1];

    for (int c : corners) {
        if (c != a && distA.at(c) < distA.at(b)) {
            b = c;
        }
    }

    auto distB = dijkstra(b, connections);
    int L = distA.at(b);

    // 3. Relative Koordinaten bestimmen
    Point p1 = getRelativeCoords(1, distA, distB, L);
    Point p2 = getRelativeCoords(2, distA, distB, L);
    Point p3 = getRelativeCoords(3, distA, distB, L);

    Point target = getRelativeCoords(neededId, distA, distB, L);

    // 4. Alle acht Orientierungen überprüfen
    for (bool swap : {false, true}) {
        for (int sx : {-1, 1}) {
            for (int sy : {-1, 1}) {

                auto transform = [&](Point p) -> Point {
                    if (swap)
                        std::swap(p.first, p.second);

                    return {sx * p.first, sy * p.second};
                };

                auto [x1, y1] = transform(p1);
                auto [x2, y2] = transform(p2);
                auto [x3, y3] = transform(p3);

                // Verschiebung bestimmen
                int dx = 47 - x1;
                int dy = 30 - y1;

                // Bekannte Koordinaten überprüfen
                if (x2 + dx != 29 || y2 + dy != 59)
                    continue;

                if (x3 + dx != 56 || y3 + dy != 35)
                    continue;

                auto [x, y] = transform(target);

                return {x + dx, y + dy};
            }
        }
    }

    throw std::runtime_error("No valid orientation");
}
void part2KI(const std::vector<std::string>& wires){ 
    std::unordered_map<int, std::vector<int>> connections = refineInput(wires);
    auto [x, y] = getCoords(2026, connections);

    std::cout << "(" << x << ", " << y << ")\n";
}



int main(){
    std::vector<std::string> input = readInput<std::string>("inputs/day_6.txt");

    part1(input);
    
    part2(input);

    return 0;
}