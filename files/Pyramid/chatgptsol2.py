
# ============================================================
# Conway's Game of Life: constrained 16-move search
# Board: 16 x 13
# Rules: B3/S23
# Maximum edits: 5
# Maximum moves: 16
# ============================================================

from collections import defaultdict

WIDTH = 16
HEIGHT = 13
CELLS = WIDTH * HEIGHT

MAX_MOVES = 16
MAX_EDITS = 5

BEAM_WIDTH = 20000

ALL = (1 << CELLS) - 1

# ------------------------------------------------------------
# Coordinate conversion
# ------------------------------------------------------------

def bit(x, y):
    return 1 << (y * WIDTH + x)


def encode(cells):
    result = 0
    for x, y in cells:
        result |= bit(x, y)
    return result


def decode(board):
    return [
        (x, y)
        for y in range(HEIGHT)
        for x in range(WIDTH)
        if board & bit(x, y)
    ]


# ------------------------------------------------------------
# Initial configuration
# ------------------------------------------------------------

initial_cells = [
    [6, 2],
    [2, 3], [5, 3], [7, 3],
    [3, 4], [4, 4], [5, 4], [6, 4],
    [14, 4],
    [13, 5], [15, 5],
    [9, 6], [14, 6],
    [2, 7], [7, 7], [8, 7],
    [2, 8], [3, 8], [8, 8],
    [2, 9],
    [5, 10], [6, 10]
]

initial_board = encode(initial_cells)


# ------------------------------------------------------------
# Restricted editing zone
# ------------------------------------------------------------

edit_zone = [
    (x, y)
    for y in range(4, 9)
    for x in range(3, 8)
]

EDIT_BITS = [(x, y, bit(x, y)) for x, y in edit_zone]


# ------------------------------------------------------------
# Target cells: all must be dead
# ------------------------------------------------------------

target_cells = [
    (14, 4),
    (13, 5),
    (15, 5),
    (14, 6)
]

TARGET_MASK = encode(target_cells)


# ------------------------------------------------------------
# Bitboard shifts
# ------------------------------------------------------------

LEFT_COL = sum(bit(0, y) for y in range(HEIGHT))
RIGHT_COL = sum(bit(WIDTH - 1, y) for y in range(HEIGHT))

NOT_LEFT = ALL ^ LEFT_COL
NOT_RIGHT = ALL ^ RIGHT_COL


def neighbors(board):
    """Return the eight neighbor bitboards."""

    return [
        board >> WIDTH,
        (board << WIDTH) & ALL,

        (board & NOT_RIGHT) << 1,
        (board & NOT_LEFT) >> 1,

        (board & NOT_RIGHT) >> (WIDTH - 1),
        (board & NOT_LEFT) >> (WIDTH + 1),

        ((board & NOT_RIGHT) << (WIDTH + 1)) & ALL,
        ((board & NOT_LEFT) << (WIDTH - 1)) & ALL,
    ]


# ------------------------------------------------------------
# Fast bit-parallel Game of Life
# ------------------------------------------------------------

def next_generation(board):

    ones = 0
    twos = 0
    fours = 0
    eights = 0

    # Binary addition of all eight neighbor bitboards.
    for n in neighbors(board):

        carry1 = ones & n
        ones ^= n

        carry2 = twos & carry1
        twos ^= carry1

        carry4 = fours & carry2
        fours ^= carry2

        eights ^= carry4

    # Identify cells with exactly 2 or 3 neighbors.
    not_ones = ALL ^ ones
    not_fours = ALL ^ fours
    not_eights = ALL ^ eights

    exactly_two = (
        not_ones & twos & not_fours & not_eights
    )

    exactly_three = (
        ones & twos & not_fours & not_eights
    )

    # B3/S23
    survivors = board & exactly_two
    births = exactly_three

    return (survivors | births) & ALL


# ------------------------------------------------------------
# Final condition
# ------------------------------------------------------------

