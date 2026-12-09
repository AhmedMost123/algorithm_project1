#include <iostream>
#include <vector>

using namespace std;

// Helper function using Top-Down Bitmask DP with Memoization
bool canSeat(int mask, int last, int n,
             const vector<vector<bool>> &friends,
             vector<vector<int>> &memo,
             vector<vector<int>> &nextChoice)
{
    // Base case: all n knights are seated (mask has n bits set to 1)
    if (mask == (1 << n) - 1) // 111...1 (n bits)
    {
        return friends[last][0]; // Verify the last knight can sit next to Knight 0
    }

    // Return cached result if this (mask, last) state was already computed
    if (memo[mask][last] != -1)
    {
        return memo[mask][last] == 1;
    }

    // Try seating every unseated knight who is friends with 'last'
    for (int next = 0; next < n; ++next)
    {
        bool isSeated = (mask & (1 << next)) != 0;
        if (!isSeated && friends[last][next])
        {
            if (canSeat(mask | (1 << next), next, n, friends, memo, nextChoice))
            {
                nextChoice[mask][last] = next;
                memo[mask][last] = 1;
                return true;
            }
        }
    }

    memo[mask][last] = 0;
    return false;
}

vector<int> seatKnights(int n, const vector<vector<bool>> &friends)
{
    int totalMasks = 1 << n;
    // -1 = UNKNOWN, 0 = FALSE, 1 = TRUE
    vector<vector<int>> memo(totalMasks, vector<int>(n, -1));
    vector<vector<int>> nextChoice(totalMasks, vector<int>(n, -1));

    // Fix Knight 0 at chair 0 (mask = 1 means bit 0 is set)
    canSeat(1, 0, n, friends, memo, nextChoice);

    // Reconstruct the valid circular seating order
    vector<int> seating(n);
    seating[0] = 0;
    int mask = 1;
    int curr = 0;

    for (int pos = 1; pos < n; ++pos)
    {
        int nextKnight = nextChoice[mask][curr];
        seating[pos] = nextKnight;
        mask |= (1 << nextKnight);
        curr = nextKnight;
    }

    return seating;
}
