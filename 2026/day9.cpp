#include "inputReader.h"
#include <iostream>
#include <cassert>
#include <queue>
#include <unordered_map>
#include <array>
#include <numeric>

struct Element{
    bool hasPart = true;
    std::array<bool,4> connected = {0,0,0,0};
    std::array<bool,4> free = {0,0,0,0};
    char part = '#';
};

int to_index(const std::array<bool,4>& flags) {
    int index = 0;
    for (std::size_t i = 0; i < 4; ++i) {
        index += flags[i] * (1 << i);
    }
    return index;
}

const std::unordered_map<int, char> mapTile = {     
    {10, '-'},
    {5, '|'},
    {3, 'L'},
    {6, 'F'},
    {12, '7'},
    {9, 'J'}
};

std::unordered_map<char, std::array<int, 2>> tileNeighbor{
    {'-', {1,3}},
    {'|', {0,2}},
    {'F', {1,2}},
    {'L', {0,1}},
    {'J', {0,3}},
    {'7', {2,3}}
};

std::array<std::pair<int,int>,4> directions = {std::pair{-1,0},{0,1},{1,0},{0,-1}};

void part1(const std::vector<std::string>& mainboard){
    std::vector<std::vector<Element>> board; //connected muss, free darf
    board.resize(mainboard.size()+2);
    for (auto& v : board){
        v.resize(mainboard[0].length()+2);
    }

     std::queue<std::pair<int,int>> queue;
    
    for (int i = 0; i < mainboard.size(); i++){
        int posy = i+1;
        for(int j = 0; j < mainboard[0].length(); j++){
            int posx = j+1;
            board[posy][posx].part = mainboard[i][j];
            if(mainboard[i][j] == '.'){
                board[posy][posx].hasPart = false;
                for (int temp = 0; temp < 4; temp++){
                    auto& [a,b] = directions[temp];
                    board[posy+a][posx+b].free[(temp+2)%4] = true;
                }
                queue.push({posy,posx});
                continue;
            }
            if(mainboard[i][j] == '#'){
                continue;
            }
            auto [a,b] = tileNeighbor[mainboard[i][j]];
            board[posy+directions[a].first][posx+directions[a].second].connected[(a+2)%4] = true;
            board[posy+directions[b].first][posx+directions[b].second].connected[(b+2)%4] = true;
            board[posy+directions[a].first][posx+directions[a].second].free[(a+2)%4] = true;
            board[posy+directions[b].first][posx+directions[b].second].free[(b+2)%4] = true;
        }
    }

    while(!queue.empty()){
        auto [y,x] = queue.front();
        queue.pop();
        bool change = false;
        int idx = to_index(board[y][x].connected);
        if(mapTile.contains(idx)){
            change = true;
        } else {
            idx = to_index(board[y][x].free);
            if(mapTile.contains(idx)){
                change = true;
            }
        }
        if (!change){
            continue;
        }
        
        board[y][x].part = mapTile.at(idx);
        board[y][x].hasPart = true;
        auto [a,b] = tileNeighbor[board[y][x].part];
        board[y+directions[a].first][x+directions[a].second].connected[(a+2)%4] = true;
        board[y+directions[b].first][x+directions[b].second].connected[(b+2)%4] = true;
        int c = 0, d = 0;
        while (c == a || c == b) ++c;
        d = c + 1;
        while (d == a || d == b) ++d;
        board[y+directions[c].first][x+directions[c].second].free[(c+2)%4] = false;
        board[y+directions[d].first][x+directions[d].second].free[(d+2)%4] = false;
        for(int i = 0; i < 4; i++){
            if(!board[y+directions[i].first][x+directions[i].second].hasPart){
                queue.push({y+directions[i].first,x+directions[i].second});
            }
        }
    }

    // for (const auto& row : board) {
    //     for (const auto& elem : row)
    //         std::cout << elem.part;

    //     std::cout << '\n';
    // }

    std::unordered_map<char, int> cost{
        {'-', 3},
        {'|', 2},
        {'F', 5},
        {'L', 11},
        {'J', 13},
        {'7', 7},
        {'#', 0}
    };

    long long result = 0;
    for (int i = 0; i < mainboard.size(); i++){
        int posy = i+1;
        for(int j = 0; j < mainboard[0].length(); j++){
            int posx = j+1;
            if(!board[posy][posx].hasPart){
                continue;
            }
            result += cost[board[posy][posx].part]* (1LL + i + j*1000LL);
        }
    }

    std::cout << result << std::endl;
}


struct UnionFind {
    std::vector<int> parent, size;

    UnionFind(int n) : parent(n), size(n, 1) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return false;

        if (size[a] < size[b])
            std::swap(a, b);

        parent[b] = a;
        size[a] += size[b];

        return true;
    }

    int getSize(int x) {
        return size[find(x)];
    }
};