def is_solution(board):

    # All four target cells must be dead.
    if board & TARGET_MASK:
        return False

    # Still life: next generation must be identical.
    return next_generation(board) == board


# ------------------------------------------------------------
# Heuristic scoring
# ------------------------------------------------------------

def score(board, edits_used):

    next_board = next_generation(board)

    # Number of target cells still alive.
    target_alive = (board & TARGET_MASK).bit_count()

    # Number of target cells alive in the next generation.
    next_target_alive = (
        next_board & TARGET_MASK
    ).bit_count()

    # Number of cells that would change next generation.
    instability = (board ^ next_board).bit_count()

    # Lower score is better.
    return (
        target_alive * 10000
        + next_target_alive * 1000
        + instability
        + edits_used * 0.1
    )


# ------------------------------------------------------------
# Display board
# ------------------------------------------------------------

def print_board(board):

    print("   " + "".join(str(x // 10) for x in range(WIDTH)))
    print("   " + "".join(str(x % 10) for x in range(WIDTH)))

    for y in range(HEIGHT):
        row = ""

        for x in range(WIDTH):
            if board & bit(x, y):
                row += "#"
            else:
                row += "."

        print(f"{y:2} {row}")


# ------------------------------------------------------------
# Beam search
# ------------------------------------------------------------

def search():

    # Each state:
    # (board, edits_used, history)
    #
    # History contains one action for each move.

    beam = [
        (initial_board, 0, [])
    ]

    for move in range(1, MAX_MOVES + 1):

        candidates = {}

        for board, edits_used, history in beam:

            # Option 1: no edit, just advance.
            new_board = next_generation(board)

            new_history = history + [
                {
                    "move": move,
                    "action": "Advance without editing"
                }
            ]

            key = (new_board, edits_used)

            if key not in candidates:
                candidates[key] = (
                    new_board,
                    edits_used,
                    new_history
                )

            # Option 2: edit one cell, then advance.
            if edits_used < MAX_EDITS:

                for x, y, cell_bit in EDIT_BITS:

                    # Toggle the selected cell.
                    edited_board = board ^ cell_bit

                    # Advance one generation.
                    new_board = next_generation(edited_board)

                    new_history = history + [
                        {
                            "move": move,
                            "action": "Edit and advance",
                            "coordinate": (x, y),
                            "operation": (
                                "Make dead"
                                if board & cell_bit
                                else "Make alive"
                            )
                        }
                    ]

                    key = (new_board, edits_used + 1)

                    if key not in candidates:
                        candidates[key] = (
                            new_board,
                            edits_used + 1,
                            new_history
                        )

        # Check all candidates before trimming the beam.
        for board, edits_used, history in candidates.values():

            if is_solution(board):

                print("\n================================")
                print("SOLUTION FOUND!")
                print("================================")

                print("Moves used:", move)
                print("Edits used:", edits_used)

                print("\nMove sequence:")

                for item in history:
                    print(item)

                # A still life remains unchanged.
                # Fill remaining moves with normal advances.
                if move < MAX_MOVES:
                    print(
                        "\nRemaining moves can be "
                        "normal advances without editing."
                    )

                    for m in range(move + 1, MAX_MOVES + 1):
                        print(
                            f"Move {m}: Advance without editing"
                        )

                print("\nFinal board:")
                print_board(board)

                print("\nFinal alive coordinates:")
                print(decode(board))

                return True

        # Keep only the best candidates.
        ranked = sorted(
            candidates.values(),
            key=lambda state: score(
                state[0], state[1]
            )
        )

        beam = ranked[:BEAM_WIDTH]

        print(
            f"Move {move}: "
            f"{len(candidates)} unique candidates, "
            f"retaining {len(beam)}"
        )

    print("\nNo solution found within the beam search.")
    print("Try increasing BEAM_WIDTH.")

    return False


# ------------------------------------------------------------
# Run
# ------------------------------------------------------------

if __name__ == "__main__":
    search()
