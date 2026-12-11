// EED461 - Task 4: Point Coloring
// Technique: Iterative Improvement
//
// Model: every distinct x is a vertical line, every distinct y is a horizontal
// line. A point (x, y) joins its vertical line to its horizontal line, so the
// points are the edges of a bipartite graph whose vertices are the lines.
//
// Start from any coloring (all black). While some line has |black - white| >= 2,
// walk an alternating trail from that line (leave on its majority color, then
// the opposite color, and so on) until the walk gets stuck, and swap the colors
// of every point on the trail. Inner lines on the trail keep their balance, the
// start line improves by 2 and the end line never gets worse, so the total
// imbalance drops by at least 2 every round. The loop ends after at most n rounds.

#include <bits/stdc++.h>
using namespace std;

struct Point { long long x, y; };

static bool g_trace = false;   // print every improvement step

// Returns 'B' or 'W' for every point, in input order.
vector<char> colorPoints(int n, const vector<Point>& points) {
    // 1. Give every distinct line a vertex id.
    map<long long, int> colId, rowId;
    for (const auto& p : points) {
        colId.emplace(p.x, 0);
        rowId.emplace(p.y, 0);
    }
    int V = 0;
    for (auto& kv : colId) kv.second = V++;
    for (auto& kv : rowId) kv.second = V++;

    vector<array<int, 2>> ends(n);           // the two lines of each point
    vector<vector<int>> adj(V);              // points on each line
    for (int i = 0; i < n; ++i) {
        ends[i] = {colId[points[i].x], rowId[points[i].y]};
        adj[ends[i][0]].push_back(i);
        adj[ends[i][1]].push_back(i);
    }

    // 2. Initial solution: everything black.
    vector<char> color(n, 'B');
    vector<int> bal(V, 0);                   // bal = #black - #white on the line
    for (int v = 0; v < V; ++v) bal[v] = (int)adj[v].size();

    auto totalImbalance = [&] {
        long long s = 0;
        for (int v = 0; v < V; ++v) s += abs(bal[v]);
        return s;
    };

    vector<char> used(n);
    vector<size_t> ptr(V);
    int round = 0;

    // 3. Improve until every line is balanced.
    for (int start = 0; start < V; ) {
        if (abs(bal[start]) < 2) { ++start; continue; }

        fill(used.begin(), used.end(), 0);
        fill(ptr.begin(), ptr.end(), 0);
        char want = bal[start] > 0 ? 'B' : 'W';  // leave on the majority color
        int cur = start;
        vector<int> trail;

        while (true) {
            int next = -1;
            auto& p = ptr[cur];
            while (p < adj[cur].size()) {
                int e = adj[cur][p];
                if (!used[e] && color[e] == want) { next = e; break; }
                ++p;
            }
            if (next < 0) break;                 // stuck: the trail ends here
            used[next] = 1;
            trail.push_back(next);
            cur = ends[next][0] == cur ? ends[next][1] : ends[next][0];
            want = (want == 'B') ? 'W' : 'B';    // alternate colors
        }

        long long before = totalImbalance();
        for (int e : trail) {                    // swap colors along the trail
            int d = color[e] == 'B' ? -2 : 2;
            color[e] = color[e] == 'B' ? 'W' : 'B';
            bal[ends[e][0]] += d;
            bal[ends[e][1]] += d;
        }
        ++round;
        if (g_trace)
            cout << "  round " << setw(3) << round << ": trail of " << setw(3)
                 << trail.size() << " point(s), total imbalance "
                 << before << " -> " << totalImbalance() << "\n";
    }
    if (g_trace) cout << "  finished after " << round << " improvement round(s)\n";
    return color;
}

// ---------------------------------------------------------------- testing --

