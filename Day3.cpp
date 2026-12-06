#include "Day3.h"
#include <iostream>
#include <tuple>
#include "Utilities.h"

std::string Day3::SolvePart1()
{

    advent::CharGrid grid = {};
    grid.Lines = InputLines;

    int squareCount = 0;

    // scan each row
    for (int y = 0; y < grid.height(); y++) {

        // find the top left #
        for (int x = 0; x < grid.width(); x++) {

            if (InputLines[y][x] != '#') continue;

            // scan for the top right #
            for (int z = x + 1; z < grid.width(); z++) {
                if (InputLines[y][z] != '#') continue;

                int sideLength = z - x;

                // check bottom left and right 
                advent::Point bottomLeft = { .x = x, .y = y + sideLength};
                advent::Point bottomRight = { .x = z, .y = y + sideLength};
                
                if (grid.GetCharAtPoint(bottomLeft) == '#' && grid.GetCharAtPoint(bottomRight) == '#') {
                    /* Found a square */
                    squareCount++;
                }
            }

        }
    }
    
    return std::to_string(squareCount);
}

std::string Day3::SolvePart2()
{

    advent::CharGrid grid = {};
    grid.Lines = InputLines;

    int squareCount = 0;

    // scan each row
    for (int y = 0; y < grid.height(); y++) {

        // find the top left #
        for (int x = 0; x < grid.width(); x++) {
            if (InputLines[y][x] != '#') continue;

            // scan for all possible top right #
            for (int sx = 1; sx < grid.width() - x; sx++) {
                for (int sy = 0; sy < grid.height() - y; sy++) {
                    if (sx == 0 && sy == 0) continue;

                    advent::Point testPoint = { .x = x + sx, .y = y + sy };
                    if (grid.GetCharAtPoint(testPoint) != '#') continue;
                     
                    advent::Point bottomLeft = { .x = x - sy, .y = y + sx};
                    advent::Point bottomRight = { .x = (x + sx) - sy , .y = (y + sy) + sx };

                    if (grid.GetCharAtPoint(bottomLeft) == '#' && grid.GetCharAtPoint(bottomRight) == '#') {
                        squareCount++;
                    }
                }
            }
        }
    }

    return std::to_string(squareCount);
}


