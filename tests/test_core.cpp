#include "learn_by_game/data_store.hpp"
#include "learn_by_game/question_generators.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

void testAnswerChecking() {
    const learn_by_game::Exercise exercise{"Letters", "Type the letter A", "Apple"};
    require(exercise.checkAnswer("Apple"), "Exact answer should be accepted");
    require(exercise.checkAnswer("  aPPle  "), "Answer matching should ignore case and outer spaces");
    require(!exercise.checkAnswer("Apples"), "Different answer should be rejected");
}

void testQuestionGenerators() {
    learn_by_game::MathQuestionGenerator math(12345);
    learn_by_game::LetterQuestionGenerator letters(12345);
    learn_by_game::NumberQuestionGenerator numbers(12345);

    for (int index = 0; index < 500; ++index) {
        const auto addition = math.addition();
        const auto subtraction = math.subtraction();
        const auto letter = letters.nextLetter();
        const auto number = numbers.numberWordToDigit();

        require(addition.subject == "Mathematics - Addition", "Addition subject should be set");
        require(subtraction.subject == "Mathematics - Subtraction", "Subtraction subject should be set");
        require(std::stoi(addition.answer) >= 2 && std::stoi(addition.answer) <= 40,
                "Addition result must remain within the configured range");
        require(std::stoi(subtraction.answer) >= 0 && std::stoi(subtraction.answer) <= 29,
                "Subtraction must never produce a negative result");
        require(letter.answer.size() == 1 && letter.answer[0] >= 'B' && letter.answer[0] <= 'Z',
                "Letter generator must produce a valid next letter");
        require(std::stoi(number.answer) >= 0 && std::stoi(number.answer) <= 9,
                "Number generator must return a digit from zero to nine");
    }
}

void testDataStore() {
    namespace fs = std::filesystem;
    const auto unique = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path temporaryDirectory = fs::temp_directory_path() /
        ("learn-by-game-tests-" + std::to_string(unique));
    fs::create_directories(temporaryDirectory);

    try {
        const learn_by_game::DataStore store(temporaryDirectory);
        require(store.saveScore("Sara Mohammed", 20), "First score should save");
        require(store.saveScore("sara mohammed", 40), "Updated score should save");
        require(store.latestScoreFor("SARA MOHAMMED") == 40,
                "Latest score lookup should ignore name case");

        const auto latest = store.loadLatestScores();
        require(latest.size() == 1, "Reports should contain one latest row per student");

        const learn_by_game::Exercise exercise{
            "English Language", "Choose the correct word: good morning", "Good morning"
        };
        require(store.saveExercise(exercise), "Teacher exercise should save");
        const auto exercises = store.loadExercises();
        require(exercises.size() == 1, "Saved exercise should load");
        require(exercises.front().question == exercise.question,
                "Exercise text containing spaces should round-trip");
        require(exercises.front().answer == exercise.answer,
                "Exercise answers containing spaces should round-trip");
    } catch (...) {
        fs::remove_all(temporaryDirectory);
        throw;
    }
    fs::remove_all(temporaryDirectory);
}

} // namespace

int main() {
    try {
        testAnswerChecking();
        testQuestionGenerators();
        testDataStore();
        std::cout << "All Learn By Game tests passed.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }
}
