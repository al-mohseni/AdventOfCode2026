/**
 * @file main.cpp
 * @author AliReza Mohseni (al.mohseni@yahoo.com)
 * @brief Solution for the second puzzle of the second day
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

const auto INPUT_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleTwo/input"sv;
const auto TEST1_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleTwo/test1"sv;
const auto TEST2_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleTwo/test2"sv;
const auto TEST3_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleTwo/test3"sv;
const auto TEST4_FILE = "/home/alireza/Development/Events/AOC/26/DayTwo/PuzzleTwo/test4"sv;

auto solve(std::string& input) -> std::uint64_t;
auto maximizeDistance(std::string& input) -> void;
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

auto solve(std::string& input) -> std::uint64_t
{
    if(input.empty())
    {
        std::fprintf(stderr, "Empty string to solve.");
        std::abort();
    }

    maximizeDistance(input);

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

auto maximizeDistance(std::string& input) -> void
{
    char from = 'r'; // The walk always starts with 'r'

    for(std::size_t i{}; i < input.size() - 1; ++i)
    {

        std::uint16_t maximum_distance{};
        std::uint64_t maximum_element_index{};

        for(std::size_t j = i; j < input.size(); ++j)
        {
            const auto& to = input[j];
            const auto current_distance = getDistance(from, to);

            if(current_distance > maximum_distance)
            {
                maximum_distance = current_distance;
                maximum_element_index = j;
            }
        }

        // Swapping the next element with the
        // element with the maximum distance.
        if(maximum_element_index != i)
        {
            input[i] += input[maximum_element_index];
            input[maximum_element_index] = input[i] - input[maximum_element_index];
            input[i] -= input[maximum_element_index];
        }

	from = input[i];
    }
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
    assert(puzzle_answer == 32);
    std::println("The distance for input \"{}\" is: {}.", puzzle_input, puzzle_answer);

    puzzle_input = readFile(TEST2_FILE);
    std::println("The puzzle input is: {}", puzzle_input);
    puzzle_answer = solve(puzzle_input);
    assert(puzzle_answer == 33);
    std::println("The distance for input \"{}\" is: {}.", puzzle_input, puzzle_answer);

    puzzle_input = readFile(TEST3_FILE);
    std::println("The puzzle input is: {}", puzzle_input);
    puzzle_answer = solve(puzzle_input);
    assert(puzzle_answer == 55);
    std::println("The distance for input \"{}\" is: {}.", puzzle_input, puzzle_answer);

    puzzle_input = readFile(TEST4_FILE);
    std::println("The puzzle input is: {}", puzzle_input);
    puzzle_answer = solve(puzzle_input);
    assert(puzzle_answer == 103);
    std::println("The distance for input \"{}\" is: {}.", puzzle_input, puzzle_answer);
}
