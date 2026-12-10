# Learn By Game

A small C++ console project for practicing English letters, numbers, and basic mathematics.

## Features

- Student menu for answering questions and collecting points.
- Teacher menu for creating exercises and viewing student scores.
- Parent menu for checking a student's latest score.
- Student scores and teacher exercises are saved in text files.

## Requirements

- C++ compiler (GCC or Clang)
- Make

## Build and run

```bash
make
make run
```

To remove the compiled program:

```bash
make clean
```

## Project structure

```text
.
├── include/       Header files
├── src/           C++ source files
├── Makefile
├── README.md
└── LICENSE
```

## Data files

The program creates `school_data.txt` for student scores and `teacher_exercises.txt` for exercises. These files are stored locally in plain text and are not encrypted.

The teacher, student, and parent menus are examples for a small console project. They are not secure user accounts, so do not store real or sensitive children's information in these files.

## License

MIT License.
