<img width="1916" height="756" alt="Screenshot 2026-04-01 165956" src="https://github.com/user-attachments/assets/7956137e-e9b7-456b-9364-49f674982a52" /># Tetris (C Console)

A terminal-based Tetris clone written in C. Runs in the Windows console with keyboard input and automatic piece falling.

## Demo
<img width="1916" height="756" alt="Screenshot 2026-04-01 165956" src="https://github.com/user-attachments/assets/5a826d24-e636-4d3b-8cd1-9f90d0568994" />

## Features

- All 7 standard Tetris pieces (O, I, T, S, Z, J, L)
- Clockwise rotation with collision checking
- Hard drop
- Automatic line clearing

## Controls

| Key | Action |
|-----|--------|
| `A` | Move left |
| `D` | Move right |
| `R` | Rotate clockwise |
| `S` | Hard drop |
| `Q` | Quit |

## Build & Run

**Requirements:** Windows + Visual Studio (any recent version)

1. Clone the repo
2. Open Visual Studio and create a new **Empty C Project**
3. Add `main.c`, `board.c`, and `board.h` to the project
4. Press **Ctrl+F5** to build and run

> Note: This project uses `conio.h` and Windows console APIs, so it requires Windows and MSVC to compile.

## Project Structure
```
├── main.c      # Game loop and input handling
├── board.c     # Board logic, piece movement, rotation
└── board.h     # Structs, constants, function declarations
```

## Known Limitations

- Windows only (`conio.h` dependency)
- No score tracking yet
- No next-piece preview

## Planned Improvements

- Score system
- Increasing fall speed
- Next-piece preview
