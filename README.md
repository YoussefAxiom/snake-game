# Snake Game (console)

A turn-based snake game in C++ that runs in the terminal: a board, a snake, food, and a score.

## What it does

- Draws a 20x15 board with a border, the snake (`O` head, `o` body) and the food (`*`).
- You give one move per turn: `w` up, `s` down, `a` left, `d` right, `q` to quit.
- Eating the food makes the snake one cell longer and adds one point.
- The game ends when the snake hits the wall or its own body. Turning straight back into itself is refused.
- When the snake fills the whole board you win.
- At the end it prints the final score, length and number of moves.

The game is turn-based on purpose: reading a key without pressing Enter needs a platform-specific library, and the point here was to keep it plain standard C++ that compiles anywhere.

## How to build and run

You need a C++ compiler. With g++:

```bash
g++ -std=c++17 main.cpp -o snake
./snake
```

## What I learned

- A `deque` is a good fit for the snake: add the new head at the front, remove the tail at the back.
- Keeping the board state as a list of positions and a `printBoard` function that asks "is this cell the head, the body or the food?".
- Collision checks: the walls first, then the body (the tail cell is free when the snake is not growing).
- Placing the food on a random free cell, and handling the case where there is no free cell left.

## Interview question

**How do you stop the snake from turning straight back into itself?**

Compare the requested move with the direction of the head and the cell behind it: if the new direction is the exact opposite of the current one, refuse the move and keep the old direction. Without that check the snake reverses into its own neck and the game ends on a legal-looking key press.

