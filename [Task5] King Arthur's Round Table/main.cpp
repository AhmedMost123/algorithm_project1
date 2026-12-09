#include "King Arthur's Round Table.cpp"
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct TestCase
{
    string name;
    int n;
    vector<pair<int, int>> enemies;
    vector<int> expected;
};

int main()
{
    vector<TestCase> tests = {
        {"T1 - Complete", 3, {}, {0, 1, 2}},
        {"T2 - Ring 4", 4, {{0, 2}, {1, 3}}, {0, 1, 2, 3}},
        {"T3 - Trace 5", 5, {{0, 1}, {3, 4}}, {0, 2, 3, 1, 4}},
        {"T4 - Bipartite K3,3", 6, {{0, 1}, {0, 2}, {1, 2}, {3, 4}, {3, 5}, {4, 5}}, {0, 3, 1, 4, 2, 5}},
        {"T5 - Closure Trap", 6, {{0, 5}, {1, 3}, {2, 4}}, {0, 1, 2, 3, 5, 4}},
    };

    int passed = 0;
    for (const auto &tc : tests)
    {
        vector<vector<bool>> friends(tc.n, vector<bool>(tc.n, true));
        for (int i = 0; i < tc.n; ++i)
        {
            friends[i][i] = false;
        }
        for (const auto &e : tc.enemies)
        {
            friends[e.first][e.second] = false;
            friends[e.second][e.first] = false;
        }

        vector<int> result = seatKnights(tc.n, friends);

        bool matchesExpected = (result == tc.expected);
        bool closesCircle = (!result.empty() && friends[result.back()][result.front()]);
        bool ok = matchesExpected && closesCircle;
        if (ok)
        {
            ++passed;
        }

        cout << tc.name << ": " << (ok ? "PASS" : "FAIL") << " | Output: [";
        for (int i = 0; i < tc.n; ++i)
        {
            cout << result[i] << (i + 1 < tc.n ? ", " : "");
        }
        cout << "] | Closure: friends[" << result.back() << "][" << result.front() << "] = "
             << (closesCircle ? "T" : "F") << "\n";
    }

    cout << "\nSummary: " << passed << "/" << tests.size() << " tests passed.\n";
    return (passed == static_cast<int>(tests.size())) ? 0 : 1;
}
