#pragma once

#include <vector>
#include <string>
#include <ostream>
void ReadInputFileAsLines(std::vector<std::string>& InputLines, std::string fileName);
void ReadInputFileAsNumbers(std::vector<int>& InputNumbers, std::string fileName);
void ReadInputFileAsString(std::string& InputString, std::string fileName);
namespace advent {

	struct Point {
		int x;
		int y;
	};

	inline std::ostream& operator<<(std::ostream& os, const Point& p) {
		os << "(" << p.x << ", " << p.y << ")";
		return os; // Return the stream to allow chaining (e.g., std::cout << u1 << u2)
	}

	struct CharGrid {
		std::vector<std::string> Lines;

		int width() const {
			if (Lines.empty()) return -1;
			return (int)Lines[0].size();
		}

		int height() const {
			if (Lines.empty()) return -1;
			return (int)Lines.size();
		}

		char GetCharAtPoint(Point p) const {
			if (p.y < 0 || p.y >= (int)Lines.size()) return -1;
			if (p.x < 0 || p.x >= (int)Lines[p.y].size()) return -1;
			return Lines[p.y][p.x];
		}

	};

}