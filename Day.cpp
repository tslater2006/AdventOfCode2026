#include "Day.h"

#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <chrono>

#include "Utilities.h"

Day::Day(int day, bool testFile)
{
	DayNumber = day;
	UseTestFile = testFile;
}
std::string Day::GetFileName()
{
	return "inputs\\Day" + std::to_string(DayNumber) + (UseTestFile ? "_test.txt" : ".txt");
}

void Day::Run()
{
	Init();
	std::cout << "Running Day" << DayNumber << (UseTestFile ? " (test file)" : "") << std::endl;
	auto start = std::chrono::steady_clock::now();
	std::string part1Answer = SolvePart1();
	auto end = std::chrono::steady_clock::now();

	// Cast to your preferred unit (nanoseconds, microseconds, milliseconds, seconds)
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);


	std::cout << "Day" << DayNumber << " Part1 Answer: " << part1Answer << " (" << duration.count() << "ms)" << std::endl;
	start = std::chrono::steady_clock::now();
	std::string part2Answer = SolvePart2();
	end = std::chrono::steady_clock::now();
	duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
	std::cout << "Day" << DayNumber << " Part2 Answer: " << part2Answer << " (" << duration.count() << "ms)" << std::endl << std::endl;
}

void Day::Init()
{
	
	ReadInputFileAsLines(InputLines, GetFileName());
}

std::string Day::SolvePart1()
{
	return "[NOT IMPLEMENTED]";
}

std::string Day::SolvePart2()
{
	return "[NOT IMPLEMENTED]";
}