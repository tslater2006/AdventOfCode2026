// AdventOfCode2026.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "Day1.h"
#include "Day2.h" 
#include "Day3.h"
#include "Day5.h"
#include "Day6.h"

int main()
{
	Day1 day1 = Day1(false);
	day1.Run();

	Day2 day2 = Day2(false);
	day2.Run();

	Day3 day3 = Day3(false);
	day3.Run();

	Day5 day5 = Day5(false);
	day5.Run();

	Day6 day6 = Day6(false);
	day6.Run();
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
