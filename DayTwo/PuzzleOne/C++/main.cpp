/**
 * @file main.cpp
 * @author AliReza Mohseni (al.mohseni@yahoo.com)
 * @brief Solution for the first puzzle of the second day
 * of AoC 2026.
 * @version 0.1.0
 * @date 2026-12-03
 * @copyright MIT
 */

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <print>
#include <filesystem>
#include <string>
#include <string_view>
#include <cstdint>
#include <cassert>

using namespace std::string_view_literals;

const auto INPUT_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleOne/input"sv;
const auto TEST1_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleOne/test1"sv;
const auto TEST2_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleOne/test2"sv;
const auto TEST3_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleOne/test3"sv;
const auto TEST4_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleOne/test4"sv;

auto solve(const std::string_view& input) -> std::uint64_t;
auto getDistance(const char& from, const char& to) -> std::uint64_t;
auto readFile(const std::string_view file_path) -> std::string;
auto test() -> void;

auto main() -> int
{
    auto puzzle_input = readFile(INPUT_FILE);
    std::println("The puzzle input is: {}", puzzle_input);
    auto puzzle_answer = solve(puzzle_input);
    std::println("The distance for input \"{}\" is: {}.", puzzle_input, puzzle_answer);

    //test();
    return 0;
}

auto solve(const std::string_view& input) -> std::uint64_t
{
    if(input.empty())
    {
        std::fprintf(stderr, "Empty string to solve.");
        std::abort();    
    }
    
    std::uint64_t final_distance  =  0;
    char current                  = -1;
    char next                     = -1;

    for(const auto& ch : input)
    {
        if (current == -1)
        {
            current = 'r';
            next    =  ch;
            
            final_distance += getDistance(current, next);
            current = next;

            continue;
        }

        next =  ch;

        final_distance += getDistance(current, next);
        current = next;
    }

    return final_distance;
}

inline auto getDistance(const char& from, const char& to) -> std::uint64_t
{
    static const std::string_view waypoints = "roygbv"sv;
    
    const auto start_pose = waypoints.find(from);
    const auto end_pose   = waypoints.find(to);

    if(start_pose == std::string::npos)
    {
        std::fprintf(stderr, "Called getDistance with wrong begin %c.", from);
        std::abort();
    }

    if(end_pose == std::string::npos)
    {
        std::fprintf(stderr, "Called getDistance with wrong end %c.", to);
        std::abort();
    }

    std::uint64_t distance;
    
    if(start_pose == end_pose)
    {
        distance = 6;
    }
    else if(start_pose < end_pose)
    {
        distance = end_pose - start_pose;
    }
    else
    {
        distance = (6 - (start_pose + 1)) + (end_pose + 1);
    }
    
    return distance;
}

auto readFile(const std::string_view file_path) -> std::string
{
    std::println("Opening file: \"{}\".", file_path);

    auto test_file = std::filesystem::path(file_path);

    if(not (std::filesystem::exists(test_file) and std::filesystem::is_regular_file(test_file)))
    {
        std::fprintf(stderr, "Cannot access the file \"%s\".", std::string(file_path).c_str());
        std::abort();
    }

    std::fstream file_reader;
    file_reader.open(test_file, std::ios::in);
    
    if(not file_reader.is_open())
    {
        std::fprintf(stderr, "Cannot open the file \"%s\".", std::string(file_path).c_str());
        std::abort();
    }

    std::string input_string;
    file_reader >> input_string;

    std::println("Read file:\n\t{}\nContents:\n\t{}", file_path, input_string);

    file_reader.close();

    return input_string;
}

auto test() -> void
{
    auto puzzle_input = readFile(TEST1_FILE);
    std::println("The puzzle input is: {}", puzzle_input);
    auto puzzle_answer = solve(puzzle_input);
    assert(puzzle_answer == 16);
    std::println("The distance for input \"{}\" is: {}.", puzzle_input, puzzle_answer);

    puzzle_input = readFile(TEST2_FILE);
    std::println("The puzzle input is: {}", puzzle_input);
    puzzle_answer = solve(puzzle_input);
    assert(puzzle_answer == 11);
    std::println("The distance for input \"{}\" is: {}.", puzzle_input, puzzle_answer);

    puzzle_input = readFile(TEST3_FILE);
    std::println("The puzzle input is: {}", puzzle_input);
    puzzle_answer = solve(puzzle_input);
    assert(puzzle_answer == 30);
    std::println("The distance for input \"{}\" is: {}.", puzzle_input, puzzle_answer);

    puzzle_input = readFile(TEST4_FILE);
    std::println("The puzzle input is: {}", puzzle_input);
    puzzle_answer = solve(puzzle_input);
    assert(puzzle_answer == 35);
    std::println("The distance for input \"{}\" is: {}.", puzzle_input, puzzle_answer);
}