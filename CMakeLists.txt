cmake_minimum_required(VERSION 3.16)
project(LearnByGame VERSION 1.1.0 LANGUAGES CXX)
include(CTest)

add_library(learn_by_game
    src/data_store.cpp
    src/input.cpp
    src/parent.cpp
    src/question_generators.cpp
    src/student.cpp
    src/teacher.cpp
)
target_include_directories(learn_by_game PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(learn_by_game PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(learn_by_game PRIVATE /W4 /permissive-)
else()
    target_compile_options(learn_by_game PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(learn-by-game src/main.cpp)
target_link_libraries(learn-by-game PRIVATE learn_by_game)

if(BUILD_TESTING)
    add_executable(learn_by_game_tests tests/test_core.cpp)
    target_link_libraries(learn_by_game_tests PRIVATE learn_by_game)
    add_test(NAME learn_by_game_tests COMMAND learn_by_game_tests)
endif()

include(GNUInstallDirs)
install(TARGETS learn-by-game RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
