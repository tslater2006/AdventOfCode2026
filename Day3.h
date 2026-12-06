#pragma once
#include "Day.h"
class Day3 :
    public Day
{
public:
    Day3(bool testFile) : Day(3, testFile) {}
    std::string SolvePart1() override;
    std::string SolvePart2() override;
};