bool verify(const vector<Point>& pts, const vector<char>& c, int& worst) {
    map<long long, int> rows, cols;
    for (size_t i = 0; i < pts.size(); ++i) {
        int d = c[i] == 'B' ? 1 : -1;
        rows[pts[i].y] += d;
        cols[pts[i].x] += d;
    }
    worst = 0;
    for (auto& kv : rows) worst = max(worst, abs(kv.second));
    for (auto& kv : cols) worst = max(worst, abs(kv.second));
    return worst <= 1;
}

void drawGrid(const vector<Point>& pts, const vector<char>& c) {
    long long mx = 0, my = 0;
    for (auto& p : pts) { mx = max(mx, p.x); my = max(my, p.y); }
    map<pair<long long, long long>, char> at;
    for (size_t i = 0; i < pts.size(); ++i) at[{pts[i].x, pts[i].y}] = c[i];
    for (long long y = my; y >= 0; --y) {
        cout << "    y=" << y << " |";
        int b = 0, w = 0;
        for (long long x = 0; x <= mx; ++x) {
            auto it = at.find({x, y});
            char ch = it == at.end() ? '.' : it->second;
            if (ch == 'B') ++b;
            if (ch == 'W') ++w;
            cout << ' ' << ch;
        }
        cout << "   (B=" << b << ", W=" << w << ")\n";
    }
    cout << "         +";
    for (long long x = 0; x <= mx; ++x) cout << "--";
    cout << "\n          ";
    for (long long x = 0; x <= mx; ++x) cout << ' ' << x;
    cout << "  <- x\n";
}

void runCase(const string& name, const vector<Point>& pts, bool draw) {
    cout << "=== " << name << " (n = " << pts.size() << ") ===\n";
    g_trace = draw;
    auto c = colorPoints((int)pts.size(), pts);
    if (draw) drawGrid(pts, c);
    int worst;
    bool ok = verify(pts, c, worst);
    cout << "  colors: ";
    if (pts.size() <= 40) for (char ch : c) cout << ch;
    else cout << "(" << pts.size() << " colors, not printed)";
    cout << "\n  check : largest |B - W| on any line = " << worst
         << (ok ? "  -> VALID\n\n" : "  -> INVALID\n\n");
}

int main(int argc, char** argv) {
    // Optional: pass test numbers to run only those, e.g. "task4 1 2".
    set<int> only;
    for (int i = 1; i < argc; ++i) only.insert(atoi(argv[i]));
    auto want = [&](int t) { return only.empty() || only.count(t); };

    // Test 1: four corners of a square.
    if (want(1)) runCase("Test 1: square", {{0, 0}, {2, 0}, {0, 2}, {2, 2}}, true);

    // Test 2: 16 scattered points, similar to the figure in the project sheet.
    if (want(2)) runCase("Test 2: 16 scattered points",
            {{0, 3}, {1, 3}, {4, 3}, {6, 3},
             {0, 2}, {2, 2}, {3, 2}, {5, 2}, {6, 2},
             {1, 1}, {3, 1}, {5, 1}, {6, 1},
             {1, 0}, {2, 0}, {4, 0}},
            true);

    // Test 3: full 5 x 5 grid (every row and column has an odd count).
    vector<Point> grid;
    for (int y = 0; y < 5; ++y)
        for (int x = 0; x < 5; ++x) grid.push_back({x, y});
    if (want(3)) runCase("Test 3: full 5x5 grid", grid, true);

    // Test 4: all points on one horizontal line.
    if (want(4)) runCase("Test 4: one line", {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 0}, {6, 0}}, true);

    // Test 5: random stress test.
    if (!want(5)) return 0;
    mt19937 rng(461);
    set<pair<int, int>> seen;
    vector<Point> big;
    while (big.size() < 5000) {
        int x = rng() % 120, y = rng() % 120;
        if (seen.insert({x, y}).second) big.push_back({x, y});
    }
    auto t0 = chrono::steady_clock::now();
    runCase("Test 5: 5000 random points", big, false);
    auto ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
    cout << "  time  : " << fixed << setprecision(1) << ms << " ms\n";
    return 0;
}
