
from functools import lru_cache

# ============================================================
# Configuration
# ============================================================

W, H = 16, 13
MAX_MOVES = 16
MAX_EDITS = 3

# Number of candidates retained at each generation.
BEAM_WIDTH = 80000

# Initial configuration: (x, y)
initial_cells = [
    [6,2], [2,3], [5,3], [7,3],
    [3,4], [4,4], [5,4], [6,4], [14,4],
    [13,5], [15,5],
    [9,6], [14,6],
    [2,7], [7,7], [8,7],
    [2,8], [3,8], [8,8],
    [2,9],
    [5,10], [6,10]
]

# Cells which must be dead at the end.
targets = [
    [14,4], [13,5], [15,5], [14,6]
]

# Restricted editing zone.
edit_zone = [
    [3,4], [4,4], [5,4], [6,4], [7,4],
    [3,5], [4,5], [5,5], [6,5], [7,5],
    [3,6], [4,6], [5,6], [6,6], [7,6],
    [3,7], [4,7], [5,7], [6,7], [7,7],
    [3,8], [4,8], [5,8], [6,8], [7,8]
]

# ============================================================
# Bitboard representation
# ============================================================

def bit(x, y):
    return 1 << (y * W + x)


initial_board = 0
for x, y in initial_cells:
    initial_board |= bit(x, y)

target_mask = 0
for x, y in targets:
    target_mask |= bit(x, y)

editable_bits = [bit(x, y) for x, y in edit_zone]

# Precompute the neighbors of every cell.
neighbors = []

for y in range(H):
    for x in range(W):
        mask = 0

        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                if dx == 0 and dy == 0:
                    continue

                nx, ny = x + dx, y + dy

                if 0 <= nx < W and 0 <= ny < H:
                    mask |= bit(nx, ny)

        neighbors.append(mask)


# ============================================================
# Conway's Game of Life
# ============================================================

@lru_cache(maxsize=500000)
def evolve(board):
    new_board = 0

    for i, neighbor_mask in enumerate(neighbors):
        count = (board & neighbor_mask).bit_count()
        alive = (board >> i) & 1

        # B3/S23
        if count == 3 or (alive and count == 2):
            new_board |= (1 << i)

    return new_board


def is_still_life(board):
    return evolve(board) == board


# ============================================================
# Evaluation function
# ============================================================

def evaluate(board):
    # Number of target cells already dead.
    dead_targets = 4 - (board & target_mask).bit_count()

    # How many cells would change in the next generation?
    unstable = (board ^ evolve(board)).bit_count()

    # Higher scores are better.
    return dead_targets * 1000 - unstable * 3


# ============================================================
# Beam search
#
# Each move:
#   1. Optionally edit ONE cell.
#   2. Advance one generation.
#
# State:
#   (board, edits_used, history)
# ============================================================

def search():

    beam = [
        (initial_board, 0, [])
    ]

    for move in range(1, MAX_MOVES + 1):

        candidates = {}

        for board, edits_used, history in beam:

            # Option A: No edit.
            new_board = evolve(board)

            new_history = history + [(move, None, None)]

            key = (new_board, edits_used)

            candidates[key] = new_history

            # Option B: Edit one cell.
            if edits_used < MAX_EDITS:

                for i, cell_bit in enumerate(editable_bits):

                    # Only make edits that actually change the cell.
                    if board & cell_bit:
                        edited_board = board & ~cell_bit
                        new_value = 0
                    else:
                        edited_board = board | cell_bit
                        new_value = 1

                    result = evolve(edited_board)

                    x, y = edit_zone[i]

                    new_history = history + [
                        (move, (x, y), new_value)
                    ]

                    key = (result, edits_used + 1)

                    if key not in candidates:
                        candidates[key] = new_history

        # Check whether any candidate satisfies the final conditions.
        if move == MAX_MOVES:

            for (board, edits_used), history in candidates.items():

                if (board & target_mask) == 0 and is_still_life(board):
                    print("\nSOLUTION FOUND!")
                    print("Moves:", move)
                    print("Edits used:", edits_used)

                    print("\nMove-by-move instructions:")

                    for m, coord, value in history:
                        if coord is None:
                            print(f"Move {m}: Advance without editing")
                        else:
                            action = "ALIVE" if value else "DEAD"
                            print(
                                f"Move {m}: Set cell {coord} to {action}, "
                                "then advance"
                            )

                    print("\nFinal board:")
                    print_board(board)

                    return board, history

        # Rank candidates and retain the best ones.
        ranked = []

        for (board, edits_used), history in candidates.items():
            score = evaluate(board)
            ranked.append(
                (score, board, edits_used, history)
            )

        ranked.sort(key=lambda item: item[0], reverse=True)

        beam = [
            (board, edits_used, history)
            for score, board, edits_used, history
            in ranked[:BEAM_WIDTH]
        ]

        print(
            f"Generation {move}: "
            f"{len(candidates)} unique candidates, "
            f"retaining {len(beam)}"
        )

    print("\nNo solution found within the search limits.")
    print("Try increasing BEAM_WIDTH.")

    return None


# ============================================================
# Display board
# ============================================================

def print_board(board):

    for y in range(H):
        row = ""

        for x in range(W):
            row += "#" if board & bit(x, y) else "."

        print(row)


# ============================================================
# Run
# ============================================================

if __name__ == "__main__":

    print("Initial board:")
    print_board(initial_board)

    print("\nStarting search...")

    result = search()
