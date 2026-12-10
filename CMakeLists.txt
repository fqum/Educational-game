cmake_minimum_required(VERSION 3.16)
project(LearnByGame VERSION 1.0.0 LANGUAGES CXX)

add_executable(learn-by-game main.cpp)
target_compile_features(learn-by-game PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(learn-by-game PRIVATE /W4)
else()
    target_compile_options(learn-by-game PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(GNUInstallDirs)
install(TARGETS learn-by-game RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
