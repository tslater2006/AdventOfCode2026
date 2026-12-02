#pragma once
#include "Day.h"

class Day1 :
    public Day
{
public:
    Day1(bool testFile) : Day(1, testFile) {}
	void Init() override;
    std::string SolvePart1() override;
	std::string SolvePart2() override;

private:
    std::vector<int> InputNumbers = {};
};
