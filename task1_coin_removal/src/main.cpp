#include "coin_removal.hpp"

#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static string spaced(const string& s)
{
    string out;
    for (size_t i = 0; i < s.size(); i++) {
        if (i) out += ' ';
        out += s[i];
    }
    return out;
}

static void runCase(int caseNo, int n, const vector<char>& coins, bool showSteps)
{
    string row(coins.begin(), coins.end());
    for (char& c : row) c = toupper(c);

    int headCount = 0;
    for (char c : row)
        if (c == 'H') headCount++;

    RemovalResult r = removeCoins(n, coins);

    cout << "Case " << caseNo << "  (n = " << n << ")\n";
    cout << "  row      : " << (n ? spaced(row) : string("<empty>")) << "\n";
    cout << "  heads    : " << headCount << (headCount % 2 ? "  (odd)" : "  (even)") << "\n";
    cout << "  possible : " << (r.possible ? "true" : "false") << "\n";

    if (!r.possible) {
        cout << "  flips    : []\n\n";
        return;
    }

    cout << "  flips    : [";
    for (size_t i = 0; i < r.flips.size(); i++)
        cout << (i ? ", " : "") << r.flips[i];
    cout << "]\n";

    vector<string> frames;
    bool ok = replayMoves(coins, r.flips, showSteps ? &frames : nullptr);

    if (showSteps && n > 0) {
        cout << "  replay   :\n";
        cout << "      start      " << spaced(frames[0]) << "\n";
        for (size_t k = 1; k < frames.size(); k++) {
            string tag = "take " + to_string(r.flips[k - 1]);
            tag.resize(11, ' ');
            cout << "      " << tag << spaced(frames[k]) << "\n";
        }
    }
    cout << "  verified : " << (ok ? "yes" : "NO, something is off") << "\n\n";
}

int main(int argc, char* argv[])
{
    bool showSteps = true;
    string path;

    for (int a = 1; a < argc; a++) {
        string arg = argv[a];
        if (arg == "--quiet" || arg == "-q")
            showSteps = false;
        else
            path = arg;
    }

    ifstream file;
    if (!path.empty()) {
        file.open(path);
        if (!file) {
            cerr << "could not open " << path << "\n";
            return 1;
        }
    }
    istream& in = path.empty() ? cin : file;

    int t;
    if (!(in >> t)) {
        cerr << "bad input, expected number of test cases first\n";
        return 1;
    }

    for (int c = 1; c <= t; c++) {
        int n;
        if (!(in >> n) || n < 0) {
            cerr << "case " << c << ": missing or negative n\n";
            return 1;
        }

        vector<char> coins(n);
        for (int i = 0; i < n; i++) {
            if (!(in >> coins[i])) {
                cerr << "case " << c << ": expected " << n << " coins, got " << i << "\n";
                return 1;
            }
            char up = toupper(coins[i]);
            if (up != 'H' && up != 'T') {
                cerr << "case " << c << ": coin " << i << " is '" << coins[i] << "', only H or T allowed\n";
                return 1;
            }
        }
        runCase(c, n, coins, showSteps);
    }
    return 0;
}
