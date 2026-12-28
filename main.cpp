// Snake Game (console)
// A turn-based snake on a small board: you give one move per turn,
// the snake eats the food, grows, and the game ends on a wall or on itself.

#include <deque>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

const int WIDTH = 20;
const int HEIGHT = 15;

struct Position {
    int row;
    int col;
};

bool samePosition(const Position &a, const Position &b) {
    return a.row == b.row && a.col == b.col;
}

bool onSnake(const deque<Position> &snake, const Position &cell, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        if (samePosition(snake[i], cell)) {
            return true;
        }
    }
    return false;
}

// Puts the food on a free cell. Returns {-1, -1} when the board is full.
Position placeFood(const deque<Position> &snake, mt19937 &rng) {
    vector<Position> free;
    for (int row = 0; row < HEIGHT; ++row) {
        for (int col = 0; col < WIDTH; ++col) {
            Position cell{row, col};
            if (!onSnake(snake, cell, snake.size())) {
                free.push_back(cell);
            }
        }
    }
    if (free.empty()) {
        return Position{-1, -1};
    }
    uniform_int_distribution<size_t> pick(0, free.size() - 1);
    return free[pick(rng)];
}

void printBoard(const deque<Position> &snake, const Position &food, int score, int moves) {
    for (int row = -1; row <= HEIGHT; ++row) {
        for (int col = -1; col <= WIDTH; ++col) {
            if (row == -1 || row == HEIGHT || col == -1 || col == WIDTH) {
                cout << '#';
                continue;
            }

            Position cell{row, col};
            if (samePosition(cell, snake.front())) {
                cout << 'O'; // head
            } else if (onSnake(snake, cell, snake.size())) {
                cout << 'o'; // body
            } else if (samePosition(cell, food)) {
                cout << '*'; // food
            } else {
                cout << ' ';
            }
        }
        cout << "\n";
    }
    cout << "Score: " << score << "   Length: " << snake.size()
         << "   Moves: " << moves << "\n";
}

int main() {
    cout << "Snake Game\n";
    cout << "==========\n\n";
    cout << "The snake starts in the middle. Every turn you give one move:\n";
    cout << "  w = up, s = down, a = left, d = right, q = quit\n";
    cout << "Eat '*' to grow. Hitting a wall or your own body ends the game.\n\n";

    deque<Position> snake;
    snake.push_back(Position{HEIGHT / 2, WIDTH / 2});

    mt19937 rng(random_device{}());
    Position food = placeFood(snake, rng);

    int score = 0;
    int moves = 0;
    char direction = 'd';

    while (true) {
        printBoard(snake, food, score, moves);

        cout << "\nMove (w/a/s/d, q to quit): ";
        string line;
        if (!getline(cin, line) || line.empty()) {
            cout << "No move given, game over.\n";
            break;
        }

        char move = line[0];
        if (move == 'q') {
            cout << "You quit.\n";
            break;
        }
        if (move != 'w' && move != 'a' && move != 's' && move != 'd') {
            cout << "Unknown move, try w, a, s, d or q.\n";
            continue;
        }
        bool reversing = (move == 'w' && direction == 's') ||
                         (move == 's' && direction == 'w') ||
                         (move == 'a' && direction == 'd') ||
                         (move == 'd' && direction == 'a');
        if (reversing) {
            cout << "You cannot turn back into yourself.\n";
            continue;
        }

        direction = move;
        Position head = snake.front();
        if (move == 'w') {
            head.row -= 1;
        } else if (move == 's') {
            head.row += 1;
        } else if (move == 'a') {
            head.col -= 1;
        } else {
            head.col += 1;
        }

        if (head.row < 0 || head.row >= HEIGHT || head.col < 0 || head.col >= WIDTH) {
            cout << "\nYou hit the wall. Game over.\n";
            break;
        }

        bool eating = samePosition(head, food);
        // The tail moves away this turn unless the snake is growing.
        size_t bodyToCheck = eating ? snake.size() : snake.size() - 1;
        if (onSnake(snake, head, bodyToCheck)) {
            cout << "\nYou ran into yourself. Game over.\n";
            break;
        }

        snake.push_front(head);
        ++moves;
        if (eating) {
            ++score;
            food = placeFood(snake, rng);
            if (food.row == -1) {
                cout << "\nYou filled the whole board. You win!\n";
                break;
            }
        } else {
            snake.pop_back();
        }
    }

    cout << "\nFinal score: " << score << "   Length: " << snake.size()
         << "   Moves: " << moves << "\n";
    return 0;
}
