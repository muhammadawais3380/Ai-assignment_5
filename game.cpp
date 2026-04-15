import copy

backtrack_calls = 0
backtrack_failures = 0

def print_board(board):
    for i in range(9):
        if i % 3 == 0 and i != 0:
            print("-" * 21)

        for j in range(9):
            if j % 3 == 0 and j != 0:
                print("|", end=" ")

            print(board[i][j] if board[i][j] != 0 else ".", end=" ")
        print()
    print()

def read_board(filename):
    board = []
    with open(filename, 'r') as f:
        for line in f:
            board.append([int(ch) for ch in line.strip()])
    return board

def get_neighbors(row, col):
    neighbors = set()
    for i in range(9):
        neighbors.add((row, i))
        neighbors.add((i, col))

    br, bc = row // 3, col // 3
    for i in range(br * 3, br * 3 + 3):
        for j in range(bc * 3, bc * 3 + 3):
            neighbors.add((i, j))

    neighbors.remove((row, col))
    return neighbors

def init_domains(board):
    domains = {}
    for i in range(9):
        for j in range(9):
            domains[(i, j)] = set(range(1, 10)) if board[i][j] == 0 else {board[i][j]}
    return domains

def ac3(domains):
    queue = [(xi, xj) for xi in domains for xj in get_neighbors(*xi)]

    while queue:
        xi, xj = queue.pop(0)
        if len(domains[xj]) == 1:
            val = next(iter(domains[xj]))
            if val in domains[xi]:
                domains[xi].remove(val)
                if len(domains[xi]) == 0:
                    return False
                for xk in get_neighbors(*xi):
                    if xk != xj:
                        queue.append((xk, xi))
    return True

def is_valid(board, row, col, num):
    for i in range(9):
        if board[row][i] == num or board[i][col] == num:
            return False

    br, bc = row // 3, col // 3
    for i in range(br * 3, br * 3 + 3):
        for j in range(bc * 3, bc * 3 + 3):
            if board[i][j] == num:
                return False

    return True

def solve(board, domains):
    global backtrack_calls, backtrack_failures
    backtrack_calls += 1

    for i in range(9):
        for j in range(9):
            if board[i][j] == 0:

                for value in domains[(i, j)]:
                    if is_valid(board, i, j, value):

                        board[i][j] = value
                        new_domains = copy.deepcopy(domains)
                        new_domains[(i, j)] = {value}

                        if ac3(new_domains):
                            if solve(board, new_domains):
                                return True

                        board[i][j] = 0

                backtrack_failures += 1
                return False

    return True

files = ["easy.txt", "medium.txt", "hard.txt", "veryhard.txt"]

for file in files:
    print(f"\n===== {file.upper()} =====")

    board = read_board(file)
    domains = init_domains(board)

    backtrack_calls = 0
    backtrack_failures = 0

    print("Initial Board:")
    print_board(board)

    if ac3(domains) and solve(board, domains):
        print("Solved Board:")
        print_board(board)
    else:
        print("No solution found.")

    print("Backtrack Calls:", backtrack_calls)
    print("Backtrack Failures:", backtrack_failures)
