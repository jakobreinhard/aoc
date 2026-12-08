#include "inputReader.h"
#include <iostream>
#include <variant>
#include <unordered_map>
#include <set>
#include <optional>

using Coordinate = std::pair<int,int>;
struct Offset {
    Coordinate delta;
    std::string reference;
};

struct Linear {
    std::string first;
    std::string second;
    bool midpoint;
};

using Relation = std::variant<Offset, Linear>;

Coordinate findCoordinate(const std::unordered_map<std::string,std::string>& unknown, std::unordered_map<std::string, Coordinate>& known, std::string location){
    if(known.contains(location)){
        return known[location];
    }

    std::string route = unknown.at(location);  
    Coordinate loc;
    
    if (route.find("at") != std::string::npos){
        route = route.substr(6);
        auto pos = route.find(',');
        loc = {std::stoi(route.substr(0,pos)), std::stoi(route.substr(pos+1))};
        known[location] = loc;
    }
    else if (route.find("from") != std::string::npos){
        route = route.substr(3);
        auto pos = route.find(" from ");
        auto pos2 = route.find(",");
        Coordinate relation = {std::stoi(route.substr(0,pos2)), std::stoi(route.substr(pos2+1,pos))};
        std::string relativeLoc = route.substr(pos+6);
        if (!known.contains(relativeLoc)){
            findCoordinate(unknown, known, relativeLoc);
        }
        loc = {known[relativeLoc].first+relation.first, known[relativeLoc].second+relation.second};
        known[location] = loc;
    }
    else if (route.find("between") != std::string::npos){
        route = route.substr(11);
        auto pos = route.find(" and ");
        std::string relLoc1 = route.substr(0,pos);
        std::string relLoc2 = route.substr(pos+5);
        if (!known.contains(relLoc1)){
            findCoordinate(unknown, known, relLoc1);
        }
        if (!known.contains(relLoc2)){
            findCoordinate(unknown, known, relLoc2);
        }
        loc = {(known[relLoc1].first+known[relLoc2].first)/2, (known[relLoc1].second+known[relLoc2].second)/2};
        known[location] = loc;
    }
    
    return loc;
}

void part1(const std::vector<std::string>& input){
    std::unordered_map<std::string, std::string> unknown;
    std::unordered_map<std::string, Coordinate> known;
    for (std::string s : input){
        auto pos = s.find(' ');
        unknown[s.substr(0, pos)] = s.substr(pos + 1);
    }

    Coordinate shovel = findCoordinate(unknown, known, "SHOVEL");
    
    std::cout << shovel.first << ", " << shovel.second << std::endl;
}

