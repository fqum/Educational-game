# Contributing

Thank you for considering a contribution to Learn By Game.

## Before you start

1. Read the [README](README.md) and [Project Overview](docs/PROJECT_OVERVIEW.md).
2. Search existing issues before opening a new one.
3. For a larger change, open an issue first to discuss the proposal.

## Development requirements

- C++17-compatible compiler (GCC, Clang, or MSVC)
- CMake 3.16 or newer
- Git

## Build and test

```bash
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Pull requests

- Keep changes focused and explain the problem they solve.
- Use clear commit messages.
- Add or update tests for behavior changes.
- Update documentation when commands, behavior, or structure changes.
- Fix compiler warnings introduced by your changes.
- Never commit build output or real student information.

## Educational content

Questions should be age-appropriate, unambiguous, and factually correct. Include the subject and expected answer. Avoid collecting personal information about children.
