# Learn By Game

**Learn By Game** is an open-source C++ console application that makes early learning interactive through short activities in English letters, numbers, and basic arithmetic.

> **Project status:** Educational prototype. Teacher, student, and parent menus are demonstration workflows, not secure accounts. Do not store real or sensitive information about children.

## Features

- **Student practice:** letters, number words (0–9), addition, subtraction, and teacher-created exercises.
- **Teacher tools:** create exercises and review each student's latest saved score.
- **Parent view:** look up the latest saved progress by student name.
- **Progress:** earn 10 points for each correct answer; returning students resume from their latest saved score.
- **Local persistence:** scores and teacher-created exercises survive application restarts.
- **Input validation:** menu choices are checked, and names/questions can contain spaces.

## Requirements

- C++17-compatible compiler (GCC, Clang, or MSVC)
- CMake 3.16 or newer

## Build, test, and run

### Linux / macOS

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/learn-by-game
```

### Windows (PowerShell)

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/Release/learn-by-game.exe
```

### Direct GCC build

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include src/*.cpp -o learn-by-game
./learn-by-game
```

## Project structure

```text
.
├── .github/workflows/ci.yml
├── docs/
├── include/learn_by_game/
│   ├── data_store.hpp
│   ├── exercise.hpp
│   ├── input.hpp
│   ├── parent.hpp
│   ├── question_generators.hpp
│   ├── student.hpp
│   └── teacher.hpp
├── src/
│   ├── data_store.cpp
│   ├── input.cpp
│   ├── main.cpp
│   ├── parent.cpp
│   ├── question_generators.cpp
│   ├── student.cpp
│   └── teacher.cpp
├── tests/test_core.cpp
├── CMakeLists.txt
├── CONTRIBUTING.md
├── CODE_OF_CONDUCT.md
├── SECURITY.md
└── LICENSE
```

## Local data and privacy

At runtime, the application creates a `data/` directory in the current working directory:

- `data/student_scores.txt` — append-only score history.
- `data/teacher_exercises.txt` — teacher-created exercises.

These files are plain text, not encrypted, and not suitable for real student records. The parent lookup is based only on a name and is not identity verification. Use fictional data only. The data directory is excluded from Git.

## Architecture

Application interfaces are declared in `include/learn_by_game/` and implemented in `src/`. The data store and question generators are independent of the console menus, which makes core behavior easier to test and extend.

See [Project Overview](docs/PROJECT_OVERVIEW.md), [Testing](docs/TESTING.md), and [Contributing](CONTRIBUTING.md).

## Current limitations

This is a local console prototype. It does not include authentication, role-based access control, encryption, cloud synchronization, a graphical interface, or educator-reviewed multilingual curriculum. The project should not be deployed in a school environment or used with identifiable children's data in its current form.

## Contributing

Contributions are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) and follow the [Code of Conduct](CODE_OF_CONDUCT.md).

## License

Released under the [MIT License](LICENSE).
