# Project Overview

## Purpose

Learn By Game is a beginner-friendly C++ console application demonstrating interactive learning activities for early learners.

## User workflows

- **Student:** practices generated questions and teacher-created exercises, earning points for correct answers.
- **Teacher:** creates exercises and reviews each student's latest saved score.
- **Parent:** looks up the latest saved score by student name.

These are demonstration menus, not secure accounts. There is no password, identity verification, or role authorization.

## Repository layout

- `include/learn_by_game/`: public declarations for exercises, input, persistence, generators, and user roles.
- `src/`: implementations and the console application entry point.
- `tests/`: dependency-free automated tests for core logic and local persistence.
- `docs/`: project and testing guidance.

## Architecture

The console entry point coordinates the role workflows. Student, teacher, and parent behavior is separated into individual classes. Question generation and file persistence are independent modules, allowing them to be tested without driving the menus.

## Runtime data

The application creates a `data/` folder in the current working directory:

- `student_scores.txt`: append-only score history.
- `teacher_exercises.txt`: teacher-created exercises.

The report view presents the latest score per student name. Name matching is case-insensitive but is not identity verification.

## Known limitations and safety

- This is a local console prototype, not a school-management system.
- Role selection is not authentication or authorization.
- Data files are plain text, unencrypted, and stored on one computer.
- Parent lookup by name does not prove a family relationship.
- The educational question bank is small and English-only.
- There is no accessibility or educator-reviewed curriculum process yet.

Never use real or sensitive information about children with this version. Any future deployment in an educational setting requires a dedicated privacy, security, safeguarding, and educator review.

## Possible community contributions

Automated tests, reviewed question packs, additional languages, accessibility improvements, robust data import/export, and future interface improvements are welcome. Discuss major changes in an issue before implementation.
