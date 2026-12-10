# Learn By Game

A beginner-friendly C++ console application that makes early learning interactive through short activities in letters, numbers, and basic arithmetic.

> **Project status:** Educational prototype. The role menus are demonstrations, not secure authentication. Do not use this application to store real or sensitive information about children.

## Features

- **Student:** practice English letters, number words (0–9), addition, subtraction, and teacher-created exercises.
- **Teacher:** create custom exercises and review saved score records.
- **Parent:** look up score records by student name.
- **Progress:** earn 10 points for each correct answer; the latest saved score is restored when the same student name is used again.
- **Persistence:** teacher exercises and score records are stored locally in plain-text files.

## Requirements

- C++17-compatible compiler (GCC, Clang, or MSVC)
- CMake 3.16 or newer

## Build and run

### Linux / macOS

```bash
cmake -S . -B build
cmake --build build --parallel
./build/learn-by-game
```

### Windows (PowerShell)

```powershell
cmake -S . -B build
cmake --build build --config Release
./build/Release/learn-by-game.exe
```

You can also compile directly with GCC:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o learn-by-game
./learn-by-game
```

## Project structure

```text
.
├── .github/workflows/ci.yml
├── docs/
│   ├── PROJECT_OVERVIEW.md
│   └── TESTING.md
├── DataStore.h
├── Generators.h
├── Parent.h
├── Shared.h
├── Student.h
├── Teacher.h
├── main.cpp
├── CMakeLists.txt
├── CONTRIBUTING.md
├── CODE_OF_CONDUCT.md
├── SECURITY.md
└── LICENSE
```

## Data files

The program creates these files in its **current working directory**:

- `school_data.txt` — saved student score records.
- `exercises.txt` — teacher-created exercises.

Both are plain text and are not encrypted. Use fictional test data only. Back up or remove these files when appropriate; they are runtime data and should not be committed.

## Limitations and roadmap

This is a local console prototype. It does not provide real accounts, passwords, role authorization, cloud synchronization, encrypted storage, or verified parent-child relationships. A name is not a secure identity check. The current question bank is small and English-only.

Potential community contributions:

- Automated unit and integration tests.
- Reviewed, age-appropriate question packs and additional languages.
- Accessibility and usability improvements.
- More robust data formats, validation, and backup/restore.
- A graphical interface, if maintainers agree on the direction.

See [Project Overview](docs/PROJECT_OVERVIEW.md), [Testing](docs/TESTING.md), and [Contributing](CONTRIBUTING.md).

## Contributing

Issues and pull requests are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) and follow the [Code of Conduct](CODE_OF_CONDUCT.md).

## License

This project is released under the [MIT License](LICENSE).
