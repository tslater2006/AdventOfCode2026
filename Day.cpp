#include "Day.h"

#include <fstream>
#include <string>
#include <vector>
#include <iostream>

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

	std::string part1Answer = SolvePart1();

	std::cout << "Day" << DayNumber << " Part1 Answer: " << part1Answer << std::endl;

	std::string part2Answer = SolvePart2();
	std::cout << "Day" << DayNumber << " Part2 Answer: " << part2Answer << std::endl;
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