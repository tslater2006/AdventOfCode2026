#include "Utilities.h"

#include <fstream>

void ReadInputFileAsLines(std::vector<std::string>& InputLines, std::string fileName)
{
	std::ifstream file(fileName);
	if (file.is_open()) {
		std::string line;
		while (std::getline(file, line)) {
			InputLines.push_back(line);
		}
		file.close();
	}
}

void ReadInputFileAsNumbers(std::vector<int>& InputNumbers, std::string fileName)
{
	std::ifstream file(fileName);
	if (file.is_open()) {
		int number;
		while (file >> number) {
			InputNumbers.push_back(number);
		}
		file.close();
	}
}

void ReadInputFileAsString(std::string& InputString, std::string fileName)
{
	std::ifstream file(fileName);
	if (file.is_open()) {
		std::string line;
		while (std::getline(file, line)) {
			InputString += line + "\n";
		}
		file.close();
	}
}