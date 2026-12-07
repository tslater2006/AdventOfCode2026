#pragma once
#include "Day.h"
class Day5 :
    public Day
{
public:
    Day5(bool testFile) : Day(5, testFile) {}
    void Init() override;
    std::string SolvePart1() override;
    std::string SolvePart2() override;
};
