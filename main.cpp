#include "Generators.h"
#include "Parent.h"
#include "Student.h"
#include "Teacher.h"
#include <iostream>
#include <vector>

namespace {
void teacherMenu(Teacher& teacher) {
    while (true) {
        std::cout << "\nWelcome, " << teacher.name << "!\n1. Create exercise\n2. View student reports\n3. Log out\n";
        const int choice = readChoice("Choose: ", 1, 3);
        if (choice == 1) {
            const Exercise e = teacher.createNewExercise();
            std::cout << (DataStore::saveExercise(e) ? "Exercise saved.\n" : "Could not save exercise.\n");
            pauseForEnter();
        } else if (choice == 2) { teacher.viewStudentReports(); pauseForEnter(); }
        else return;
    }
}
void studentMenu(Student& student) {
    MathGenerator math; LetterGenerator letters; NumberGenerator numbers;
    while (true) {
        std::cout << "\nStudent: " << student.name << " | Score: " << student.score
                  << "\n1. English letters\n2. Numbers\n3. Mathematics\n4. Teacher exercises\n5. Save and log out\n";
        const int choice = readChoice("Choose: ", 1, 5);
        if (choice == 1) student.practice(letters.getQuestion());
        else if (choice == 2) student.practice(numbers.getQuestion());
        else if (choice == 3) {
            const int op = readChoice("1. Addition  2. Subtraction: ", 1, 2);
            student.practice(op == 1 ? math.getPlusQuestion() : math.getMinusQuestion());
        } else if (choice == 4) {
            const std::vector<Exercise> exercises = DataStore::loadExercises();
            if (exercises.empty()) std::cout << "No teacher exercises yet.\n";
            else {
                for (std::size_t i = 0; i < exercises.size(); ++i)
                    std::cout << i + 1 << ". " << exercises[i].type << " - " << exercises[i].question << "\n";
                const int selected = readChoice("Choose an exercise (0 to cancel): ", 0, static_cast<int>(exercises.size()));
                if (selected > 0) student.practice(exercises[static_cast<std::size_t>(selected - 1)]);
            }
        } else { student.saveMyScore(); pauseForEnter(); return; }
        pauseForEnter();
    }
}
}
int main() {
    std::cout << "Welcome to Learn By Game!\n";
    while (true) {
        std::cout << "\n=================================\n          LEARN BY GAME\n=================================\n"
                  << "1. Teacher\n2. Student\n3. Parent\n4. Exit\n";
        const int choice = readChoice("Choose: ", 1, 4);
        if (choice == 1) { Teacher teacher(readLine("Teacher name: ")); teacherMenu(teacher); }
        else if (choice == 2) { Student student(readLine("Student name: ")); studentMenu(student); }
        else if (choice == 3) { Parent parent; parent.checkMyChild(); pauseForEnter(); }
        else { std::cout << "Thank you for learning with us. Goodbye!\n"; return 0; }
    }
}
