#include "coin_removal.hpp"

#include <cctype>

using namespace std;

RemovalResult removeCoins(int n, const vector<char>& coins)
{
    RemovalResult res{false, {}};
    res.flips.reserve(n);

    vector<bool> heads(n);
    for (int i = 0; i < n; i++)
        heads[i] = (toupper(coins[i]) == 'H');

    int blockStart = 0;
    for (int i = 0; i < n; i++) {
        if (!heads[i])
            continue;

        for (int j = i; j >= blockStart; j--)
            res.flips.push_back(j);

        if (i + 1 < n)
            heads[i + 1] = !heads[i + 1];

        blockStart = i + 1;
    }

    res.possible = (blockStart == n);
    if (!res.possible)
        res.flips.clear();
    return res;
}

bool replayMoves(const vector<char>& coins, const vector<int>& order, vector<string>* frames)
{
    int n = coins.size();
    string row(n, '.');
    for (int i = 0; i < n; i++)
        row[i] = toupper(coins[i]);

    if (frames) frames->push_back(row);

    for (int idx : order) {
        if (idx < 0 || idx >= n || row[idx] != 'H')
            return false;

        row[idx] = '.';
        for (int nb : {idx - 1, idx + 1}) {
            if (nb < 0 || nb >= n || row[nb] == '.')
                continue;
            row[nb] = (row[nb] == 'H') ? 'T' : 'H';
        }
        if (frames) frames->push_back(row);
    }

    return row == string(n, '.');
}
