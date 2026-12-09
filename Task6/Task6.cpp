#include <cstdio>
#include <cstdlib>
#include <vector>
#include <unordered_map>

typedef unsigned long long Mask;

int n;
int numSquares, numSticks;
std::vector<std::vector<int>> border;
std::vector<Mask> touches;

std::unordered_map<Mask, int> memo;
std::unordered_map<Mask, int> choice;

int horizontal(int r, int c) { return r * n + c; }
int vertical(int r, int c)   { return (n + 1) * n + r * (n + 1) + c; }

void buildSquares() {
    numSticks = 2 * n * (n + 1);
    border.clear();
    touches.assign(numSticks, 0);
    for (int size = 1; size <= n; size++) {
        for (int r = 0; r + size <= n; r++) {
            for (int c = 0; c + size <= n; c++) {
                std::vector<int> b;
                for (int i = 0; i < size; i++) {
                    b.push_back(horizontal(r, c + i));
                    b.push_back(horizontal(r + size, c + i));
                    b.push_back(vertical(r + i, c));
                    b.push_back(vertical(r + i, c + size));
                }
                int q = border.size();
                for (int t : b) touches[t] |= (1ULL << q);
                border.push_back(b);
            }
        }
    }
    numSquares = border.size();
}

int smallestWholeSquare(Mask S) {
    for (int q = 0; q < numSquares; q++) {
        if ((S >> q) & 1ULL) return q;
    }
    return -1;
}

int M(Mask S) {
    if (S == 0) return 0;

    auto saved = memo.find(S);
    if (saved != memo.end()) return saved->second;

    int q = smallestWholeSquare(S);
    int best = 1000000, bestStick = -1;
    for (int t : border[q]) {
        int v = 1 + M(S & ~touches[t]);
        if (v < best) { best = v; bestStick = t; }
    }

    memo[S] = best;
    choice[S] = bestStick;
    return best;
}

struct Toothpick { char dir; int row, col; };

std::vector<bool> removed;

std::vector<Toothpick> breakAllSquares(int boardSize) {
    n = boardSize;
    buildSquares();
    memo.clear();
    choice.clear();

    Mask all = (numSquares == 64) ? ~0ULL : ((1ULL << numSquares) - 1);
    M(all);

    std::vector<Toothpick> result;
    removed.assign(numSticks, false);
    Mask S = all;
    while (S != 0) {
        int t = choice[S];
        removed[t] = true;
        if (t < (n + 1) * n) result.push_back({'H', t / n, t % n});
        else {
            int v = t - (n + 1) * n;
            result.push_back({'V', v / (n + 1), v % (n + 1)});
        }
        S = S & ~touches[t];
    }
    return result;
}

bool isWhole(int q) {
    for (int t : border[q]) if (removed[t]) return false;
    return true;
}

void drawBoard() {
    for (int r = 0; r <= n; r++) {
        printf("  +");
        for (int c = 0; c < n; c++) printf(removed[horizontal(r, c)] ? "   +" : "---+");
        printf("\n");
        if (r == n) break;
        printf("  ");
        for (int c = 0; c <= n; c++) printf(removed[vertical(r, c)] ? "    " : "|   ");
        printf("\n");
    }
}

int main(int argc, char** argv) {
    int input;
    if (argc > 1) input = atoi(argv[1]);
    else {
        printf("Enter n (1 to 5): ");
        if (scanf("%d", &input) != 1) input = 0;
    }
    if (input < 1 || input > 5) {
        printf("n must be between 1 and 5\n");
        return 0;
    }

    std::vector<Toothpick> answer = breakAllSquares(input);

    bool valid = true;
    for (int q = 0; q < numSquares; q++) {
        if (isWhole(q)) valid = false;
    }

    printf("\nn=%d  squares=%d  toothpicks=%d  removed=%d  valid=%s  states=%d\n",
           n, numSquares, numSticks, (int)answer.size(), valid ? "yes" : "NO", (int)memo.size());
    for (const Toothpick& t : answer) printf("%c(%d,%d) ", t.dir, t.row, t.col);
    printf("\n(H(r,c): horizontal toothpick on grid line r, column c;  V(r,c): vertical toothpick in row r, on grid line c)\n\n");
    drawBoard();
    return 0;
}
