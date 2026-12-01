#pragma once

#include <vector>
#include <string>

class Day {
public:
	virtual void Init() {}
	virtual void SolvePart1();
	virtual void SolvePart2();

protected:

	Day(int day, bool testFile);

	std::vector<std::string> InputLines;
	void ReadInputFileAsLines(const char* fileName);

};