void part2(const std::vector<std::string>& mainboard){ 
    std::vector<std::vector<Element>> board; //connected muss, free darf
    board.resize(mainboard.size()+2);
    for (auto& v : board){
        v.resize(mainboard[0].length()+2);
    }

    int width = board[0].size();

    UnionFind uf(board.size() * width);

    int total = 0;

    for (const auto& row : mainboard)
        for (char c : row)
            if (c != '#')
                ++total;

    auto id = [&](int y, int x) {
        return y * width + x;
    };

    std::queue<std::pair<int,int>> queue;
    
    for (int i = 0; i < mainboard.size(); i++){
        int posy = i+1;
        for(int j = 0; j < mainboard[0].length(); j++){
            int posx = j+1;
            board[posy][posx].part = mainboard[i][j];
            if(mainboard[i][j] == '.'){
                board[posy][posx].hasPart = false;
                for (int temp = 0; temp < 4; temp++){
                    auto& [a,b] = directions[temp];
                    board[posy+a][posx+b].free[(temp+2)%4] = true;
                }
                queue.push({posy,posx});
                continue;
            }
            if(mainboard[i][j] == '#'){
                continue;
            }
            auto [a,b] = tileNeighbor[mainboard[i][j]];
            board[posy+directions[a].first][posx+directions[a].second].connected[(a+2)%4] = true;
            board[posy+directions[b].first][posx+directions[b].second].connected[(b+2)%4] = true;
            board[posy+directions[a].first][posx+directions[a].second].free[(a+2)%4] = true;
            board[posy+directions[b].first][posx+directions[b].second].free[(b+2)%4] = true;

            uf.unite(id(posy+directions[a].first, posx+directions[a].second), id(posy, posx));
            uf.unite(id(posy+directions[b].first, posx+directions[b].second), id(posy, posx));         
        }
    }
    for (int i = 0; i < mainboard.size(); i++){
        int posy = i+1;
        for(int j = 0; j < mainboard[0].length(); j++){
            int posx = j+1;
            auto [a,b] = tileNeighbor[board[posy][posx].part];            
        }
    }

    auto setFree = [&](int y, int x, int dir) {
        auto& elem = board[y][x];

        if (elem.free[dir]) {
            elem.free[dir] = false;

            if (!elem.hasPart)
                queue.emplace(y, x);
        }
    };
    

    while(!queue.empty()){
        auto [y,x] = queue.front();
        queue.pop();
        if (board[y][x].hasPart) continue;
        bool change = false;
        int idx = to_index(board[y][x].connected);
        if(mapTile.contains(idx)){
            change = true;
        } else {
            idx = to_index(board[y][x].free);
            if(mapTile.contains(idx)){
                change = true;
            }
        }
        if (!change){
            for (int i = 0; i < 4; ++i) {
                auto [dy, dx] = directions[i];
                int ny = y + dy;
                int nx = x + dx;

                if (board[ny][nx].hasPart) continue;
                if (board[y][x].connected[i]) continue;

                if (uf.find(id(y, x)) == uf.find(id(ny, nx)) && uf.getSize(id(y, x)) < total) {
                    setFree(y, x, i);
                    setFree(ny, nx, (i + 2) % 4);
                }
            }
            continue;
        }
        
        board[y][x].part = mapTile.at(idx);
        board[y][x].hasPart = true;
        auto [a,b] = tileNeighbor[board[y][x].part];
        board[y+directions[a].first][x+directions[a].second].connected[(a+2)%4] = true;
        board[y+directions[b].first][x+directions[b].second].connected[(b+2)%4] = true;
        bool merged = false;
        merged |= uf.unite(id(y + directions[a].first,
                            x + directions[a].second), id(y, x));
        merged |= uf.unite(id(y + directions[b].first,
                            x + directions[b].second), id(y, x));
        if (merged) {
            for (int yy = 1; yy < board.size() - 1; ++yy)
                for (int xx = 1; xx < board[yy].size() - 1; ++xx)
                    if (!board[yy][xx].hasPart)
                        queue.emplace(yy, xx);
        }
        int c = 0, d = 0;
        while (c == a || c == b) ++c;
        d = c + 1;
        while (d == a || d == b) ++d;
        board[y+directions[c].first][x+directions[c].second].free[(c+2)%4] = false;
        board[y+directions[d].first][x+directions[d].second].free[(d+2)%4] = false;
        for(int i = 0; i < 4; i++){
            if(!board[y+directions[i].first][x+directions[i].second].hasPart){
                queue.push({y+directions[i].first,x+directions[i].second});
            }
        }
    }

    std::unordered_map<char, int> cost{
        {'-', 3},
        {'|', 2},
        {'F', 5},
        {'L', 11},
        {'J', 13},
        {'7', 7},
        {'#', 0}
    };

    long long result = 0;
    for (int i = 0; i < mainboard.size(); i++){
        int posy = i+1;
        for(int j = 0; j < mainboard[0].length(); j++){
            int posx = j+1;
            if(!board[posy][posx].hasPart){
                continue;
            }
            result += cost[board[posy][posx].part]* (1LL + i + j*1000LL);
        }
    }

    // for (const auto& row : board) {
    //     for (const auto& elem : row){
    //         if (elem.part == '.'){
    //             std::cout << "Fehler" << std::endl;
    //         }
    //     }
    // }

    std::cout << result << std::endl;    
}

int main(){
    std::vector<std::string> input = readInput<std::string>("inputs/day_9.txt");

    part1(input);
    
    part2(input);

    return 0;
}