void part2(const std::vector<std::string>& input){  //Das hier ist als Lineares Gleichungssystem besser lösbar als meine Idee
    std::unordered_map<std::string, std::vector<Relation>> unknown;
    std::unordered_map<std::string, Coordinate> known;
    for (std::string s : input){
        auto pos = s.find(' ');
        std::string curr = s.substr(0, pos);
        s = s.substr(pos + 1);
        if (s.find("at") != std::string::npos){
            s = s.substr(6);
            auto pos = s.find(',');
            known[curr] = {std::stoi(s.substr(0,pos)), std::stoi(s.substr(pos+1))};
        }
        else if (s.find("from") != std::string::npos){
            s = s.substr(3);
            auto pos = s.find(" from ");
            auto pos2 = s.find(",");
            Coordinate relation = {std::stoi(s.substr(0,pos2)), std::stoi(s.substr(pos2+1,pos-pos2-1))};
            std::string relativeLoc = s.substr(pos+6);
            unknown[curr].push_back(Offset{relation, relativeLoc});
            unknown[relativeLoc].push_back(Offset{Coordinate{-relation.first, -relation.second},curr});
        }
        else if (s.find("between") != std::string::npos){
            s = s.substr(11);
            auto pos = s.find(" and ");
            std::string relLoc1 = s.substr(0,pos);
            std::string relLoc2 = s.substr(pos+5);
            unknown[curr].push_back(Linear{relLoc1,relLoc2, true});
            unknown[relLoc1].push_back(Linear{curr,relLoc2, false});
            unknown[relLoc2].push_back(Linear{curr,relLoc1, false});
        }
    }

    std::vector<std::pair<std::string, Offset>> additional;
    auto addOffset = [&](const std::string& x,
                        const std::string& y,
                        Coordinate d) {
        additional.emplace_back(x, Offset{d, y});
        additional.emplace_back(y, Offset{{-d.first, -d.second}, x});
    };    
    std::set<std::pair<std::string,std::string>> equal;
    bool changed = true;
    auto insertOffset = [&](const std::string& key, const Offset& o) {
        for (const auto& rel : unknown[key]) {
            const auto* p = std::get_if<Offset>(&rel);

            if (p && p->delta == o.delta &&
                    p->reference == o.reference)
                return false;
        }

        unknown[key].push_back(o);
        return true;
    };
    auto getOffset = [&](const std::string& x, const std::string& y)-> std::optional<Coordinate> {
        if (x == y)
            return Coordinate{0, 0};

        auto it = unknown.find(x);
        if (it == unknown.end())
            return std::nullopt;

        for (const auto& rel : it->second) {
            const auto* o = std::get_if<Offset>(&rel);

            if (o && o->reference == y)
                return o->delta;
        }

        return std::nullopt;
    };



    while (changed){        //einige Fälle hier übersehen und nur mit KI gefunden
        changed = false;
        for (const auto& [name, vec] : unknown) {
            for (size_t i = 0; i < vec.size(); i++) {
                for (size_t j = i + 1; j < vec.size(); j++) {

                    const auto* a = std::get_if<Linear>(&vec[i]);
                    const auto* b = std::get_if<Linear>(&vec[j]);
                    

                    const auto* linear = std::get_if<Linear>(&vec[i]);
                    const auto* offset = std::get_if<Offset>(&vec[j]);

                    if (!linear || !offset) {
                        linear = std::get_if<Linear>(&vec[j]);
                        offset = std::get_if<Offset>(&vec[i]);
                    }

                    if (linear && offset) {
                        auto [dx, dy] = offset->delta;

                        if (linear->first == offset->reference) {
                            if (linear->midpoint)
                                addOffset(linear->second, name, {dx, dy});
                            else
                                addOffset(linear->second, name, {-2*dx, -2*dy});
                        }
                        else if (linear->second == offset->reference) {
                            if (linear->midpoint)
                                addOffset(linear->first, name, {dx, dy});
                            else if (dx % 2 == 0 && dy % 2 == 0)
                                addOffset(linear->first, name, {-dx/2, -dy/2});
                        }
                        continue;
                    }



                    if (!a || !b) continue; //eins ist kein Linear

                    if (a->midpoint != b->midpoint) {
                        if ((a->first == b->first && a->second == b->second) ||
                            (a->first == b->second && a->second == b->first)) {

                            equal.emplace(name, a->first);
                            equal.emplace(name, a->second);
                        }
                        continue;
                    }
                    
                    if(a->first == b->first){
                        equal.emplace(a->second,b->second);
                    } else if (a->second == b->second){
                        equal.emplace(a->first,b->first);
                    }
                    if (a->midpoint){
                        if(a->first == b->second){
                            equal.emplace(a->second,b->first);
                        }
                        else if (a->second == b->first){
                            equal.emplace(a->first,b->second);
                        }
                    }
                }
            }
        }


        std::vector<std::pair<std::string, Linear>> midpoints;

        for (const auto& [name, vec] : unknown) {
            for (const auto& rel : vec) {
                const auto* l = std::get_if<Linear>(&rel);

                if (l && l->midpoint)
                    midpoints.emplace_back(name, *l);
            }
        }

        for (size_t i = 0; i < midpoints.size(); ++i) {
            for (size_t j = i + 1; j < midpoints.size(); ++j) {
                const auto& [p, a] = midpoints[i];
                const auto& [q, b] = midpoints[j];

                if (p == q) continue;

                auto d1 = getOffset(a.first, b.first);
                auto d2 = getOffset(a.second, b.second);

                // Auch vertauschte Endpunkte prüfen
                if (!d1 || !d2) {
                    d1 = getOffset(a.first, b.second);
                    d2 = getOffset(a.second, b.first);
                }

                if (d1 && d2) {
                    int dx = d1->first + d2->first;
                    int dy = d1->second + d2->second;

                    if (dx % 2 == 0 && dy % 2 == 0)
                        addOffset(p, q, {dx / 2, dy / 2});
                }
            }
        }


        for (const auto& [x, y] : equal) {
            if (x == y) continue;
            changed |= insertOffset(x, Offset{{0, 0}, y});
            changed |= insertOffset(y, Offset{{0, 0}, x});
        }
        for (const auto& [key, offset] : additional) {
            changed |= insertOffset(key, offset);
        }
        equal.clear();
        additional.clear();
    }

    for (const auto& [key, value] : known) {
        unknown.erase(key);
    }

    while(!known.contains("X")){
        for (auto it = unknown.begin(); it != unknown.end();) {
            const auto& [key, value] = *it;
            for (Relation rel : value){
                const auto* offset = std::get_if<Offset>(&rel);
                if (offset && known.contains(offset->reference)) {
                    known[key] = {known[offset->reference].first+offset->delta.first, known[offset->reference].second+offset->delta.second};
                    break;
                }
                const auto* linear = std::get_if<Linear>(&rel);
                if (linear && known.contains(linear->first) && known.contains(linear->second)){
                    if (linear->midpoint){
                        known[key] = {(known[linear->first].first+known[linear->second].first)/2, (known[linear->first].second+known[linear->second].second)/2};
                    }
                    else {
                        known[key] = {(2*known[linear->first].first-known[linear->second].first), (2*known[linear->first].second-known[linear->second].second)};
                    }
                    break;
                }
            }
            if (known.contains(key)){
                it = unknown.erase(it);
            }
            else {
                ++it;
            }
        }
        
    }

    Coordinate bigX = known["X"];

    std::cout << bigX.first << ", " << bigX.second << std::endl;
}

int main(){
    std::vector<std::string> input = readInput<std::string>("inputs/day_7.txt");

    part1(input);
    
    part2(input);

    return 0;
}