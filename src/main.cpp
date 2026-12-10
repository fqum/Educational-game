#include "learn_by_game/data_store.hpp"
#include "learn_by_game/input.hpp"
#include "learn_by_game/parent.hpp"
#include "learn_by_game/question_generators.hpp"
#include "learn_by_game/student.hpp"
#include "learn_by_game/teacher.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace learn_by_game {
namespace {

void showMainMenu() {
    std::cout << "\n=================================\n"
              << "          LEARN BY GAME\n"
              << "=================================\n"
              << "1. Teacher\n"
              << "2. Student\n"
              << "3. Parent\n"
              << "4. Exit\n";
}

void runTeacherMenu(const DataStore& store) {
    Teacher teacher(readRequiredLine("Teacher name: "), store);
    while (true) {
        std::cout << "\nWelcome, " << teacher.name() << "!\n"
                  << "1. Create an exercise\n"
                  << "2. View student reports\n"
                  << "3. Log out\n";
        const int choice = readInteger("Choose: ", 1, 3);

        if (choice == 1) {
            const Exercise exercise = teacher.createExercise();
            std::cout << (store.saveExercise(exercise)
                ? "Exercise saved successfully.\n"
                : "The exercise could not be saved.\n");
            waitForEnter();
        } else if (choice == 2) {
            teacher.showStudentReports();
            waitForEnter();
        } else {
            return;
        }
    }
}

void runStudentMenu(const DataStore& store) {
    Student student(readRequiredLine("Student name: "), store);
    MathQuestionGenerator mathematics;
    LetterQuestionGenerator letters;
    NumberQuestionGenerator numbers;

    while (true) {
        std::cout << "\nStudent: " << student.name()
                  << " | Score: " << student.score() << '\n'
                  << "1. Practice English letters\n"
                  << "2. Practice numbers\n"
                  << "3. Practice mathematics\n"
                  << "4. Teacher exercises\n"
                  << "5. Save and log out\n";
        const int choice = readInteger("Choose: ", 1, 5);

        if (choice == 1) {
            student.practice(letters.nextLetter());
        } else if (choice == 2) {
            student.practice(numbers.numberWordToDigit());
        } else if (choice == 3) {
            const int operation = readInteger("1. Addition  2. Subtraction: ", 1, 2);
            student.practice(operation == 1 ? mathematics.addition() : mathematics.subtraction());
        } else if (choice == 4) {
            const std::vector<Exercise> exercises = store.loadExercises();
            if (exercises.empty()) {
                std::cout << "No teacher exercises are available yet.\n";
            } else {
                for (std::size_t index = 0; index < exercises.size(); ++index) {
                    std::cout << index + 1 << ". " << exercises[index].subject
                              << " — " << exercises[index].question << '\n';
                }
                const int selected = readInteger(
                    "Choose an exercise (0 to cancel): ", 0, static_cast<int>(exercises.size()));
                if (selected > 0) {
                    student.practice(exercises[static_cast<std::size_t>(selected - 1)]);
                }
            }
        } else {
            std::cout << (student.saveProgress()
                ? "Your progress has been saved.\n"
                : "Your progress could not be saved.\n");
            waitForEnter();
            return;
        }
        waitForEnter();
    }
}

} // namespace
} // namespace learn_by_game

int main() {
    using namespace learn_by_game;
    const DataStore store;

    std::cout << "Welcome to Learn By Game!\n";
    while (true) {
        showMainMenu();
        const int choice = readInteger("Choose: ", 1, 4);
        if (choice == 1) {
            runTeacherMenu(store);
        } else if (choice == 2) {
            runStudentMenu(store);
        } else if (choice == 3) {
            Parent parent(store);
            parent.showChildProgress();
            waitForEnter();
        } else {
            std::cout << "Thanks for learning with us. Goodbye!\n";
            return 0;
        }
    }
}
