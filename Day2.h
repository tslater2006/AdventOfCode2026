#pragma once
#include "Day.h"

class Day2 :
    public Day
{
public:
    Day2(bool testFile) : Day(2, testFile) {}
	void Init() override;
    std::string SolvePart1() override;
	std::string SolvePart2() override;

private:
    std::string Program = {};
};
