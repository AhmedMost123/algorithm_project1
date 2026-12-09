#include <array>
#include <cstdio>
#include <cstdint>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

struct Cell {
    int row, col;
};

struct Tromino {
    int color;
    std::array<Cell, 3> cells;
};

void tileSquare(Cell origin, int side, Cell hole, std::vector<Tromino>& tiles) {
    const int half = side / 2;
    const int midRow = origin.row + half;
    const int midCol = origin.col + half;
    const int holeQuadrant = 2 * (hole.row >= midRow) + (hole.col >= midCol);

    const int color = side == 2 ? 1 + (origin.row / 2 + origin.col / 2) % 2 : 3;
    Tromino tile{color, {}};
    int index = 0;
    for (int q = 0; q < 4; ++q) {
        if (q != holeQuadrant) {
            tile.cells[index++] = {midRow - 1 + q / 2, midCol - 1 + q % 2};
        }
    }
    tiles.push_back(tile);
    if (side == 2) {
        return;
    }

    for (int q = 0; q < 4; ++q) {
        const Cell child{origin.row + (q / 2) * half, origin.col + (q % 2) * half};
        const Cell innerCorner{midRow - 1 + q / 2, midCol - 1 + q % 2};
        tileSquare(child, half, q == holeQuadrant ? hole : innerCorner, tiles);
    }
}

std::vector<Tromino> tileTromino(int n, int missingRow, int missingCol) {
    if (n < 2 || n >= std::numeric_limits<int>::digits) {
        throw std::invalid_argument("n must be between 2 and 30 on a 32-bit int build");
    }
    const int side = 1 << n;
    if (missingRow < 0 || missingRow >= side || missingCol < 0 || missingCol >= side) {
        throw std::invalid_argument("missing cell is outside the board");
    }

    std::vector<Tromino> tiles;
    const auto tileCount = (std::uint64_t{1} * side * side - 1) / 3;
    if (tileCount > tiles.max_size()) {
        throw std::length_error("the tile list is too large");
    }
    tiles.reserve(static_cast<std::size_t>(tileCount));
    tileSquare({0, 0}, side, {missingRow, missingCol}, tiles);
    return tiles;
}

constexpr char colorSymbols[] = ".+o#";

void printBoard(int side, const std::vector<Tromino>& tiles) {
    std::string board(side * side, colorSymbols[0]);
    for (const auto& tile : tiles) {
        for (Cell cell : tile.cells) {
            board[cell.row * side + cell.col] = colorSymbols[tile.color];
        }
    }
    std::cout << "row/col";
    for (int col = 0; col < side; ++col) {
        std::cout << std::setw(3) << col;
    }
    std::cout << '\n';
    for (int row = 0; row < side; ++row) {
        std::cout << std::setw(7) << row;
        for (int col = 0; col < side; ++col) {
            std::cout << std::setw(3) << board[row * side + col];
        }
        std::cout << '\n';
    }
}

void printSingleCase(int side, Cell hole, const std::vector<Tromino>& tiles) {
    std::cout << side << " x " << side << " board | Missing square (" << hole.row << ", "
              << hole.col << ") | " << tiles.size() << " tiles\n\n";
    if (side <= 32) {
        printBoard(side, tiles);
        std::cout << "\n+ Pine   o Ochre   # Clay   . Missing square\n";
        return;
    }

    constexpr std::array<const char*, 4> colorNames{"", "Pine", "Ochre", "Clay"};
    std::cout << "Board preview is available through 32 x 32.\n"
              << "\nTiles and the cells they cover (row, column)\n";
    for (const auto& tile : tiles) {
        std::cout << "  " << colorSymbols[tile.color] << "  " << colorNames[tile.color] << " ("
                  << tile.color << ")  ";
        const char* separator = "";
        for (Cell cell : tile.cells) {
            std::cout << separator << '(' << cell.row << ", " << cell.col << ')';
            separator = ", ";
        }
        std::cout << '\n';
    }
}

int main(int argc, char* argv[]) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

#ifdef _WIN32
    const bool terminalInput = _isatty(_fileno(stdin)) != 0;
#else
    const bool terminalInput = isatty(STDIN_FILENO) != 0;
#endif
    const bool singleCase = terminalInput || (argc == 2 && std::string_view(argv[1]) == "--single");
    if (terminalInput) {
        std::cerr << "Enter n, missing row, and missing column (e.g. 2 0 0 for a 4 x 4 board): ";
    }

    int n, row, col;
    std::size_t caseNumber = 0;
    try {
        while (std::cin >> std::ws && !std::cin.eof()) {
            if (!(std::cin >> n >> row >> col)) {
                throw std::invalid_argument("expected n missingRow missingCol");
            }
            const auto tiles = tileTromino(n, row, col);
            if (singleCase) {
                printSingleCase(1 << n, {row, col}, tiles);
                break;
            }
            std::cout << "case " << ++caseNumber << ' ' << tiles.size() << '\n';
            for (const auto& tile : tiles) {
                std::cout << tile.color;
                for (Cell cell : tile.cells) {
                    std::cout << ' ' << cell.row << ' ' << cell.col;
                }
                std::cout << '\n';
            }
            std::cout.flush();
        }
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
