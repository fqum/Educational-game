# Testing

## Automated tests

Configure and run the test suite:

```bash
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The current test executable checks:

- Case-insensitive answer matching and surrounding whitespace.
- Randomized addition, subtraction, letter, and number question ranges.
- Score history persistence and latest-score aggregation.
- Persistence of exercise subjects, questions, and answers containing spaces.

## Manual application checks

Use fictional student names and data only.

### Main menu

- [ ] Select each role and return to the main menu.
- [ ] Enter letters, blank input, and out-of-range numbers at numeric prompts.
- [ ] Exit cleanly.

### Student

- [ ] Use a name containing spaces.
- [ ] Practice all four generated question types.
- [ ] Confirm correct answers add 10 points and incorrect answers do not.
- [ ] Save progress, restart, and confirm the latest score is restored.
- [ ] Complete a teacher-created exercise.

### Teacher

- [ ] Create an exercise whose subject, question, and answer contain spaces.
- [ ] Restart and confirm the exercise remains available.
- [ ] Confirm reports show one latest score per student name.

### Parent

- [ ] Look up a student with saved progress.
- [ ] Try the same name with different capitalization.
- [ ] Look up a name with no saved progress.

## Data isolation

The automated storage test uses a temporary directory and removes it when complete. The real application writes to a local `data/` directory, which is ignored by Git.
