#pragma once

#include <string>
#include <vector>

struct RemovalResult {
    bool possible;
    std::vector<int> flips;
};

RemovalResult removeCoins(int n, const std::vector<char>& coins);

bool replayMoves(const std::vector<char>& coins,
                 const std::vector<int>& order,
                 std::vector<std::string>* frames = nullptr);
