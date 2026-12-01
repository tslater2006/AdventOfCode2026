#include "Day.h"

#include <fstream>
#include <string>
#include <vector>
#include <iostream>

Day::Day(int day, bool testFile)
{
	if (testFile) {
		ReadInputFileAsLines(("inputs\\Day" + std::to_string(day) + "_test.txt").c_str());
	}
	else {
		ReadInputFileAsLines(("inputs\\Day" + std::to_string(day) + ".txt").c_str());
	}
}

void Day::ReadInputFileAsLines(const char* fileName)
{
	std::ifstream file(fileName);
	if (file.is_open()) {
		std::string line;
		while (std::getline(file, line)) {
			InputLines.push_back(line);
		}
		file.close();
	}
}

void Day::SolvePart1()
{
	std::cout << "[NOT IMPLEMENTED]" << std::endl;
}

void Day::SolvePart2()
{
	std::cout << "[NOT IMPLEMENTED]" << std::endl;
}