"""Task 3 - Security Switches (Decrease and Conquer)."""


def _turn_off(start, n, toggles):
    """Turn OFF switches [start..n] assuming they are currently all ON."""
    if start > n:
        return
    if start == n:
        toggles.append(n)
        return

    _turn_off(start + 2, n, toggles)  # Turn OFF switches [start+2..n]
    toggles.append(start)             # Toggle switch `start` OFF
    _turn_on(start + 2, n, toggles)   # Turn ON switches [start+2..n]
    _turn_off(start + 1, n, toggles)  # Turn OFF remaining [start+1..n]


def _turn_on(start, n, toggles):
    """Turn ON switches [start..n] assuming they are currently all OFF."""
    if start > n:
        return
    if start == n:
        toggles.append(n)
        return

    _turn_on(start + 1, n, toggles)   # Turn ON switches [start+1..n]
    _turn_off(start + 2, n, toggles)  # Turn OFF switches [start+2..n]
    toggles.append(start)             # Toggle switch `start` ON
    _turn_on(start + 2, n, toggles)   # Turn ON switches [start+2..n]


def turnOffSwitches(n):
    """Return (minMoves, toggles) to turn off n switches (1 = leftmost, n = rightmost)."""
    if isinstance(n, bool) or not isinstance(n, int):
        raise TypeError("n must be an integer")
    if n < 0:
        raise ValueError("n must be non-negative")

    toggles = []
    if n > 0:
        _turn_off(1, n, toggles)
    return len(toggles), toggles


if __name__ == "__main__":
    for sample_n in (1, 2, 3, 4, 5):
        moves, seq = turnOffSwitches(sample_n)
        print(f"n={sample_n}: minMoves={moves}, toggles={seq}")
