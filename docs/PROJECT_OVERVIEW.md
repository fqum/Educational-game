# Project Overview

## Purpose

Learn By Game is a beginner-friendly C++ console application demonstrating interactive practice activities for early learners.

## Roles

- **Student:** practices generated questions and teacher-created exercises and earns points for correct answers.
- **Teacher:** creates exercises and reviews saved score records.
- **Parent:** looks up score records by student name.

These menus are demonstrations, not secure accounts. There is no password, identity verification, network service, or access control.

## Current architecture

- `main.cpp`: menus and navigation.
- `Shared.h`: exercise model and console input helpers.
- `Generators.h`: randomized letter, number, and arithmetic questions.
- `DataStore.h`: local persistence for exercises and scores.
- `Student.h`, `Teacher.h`, `Parent.h`: role-specific behavior.

## Local data

The application writes `school_data.txt` and `exercises.txt` in the current working directory. These are plain-text demonstration files. Do not store real student or sensitive data in them.

## Known limitations

- Console prototype; no graphical or web interface.
- Role selection is not authentication or authorization.
- Records are local, unencrypted, and not synchronized.
- Parent lookup by name is not reliable identity verification.
- Educational content is currently English-only and should be reviewed by educators before classroom use.

## Possible direction

Community improvements could include automated tests, reviewed multilingual question packs, accessibility, stronger identity and privacy design, and a graphical interface. Discuss major changes in an issue before implementation.
