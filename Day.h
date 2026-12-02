#pragma once

#include <vector>
#include <string>

class Day {
public:
	void Run();
	std::string GetFileName();
protected:

	Day(int day, bool testFile);

	virtual void Init();
	virtual std::string SolvePart1();
	virtual std::string SolvePart2();

	std::vector<std::string> InputLines;
	bool UseTestFile = false;
	int DayNumber = 0;

};

