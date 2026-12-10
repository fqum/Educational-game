#include "DataStore.h"
#include "Input.h"
#include "Parent.h"
#include "QuestionGenerators.h"
#include "Student.h"
#include "Teacher.h"

#include <iostream>
#include <vector>

void teacherMenu(const DataStore& store) {
    Teacher teacher(readLine("Teacher name: "), store);

    while (true) {
        std::cout << "\nWelcome, " << teacher.getName() << "!\n";
        std::cout << "1. Create an exercise\n";
        std::cout << "2. View student reports\n";
        std::cout << "3. Log out\n";

        const int choice = readInteger("Choose: ", 1, 3);

        if (choice == 1) {
            const Exercise exercise = teacher.createExercise();

            if (store.saveExercise(exercise)) {
                std::cout << "Exercise saved successfully.\n";
            } else {
                std::cout << "The exercise could not be saved.\n";
            }
            pauseForEnter();
        } else if (choice == 2) {
            teacher.viewStudentReports();
            pauseForEnter();
        } else {
            return;
        }
    }
}

void studentMenu(const DataStore& store) {
    Student student(readLine("Student name: "), store);
    MathGenerator math;
    LetterGenerator letters;
    NumberGenerator numbers;

    while (true) {
        std::cout << "\nStudent: " << student.getName()
                  << " | Score: " << student.getScore() << '\n';
        std::cout << "1. Practice English letters\n";
        std::cout << "2. Practice numbers\n";
        std::cout << "3. Practice mathematics\n";
        std::cout << "4. Teacher exercises\n";
        std::cout << "5. Save and log out\n";

        const int choice = readInteger("Choose: ", 1, 5);

        if (choice == 1) {
            student.practice(letters.getQuestion());
        } else if (choice == 2) {
            student.practice(numbers.getQuestion());
        } else if (choice == 3) {
            const int operation = readInteger("1. Addition  2. Subtraction: ", 1, 2);

            if (operation == 1) {
                student.practice(math.getAdditionQuestion());
            } else {
                student.practice(math.getSubtractionQuestion());
            }
        } else if (choice == 4) {
            const std::vector<Exercise> exercises = store.loadExercises();

            if (exercises.empty()) {
                std::cout << "No teacher exercises are available yet.\n";
            } else {
                for (std::size_t i = 0; i < exercises.size(); ++i) {
                    std::cout << i + 1 << ". " << exercises[i].type
                              << " - " << exercises[i].question << '\n';
                }

                const int selected = readInteger(
                    "Choose an exercise (0 to cancel): ", 0,
                    static_cast<int>(exercises.size()));

                if (selected > 0) {
                    student.practice(exercises[static_cast<std::size_t>(selected - 1)]);
                }
            }
        } else {
            if (student.saveProgress()) {
                std::cout << "Your progress has been saved.\n";
            } else {
                std::cout << "Your progress could not be saved.\n";
            }
            pauseForEnter();
            return;
        }

        pauseForEnter();
    }
}

int main() {
    const DataStore store;

    while (true) {
        std::cout << "\n==============================\n";
        std::cout << "        LEARN BY GAME\n";
        std::cout << "==============================\n";
        std::cout << "1. Teacher\n";
        std::cout << "2. Student\n";
        std::cout << "3. Parent\n";
        std::cout << "4. Exit\n";

        const int choice = readInteger("Choose: ", 1, 4);

        if (choice == 1) {
            teacherMenu(store);
        } else if (choice == 2) {
            studentMenu(store);
        } else if (choice == 3) {
            Parent parent(store);
            parent.checkChildProgress();
            pauseForEnter();
        } else {
            std::cout << "Thank you for learning with us. Goodbye!\n";
            return 0;
        }
    }
}
