# XO Project for ENG Shahd

A Tic-Tac-Toe (X-O) game written in C++ with an SFML 3 graphical interface. It was built for the Object-Oriented Programming course (Project 3) and demonstrates encapsulation, inheritance, polymorphism, abstraction and the Strategy design pattern.

## Features

- Two game modes: **Player vs Player** and **Player vs Computer**
- Three computer difficulty levels:
  - **Easy**: random moves
  - **Medium**: wins when it can, blocks the opponent, otherwise plays randomly
  - **Hard**: Minimax (the computer never loses)
- Choose to play as **X** or **O**
- Choose who moves first (you or the computer)
- Score tracking across rounds (wins, losses, draws)
- **New Round** and **Reset Score** buttons (keyboard shortcut: `R` for a new round)
- Invalid moves (occupied or out-of-range cells) are rejected
- Separate test project covering all win and draw conditions

## Requirements

| Item | Version |
|---|---|
| Operating system | Windows 10 / 11 (64-bit) |
| IDE | Visual Studio 2022 or newer, with the **Desktop development with C++** workload |
| C++ standard | C++17 or newer (the project is set to C++20) |
| Library | [SFML 3.1.0](https://www.sfml-dev.org/download/) for **Visual C++ 17 (2022) - 64-bit** |
| Font | `segoeui.ttf` or `arial.ttf` from `C:\Windows\Fonts` (present on a standard Windows install) |

## Setting up SFML

1. Download **SFML 3.1.0 (Visual C++ 17 - 64-bit)** from sfml-dev.org and extract it somewhere permanent, for example `C:\SFML`.
2. Open `XO Project.slnx` in Visual Studio.
3. Right-click the **XO Project** project, choose **Properties**, and set **Configuration: All Configurations** and **Platform: x64**.
4. Set the following paths (replace `C:\SFML` with your SFML folder):

| Setting | Value |
|---|---|
| C/C++ > General > Additional Include Directories | `C:\SFML\include` |
| Linker > General > Additional Library Directories | `C:\SFML\lib` |

5. Under **Linker > Input > Additional Dependencies**:
   - **Debug:** `sfml-graphics-d.lib;sfml-window-d.lib;sfml-system-d.lib`
   - **Release:** `sfml-graphics.lib;sfml-window.lib;sfml-system.lib`
6. Copy the DLL files from `C:\SFML\bin` into the folder that contains `XO Project.exe` (by default `x64\Debug`, next to the `.slnx` file). Debug builds need the `-d` DLLs, Release builds need the others.

### Optional: hide the console window

In **Linker > System** set **SubSystem** to `Windows (/SUBSYSTEM:WINDOWS)`, and in **Linker > Advanced** set **Entry Point** to `mainCRTStartup`.

## Build and run the game

1. In Visual Studio set the configuration to **Debug** and the platform to **x64**.
2. Right-click **XO Project** and choose **Set as Startup Project**.
3. Build with `Ctrl + Shift + B`.
4. Run with `Ctrl + F5`.

If you see an error such as `sfml-window-d-3.dll was not found`, the SFML DLLs are not next to the executable (see step 6 above).

## How to play

| Action | How |
|---|---|
| Choose the mode | Click **Player vs Player** or **Player vs Computer** |
| Choose difficulty | Open the **Difficulty** list and pick Easy, Medium or Hard |
| Choose your mark | Click **X** or **O** next to *Play as* |
| Choose who starts | Click **Me** or **Computer** next to *First move* |
| Place a mark | Click an empty cell |
| New round | Click **New Round** or press `R` |
| Reset the score | Click **Reset Score** |

Changing the mode, difficulty, mark or first player starts a fresh game and resets the score.

## Running the tests

The tests live in a separate project, **XO Tests**, so the game and the tests can each have their own `main`.

1. Right-click **XO Tests** and choose **Set as Startup Project**.
2. Make sure the configuration is **Debug** and the platform is **x64** (`assert` is disabled in Release builds).
3. Press `Ctrl + F5`.

Expected output ends with:

```
All 18 tests passed.
```

The tests cover:

- Winning on every row, column and both diagonals
- Draw detection, empty board, and board reset
- Rejection of occupied and out-of-range moves
- `RandomStrategy` always choosing an empty cell
- `MediumStrategy` taking a winning move and blocking the opponent
- `MinimaxStrategy` taking a winning move and never losing against random play (50 games)

The tests only need the logic files (`Board`, `Strategy`, `RandomStrategy`, `MediumStrategy`, `MinimaxStrategy`). They do not need SFML.

## Project structure

```
XO Project
├── Core
│   ├── Board.h / Board.cpp            grid, move validation, win/draw detection
│   └── Game.h / Game.cpp              turns, score, rounds
├── Players
│   ├── Player.h                       abstract base class
│   ├── HumanPlayer.h / .cpp           move comes from the mouse
│   └── ComputerPlayer.h / .cpp        move comes from a Strategy
├── Strategies
│   ├── Strategy.h                     interface
│   ├── RandomStrategy.h / .cpp        Easy
│   ├── MediumStrategy.h / .cpp        Medium
│   └── MinimaxStrategy.h / .cpp       Hard
├── UI
│   └── GameUI.h / GameUI.cpp          SFML window, drawing and mouse input
└── XO Project.cpp                     entry point

XO Tests
└── XO Tests.cpp                       18 assert-based tests
```

## Design overview

The program is split into three layers. Each layer only knows about the layer below it.

1. **Core:** the rules of the game. It has no knowledge of graphics or of who is playing.
2. **Players and strategies:** who is playing and how the computer decides its move.
3. **UI:** draws the state of the game and forwards mouse clicks to `Game`.

### OOP concepts used

| Concept | Where |
|---|---|
| Encapsulation | `Board::grid` is private and can only change through `placeMark()` and `clearCell()`; `Game` keeps its score and turn state private |
| Inheritance | `HumanPlayer` and `ComputerPlayer` extend `Player` |
| Abstraction | `Player` and `Strategy` are abstract (pure virtual functions) |
| Polymorphism | `Game` calls `chooseMove()` on a `Player` without knowing whether it is human or computer |
| Strategy pattern | `ComputerPlayer` receives any `Strategy`, so difficulty changes without modifying the class |
| Composition | `Game` owns a `Board` and two `Player` objects (smart pointers) |
| Separation of concerns | `Core` and `Strategies` compile and run without SFML |
| Exception-free error handling | Invalid moves return `false` and leave the board unchanged |

### Minimax in brief

For every empty cell the computer places its mark, simulates every possible reply recursively until the game ends, then undoes the move. Terminal positions are scored `10 - depth` for a computer win, `depth - 10` for a loss and `0` for a draw, so faster wins and slower losses are preferred. The computer plays the cell with the highest score.

## Documentation

- UML class diagram: see the PlantUML source and exported image delivered with the project.
- Minimax explanation: see the report.

## Authors

Course: Object-Oriented Programming. Project 3: Tic-Tac-Toe (X-O).

Add the names of the team members here before submitting.# XO Project for ENG Shahd

A Tic-Tac-Toe (X-O) game written in C++ with an SFML 3 graphical interface. It was built for the Object-Oriented Programming course (Project 3) and demonstrates encapsulation, inheritance, polymorphism, abstraction and the Strategy design pattern.

## Features

- Two game modes: **Player vs Player** and **Player vs Computer**
- Three computer difficulty levels:
  - **Easy**: random moves
  - **Medium**: wins when it can, blocks the opponent, otherwise plays randomly
  - **Hard**: Minimax (the computer never loses)
- Choose to play as **X** or **O**
- Choose who moves first (you or the computer)
- Score tracking across rounds (wins, losses, draws)
- **New Round** and **Reset Score** buttons (keyboard shortcut: `R` for a new round)
- Invalid moves (occupied or out-of-range cells) are rejected
- Separate test project covering all win and draw conditions

## Requirements

| Item | Version |
|---|---|
| Operating system | Windows 10 / 11 (64-bit) |
| IDE | Visual Studio 2022 or newer, with the **Desktop development with C++** workload |
| C++ standard | C++17 or newer (the project is set to C++20) |
| Library | [SFML 3.1.0](https://www.sfml-dev.org/download/) for **Visual C++ 17 (2022) - 64-bit** |
| Font | `segoeui.ttf` or `arial.ttf` from `C:\Windows\Fonts` (present on a standard Windows install) |

## Setting up SFML

1. Download **SFML 3.1.0 (Visual C++ 17 - 64-bit)** from sfml-dev.org and extract it somewhere permanent, for example `C:\SFML`.
2. Open `XO Project.slnx` in Visual Studio.
3. Right-click the **XO Project** project, choose **Properties**, and set **Configuration: All Configurations** and **Platform: x64**.
4. Set the following paths (replace `C:\SFML` with your SFML folder):

| Setting | Value |
|---|---|
| C/C++ > General > Additional Include Directories | `C:\SFML\include` |
| Linker > General > Additional Library Directories | `C:\SFML\lib` |

5. Under **Linker > Input > Additional Dependencies**:
   - **Debug:** `sfml-graphics-d.lib;sfml-window-d.lib;sfml-system-d.lib`
   - **Release:** `sfml-graphics.lib;sfml-window.lib;sfml-system.lib`
6. Copy the DLL files from `C:\SFML\bin` into the folder that contains `XO Project.exe` (by default `x64\Debug`, next to the `.slnx` file). Debug builds need the `-d` DLLs, Release builds need the others.

### Optional: hide the console window

In **Linker > System** set **SubSystem** to `Windows (/SUBSYSTEM:WINDOWS)`, and in **Linker > Advanced** set **Entry Point** to `mainCRTStartup`.

## Build and run the game

1. In Visual Studio set the configuration to **Debug** and the platform to **x64**.
2. Right-click **XO Project** and choose **Set as Startup Project**.
3. Build with `Ctrl + Shift + B`.
4. Run with `Ctrl + F5`.

If you see an error such as `sfml-window-d-3.dll was not found`, the SFML DLLs are not next to the executable (see step 6 above).

## How to play

| Action | How |
|---|---|
| Choose the mode | Click **Player vs Player** or **Player vs Computer** |
| Choose difficulty | Open the **Difficulty** list and pick Easy, Medium or Hard |
| Choose your mark | Click **X** or **O** next to *Play as* |
| Choose who starts | Click **Me** or **Computer** next to *First move* |
| Place a mark | Click an empty cell |
| New round | Click **New Round** or press `R` |
| Reset the score | Click **Reset Score** |

Changing the mode, difficulty, mark or first player starts a fresh game and resets the score.

## Running the tests

The tests live in a separate project, **XO Tests**, so the game and the tests can each have their own `main`.

1. Right-click **XO Tests** and choose **Set as Startup Project**.
2. Make sure the configuration is **Debug** and the platform is **x64** (`assert` is disabled in Release builds).
3. Press `Ctrl + F5`.

Expected output ends with:

```
All 18 tests passed.
```

The tests cover:

- Winning on every row, column and both diagonals
- Draw detection, empty board, and board reset
- Rejection of occupied and out-of-range moves
- `RandomStrategy` always choosing an empty cell
- `MediumStrategy` taking a winning move and blocking the opponent
- `MinimaxStrategy` taking a winning move and never losing against random play (50 games)

The tests only need the logic files (`Board`, `Strategy`, `RandomStrategy`, `MediumStrategy`, `MinimaxStrategy`). They do not need SFML.

## Project structure

```
XO Project
├── Core
│   ├── Board.h / Board.cpp            grid, move validation, win/draw detection
│   └── Game.h / Game.cpp              turns, score, rounds
├── Players
│   ├── Player.h                       abstract base class
│   ├── HumanPlayer.h / .cpp           move comes from the mouse
│   └── ComputerPlayer.h / .cpp        move comes from a Strategy
├── Strategies
│   ├── Strategy.h                     interface
│   ├── RandomStrategy.h / .cpp        Easy
│   ├── MediumStrategy.h / .cpp        Medium
│   └── MinimaxStrategy.h / .cpp       Hard
├── UI
│   └── GameUI.h / GameUI.cpp          SFML window, drawing and mouse input
└── XO Project.cpp                     entry point

XO Tests
└── XO Tests.cpp                       18 assert-based tests
```

## Design overview

The program is split into three layers. Each layer only knows about the layer below it.

1. **Core:** the rules of the game. It has no knowledge of graphics or of who is playing.
2. **Players and strategies:** who is playing and how the computer decides its move.
3. **UI:** draws the state of the game and forwards mouse clicks to `Game`.

### OOP concepts used

| Concept | Where |
|---|---|
| Encapsulation | `Board::grid` is private and can only change through `placeMark()` and `clearCell()`; `Game` keeps its score and turn state private |
| Inheritance | `HumanPlayer` and `ComputerPlayer` extend `Player` |
| Abstraction | `Player` and `Strategy` are abstract (pure virtual functions) |
| Polymorphism | `Game` calls `chooseMove()` on a `Player` without knowing whether it is human or computer |
| Strategy pattern | `ComputerPlayer` receives any `Strategy`, so difficulty changes without modifying the class |
| Composition | `Game` owns a `Board` and two `Player` objects (smart pointers) |
| Separation of concerns | `Core` and `Strategies` compile and run without SFML |
| Exception-free error handling | Invalid moves return `false` and leave the board unchanged |

### Minimax in brief

For every empty cell the computer places its mark, simulates every possible reply recursively until the game ends, then undoes the move. Terminal positions are scored `10 - depth` for a computer win, `depth - 10` for a loss and `0` for a draw, so faster wins and slower losses are preferred. The computer plays the cell with the highest score.

## Documentation

- UML class diagram: see the PlantUML source and exported image delivered with the project.
- Minimax explanation: see the report.

## Authors

Course: Object-Oriented Programming. Project 3: Tic-Tac-Toe (X-O).

Add the names of the team members here before submitting.
