def tileDominoes(n, missing1, missing2):
    # Check that the board size is in the allowed range.
    if not (2 <= n <= 8):
        return False, []
    
    (r1, c1), (r2, c2) = missing1, missing2
    
    # Missing squares must be different and inside the board.
    if missing1 == missing2 or not all(0 <= v < n for v in (r1, c1, r2, c2)):
        return False, []
    
    # A domino covers two opposite colors, so missing squares need opposite colors.
    if (r1 + c1) % 2 == (r2 + c2) % 2:      # same color -> impossible
        return False, []

    # True marks a square that is already covered or missing.
    board = [[False] * n for _ in range(n)]
    board[r1][c1] = board[r2][c2] = True
    dominoes = []

    def solve(pos):

        # Skip squares that are already covered or missing.
        while pos < n * n and board[pos // n][pos % n]:
            pos += 1

        # If every square has been checked, the board is tiled.
        if pos == n * n:
            return True
        
        r, c = (pos // n, pos % n)

        # Try placing a domino to the right or below this square.
        for dr, dc in ((0, 1), (1, 0)):      # horizontal, then vertical
            r2_, c2_ = r + dr, c + dc

            if r2_ < n and c2_ < n and not board[r2_][c2_]:

                # Cover the two squares and remember the domino.
                board[r][c] = board[r2_][c2_] = True
                dominoes.append(((r, c), (r2_, c2_)))

                if solve(pos + 1):
                    return True
                
                # Undo this choice if it does not lead to a solution.
                dominoes.pop()
                board[r][c] = board[r2_][c2_] = False

        # No placement worked at this square.
        return False

    # Start searching from the first board position.
    if solve(0):
        return True, dominoes
    return False, []


if __name__ == "__main__":
    # Read the board size and both missing square positions.
    n = int(input("n: "))
    m1 = tuple(map(int, input("missing1 (row col): ").split()))
    m2 = tuple(map(int, input("missing2 (row col): ").split()))

    # Run the tiling search and save whether it succeeds.
    ok, doms = tileDominoes(n, m1, m2)

    # Print the final answer and each placed domino.
    print("Possible" if ok else "Not possible")
    for d in doms:
        print(f"D{doms.index(d)+1}: {d}")