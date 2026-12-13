// Mini City (C++17, no libraries). Build: g++ -std=c++17 -O2 main.cpp -o city
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

struct P { int x, y; };
static bool same(P a, P b) { return a.x == b.x && a.y == b.y; }

const std::vector<std::string> kMap = {
    "################",
    "#......#.......#",
    "#......#.......#",
    "#..............#",
    "#.####.###.###.#",
    "#..............#",
    "#......#.......#",
    "#......#.......#",
    "################",
};

int main() {
    P player{1, 3};
    std::vector<P> cash{{4, 1}, {11, 2}, {8, 3}, {3, 5}, {12, 6}}, cops;
    int score = 0, turn = 0;
    std::string line;

    auto busted = [&] {
        for (auto& c : cops) if (same(c, player)) return true;
        return false;
    };

    while (true) {
        for (int y = 0; y < (int)kMap.size(); ++y) {
            for (int x = 0; x < (int)kMap[y].size(); ++x) {
                char ch = kMap[y][x];
                for (auto& p : cash) if (same(p, {x, y})) ch = '$';
                for (auto& p : cops) if (same(p, {x, y})) ch = 'C';
                if (same(player, {x, y})) ch = '@';
                std::cout << ch;
            }
            std::cout << '\n';
        }
        std::cout << "Cash " << score << "/5, cops " << cops.size()
                  << ". Move (w/a/s/d, q quits): ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        int dx = 0, dy = 0;
        switch (line[0]) {
            case 'w': dy = -1; break;
            case 's': dy = 1; break;
            case 'a': dx = -1; break;
            case 'd': dx = 1; break;
            case 'q': return 0;
            default: continue;
        }
        if (kMap[player.y + dy][player.x + dx] != '#') { player.x += dx; player.y += dy; }
        ++turn;

        if (!busted()) {
            for (size_t i = 0; i < cash.size(); ++i) {
                if (same(cash[i], player)) {
                    cash.erase(cash.begin() + i);
                    ++score;
                    cops.push_back({14, 7});  // every pickup calls one more cop
                    break;
                }
            }
            if (score == 5) { std::cout << "You got away with all the cash!\n"; return 0; }
            if (turn % 2 == 0) {  // cops move every second turn
                for (auto& c : cops) {
                    P a{c.x + (player.x > c.x) - (player.x < c.x), c.y};
                    P b{c.x, c.y + (player.y > c.y) - (player.y < c.y)};
                    if (std::abs(player.y - c.y) > std::abs(player.x - c.x)) std::swap(a, b);
                    if (!same(a, c) && kMap[a.y][a.x] != '#') c = a;
                    else if (!same(b, c) && kMap[b.y][b.x] != '#') c = b;
                }
            }
        }
        if (busted()) { std::cout << "Busted! Cash: " << score << "\n"; return 0; }
    }
    return 0;
}
