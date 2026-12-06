#include "Day2.h"
#include <iostream>
#include <map>
#include "Utilities.h"

void Day2::Init()
{
	/* open file and read as string into program */
	ReadInputFileAsString(Program, GetFileName());
}

static inline int dayToOffset(char c) {
	return [&]() {
		switch (c) {
		case 'r':  return 0;
		case 'o':  return 1;
		case 'y':  return 2;
		case 'g':  return 3;
		case 'b':  return 4;
		case 'v':  return 5;
		default: return -1;
		}
		}();
}

std::string Day2::SolvePart1()
{
	int currentPosition = 0;

	for (std::size_t i = 0; i < Program.size(); ++i) {
		auto c = Program[i];
		if (std::isspace (c)) continue;

		int newOffset = dayToOffset(c);

		int currentOffset = currentPosition % 6;
		int delta = 0;
		if (newOffset > currentOffset) {
			delta = (newOffset - currentOffset);
		}
		else {
			delta = (6 - (currentOffset - newOffset));
		}
		
		currentPosition += delta;
	}


	return std::to_string(currentPosition);
}

std::string Day2::SolvePart2()
{
	int counts[6] = {};

	// get counts of each

	for (std::size_t i = 0; i < Program.size(); ++i) {
		char c = Program[i];
		if (std::isspace(c)) continue;
		counts[dayToOffset(c)]++;
	}

	// walk the R's
	int currentPosition = counts[0] * 6;

	// walk the rest in backwards order, shortcutting for the # of repeats
	for (int x = 5; x > 0; x--) {
		int nextIndex = x;

		if (counts[x] == 0) continue;
		
		int currentIndex = currentPosition % 6;
		int delta = 0;
		if (nextIndex > currentIndex) {
			delta = (nextIndex - currentIndex);
		}
		else {
			delta = (6 - (currentIndex - nextIndex));
		}

		currentPosition += delta + (6 * (counts[x] - 1));
	}

	return std::to_string(currentPosition);

}