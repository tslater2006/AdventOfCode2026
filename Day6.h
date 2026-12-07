#pragma once
#include "Day.h"
class Day6 :
    public Day
{
public:
    Day6(bool testFile) : Day(6, testFile) {}
    void Init() override;
    std::string SolvePart1() override;
    std::string SolvePart2() override;
};
