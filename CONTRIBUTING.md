# Contributing

Thanks for considering a contribution!

## Before you start

1. Read the [README](README.md) and [Project Overview](docs/PROJECT_OVERVIEW.md).
2. Search existing issues before opening a new one.
3. For larger changes, open an issue first to discuss the proposal.

## Development setup

- C++17-compatible compiler (GCC, Clang, or MSVC)
- CMake 3.16 or newer
- Git

Build locally:

```bash
cmake -S . -B build
cmake --build build --parallel
./build/learn-by-game
```

## Pull requests

- Keep changes focused and explain the problem they solve.
- Use clear commit messages.
- Update documentation when behavior or setup changes.
- Build with warnings enabled and test affected flows.
- Never commit build output or real student information.

## Educational content

Questions should be age-appropriate, unambiguous, and factually correct. Include the subject and expected answer. Avoid collecting personal information about children.
