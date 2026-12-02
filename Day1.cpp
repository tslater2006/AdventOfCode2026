#include "Day1.h"
#include <iostream>

#include "Utilities.h"

void Day1::Init()
{
	ReadInputFileAsNumbers(InputNumbers, GetFileName());
}

std::string Day1::SolvePart1()
{

	/* Find the largest value, this is how many counting slots we need */
	int maxFound = 0;
	for (const auto& item : InputNumbers) {
		if (item > maxFound) {
			maxFound = item;
		}
	}

	/* create counting slots */
	int* counts = new int[maxFound + 1]();

	for (const auto& item : InputNumbers) {
		counts[item]++;
	}

	int max1 = 0, max2 = 0, max3 = 0;
	int maxIndex1 = 0, maxIndex2 = 0, maxIndex3 = 0;

	for (int i = 0; i <= maxFound; i++) {
		if (counts[i] > max1) {
			max3 = max2;
			max2 = max1;
			max1 = counts[i];
			maxIndex3 = maxIndex2;
			maxIndex2 = maxIndex1;
			maxIndex1 = i;
		}
		else if (counts[i] > max2) {
			max3 = max2;
			max2 = counts[i];
			maxIndex3 = maxIndex2;
			maxIndex2 = i;
		}
		else if (counts[i] > max3) {
			max3 = counts[i];
			maxIndex3 = i;
		}
	}

	return std::to_string(maxIndex1 * maxIndex2 * maxIndex3);
}

std::string Day1::SolvePart2()
{

	/* Find the largest value, this is how many counting slots we need */
	int maxFound = 0;
	for (const auto& item : InputNumbers) {
		if (item > maxFound) {
			maxFound = item;
		}
	}

	/* create counting slots */
	int* counts = new int[maxFound + 1]();

	for (const auto& item : InputNumbers) {
		counts[item]++;
	}

	int min1 = maxFound+1, min2 = maxFound+1, min3 = maxFound+1;
	int minIndex1 = 0, minIndex2 = 0, minIndex3 = 0;

	for (int i = 0; i <= maxFound; i++) {
		if (counts[i] == 0) {
			continue;
		}
		if (counts[i] < min1) {
			min3 = min2;
			min2 = min1;
			min1 = counts[i];
			minIndex3 = minIndex2;
			minIndex2 = minIndex1;
			minIndex1 = i;
		}
		else if (counts[i] < min2) {
			min3 = min2;
			min2 = counts[i];
			minIndex3 = minIndex2;
			minIndex2 = i;
		}
		else if (counts[i] < min3) {
			min3 = counts[i];
			minIndex3 = i;
		}
	}

	return std::to_string(minIndex1 * minIndex2 * minIndex3);
}