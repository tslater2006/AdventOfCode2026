#include "Day6.h"

#include <iostream>
#include <iomanip>
#include <vector>
#include <format>
#include <map>
#include <regex>
#include <unordered_set>
#include <stack>
#include <tuple>

#include "Utilities.h"


static std::map<int, std::unordered_set<int>> connection_map = {};
static int edge_length = 0;

static void printGrid(const std::vector<std::vector<int>>& grid, int width = 2)
{
    const std::string hLink = "--";
    const std::string vCell = "|" + std::string(width - 1, ' ');
    const std::string vGap(hLink.size(), ' ');

    for (size_t r = 0; r < grid.size(); ++r)
    {
        // Value row: 41--10--11--69--52
        for (size_t c = 0; c < grid[r].size(); ++c)
        {
            if (c > 0) std::cout << hLink;
            std::cout << std::setw(width) << std::setfill('0') << grid[r][c];
        }
        std::cout << '\n';

        // Connector row between value rows: |   |   |   |   |
        if (r + 1 < grid.size())
        {
            for (size_t c = 0; c < grid[r].size(); ++c)
            {
                if (c > 0) std::cout << vGap;
                std::cout << vCell;
            }
            std::cout << '\n';
        }
    }
    std::cout << std::setfill(' '); // restore default fill
    std::cout << std::endl;
}

static void add_connection(int l1, int l2) {
    if (connection_map.contains(l1)) {
        connection_map[l1].insert(l2);
    }
    else
    {
        connection_map[l1] = { l2 };
    }

    if (connection_map.contains(l2)) {
        connection_map[l2].insert(l1);
    }
    else
    {
        connection_map[l2] = { l1 };
    }
}


void Day6::Init()
{
    Day::Init();
    std::regex numPattern(R"(\d+)");

    std::smatch matches;

    for (const auto &l : InputLines) {
        auto begin = std::sregex_iterator(l.begin(), l.end(), numPattern);
        auto end = std::sregex_iterator();

        bool first_num_set = false;
        int first_num;

        for (std::sregex_iterator i = begin; i != end; ++i) {
            std::smatch match = *i;

            if (!first_num_set) {
                first_num = std::stoi(match.str());
                first_num_set = true;
            }
            else {
                add_connection(first_num, std::stoi(match.str()));
            }
        }
    }
}

std::string Day6::SolvePart1()
{
    int ring_count = 1;
    std::unordered_set<int> seen = {};
    std::stack<int> current_ring = {};
    std::stack<int> next_ring = {};
    
    for (auto& kv : connection_map) {

        /* Corners */
        if (kv.second.size() == 2) {
            seen.insert(kv.first);
        }

        /* Edges */
        if (kv.second.size() == 3) {
            seen.insert(kv.first);
            current_ring.push(kv.first);
        }
    }

    do {

        /* Walk the current ring and find connections we haven't seen before 
           (ie, connections to the next inner ring)
        */
        while(current_ring.size() > 0) {
            int piece = current_ring.top();
            current_ring.pop();
            for (auto& n : connection_map[piece]) {
                if (!seen.contains(n)) {
                    next_ring.push(n);
                    seen.insert(n);
                }
            }
        }

        /* drain the next_ring to current_ring */
        while (next_ring.size() > 0) {
            current_ring.push(next_ring.top());
            next_ring.pop();
        }

    /* If current_ring only has 1 item, we've found the center */
    } while (current_ring.size() > 1);

    return std::to_string(current_ring.top());
}

static std::vector<std::vector<int>> grid = {};

static void remove_from_connections(int n) {
    std::vector<int> to_remove = {};
    for (auto& kv : connection_map) {
        kv.second.erase(n);
        if (kv.second.empty()) {
            to_remove.push_back(kv.first);
        }
    }

    for (auto& item : to_remove) {
        connection_map.erase(item);
    }
}

static void place_light(int x, int y, int n) {
    if (x >= edge_length || y >= edge_length) return;

    grid[y][x] = n;
    remove_from_connections(n);
}
static void place_only(int x, int y);

static void place_diagonal(int x, int y) {
    if (x >= edge_length - 1 || y >= edge_length - 1) return;

    int right = grid[y][x + 1];
    int down = grid[y + 1][x];

    std::unordered_set s1 = connection_map[right];
    std::unordered_set s2 = connection_map[down];

    /* find the 1 item in common */

    for (auto& i : s1) {
        if (s2.contains(i)) {
            /* found it */
            place_light(x + 1, y + 1, i);
            place_only(x + 1, y);
            place_only(x, y + 1);

            if (connection_map[grid[y + 1][x]].size() == 1) {
                place_only(x, y + 1);
            }

            if (connection_map[grid[y][x + 1]].size() == 1) {
                place_only(x + 1, y);

            }

            break;
        }
    }
}

static void place_only(int x, int y) {
    if (connection_map[grid[y][x]].size() == 0 || connection_map[grid[y][x]].size() > 1) return;

    int remaining_light = *connection_map[grid[y][x]].begin();

    /* find the empty spot in the grid */
    if (y < edge_length -1 && grid[y + 1][x] == 0) {
        place_light(x, y + 1, remaining_light);
    }
    else if (x < edge_length - 1 && grid[y][x + 1] == 0) {
        place_light(x + 1, y, remaining_light);
    }

    place_diagonal(x, y);
}

std::string Day6::SolvePart2()
{
    std::unordered_set<int> seen = {};
    std::stack<int> current_ring = {};
    std::stack<int> next_ring = {};

    /* We'll arbitrarily pick a corner to be the top left */
    int top_left_corner = -1;

    for (auto& kv : connection_map) {

        /* Corners */
        if (kv.second.size() == 2) {
            if (top_left_corner == -1) {
                top_left_corner = kv.first;
            }
            seen.insert(kv.first);
        }

        /* Edges */
        if (kv.second.size() == 3) {
            seen.insert(kv.first);
            current_ring.push(kv.first);
        }
    }

    edge_length = ((current_ring.size() + 4) + 4) / 4;
    grid = std::vector(edge_length, std::vector<int>(edge_length, 0));

    place_light(0, 0, top_left_corner);

    bool placing_to_right = false;
    int light_to_right = 0;
    int light_to_bottom = 0;
    for (auto& n : connection_map[top_left_corner]) {
        if (placing_to_right) {
            light_to_right = n;
        }
        else {
            light_to_bottom = n;
            placing_to_right = true;
        }
    }
    
    place_light(1, 0, light_to_right);
    place_light(0, 1, light_to_bottom);
    place_diagonal(0, 0);

    /* p*/
    int y_start = 2;
    for (int y_start = 2; y_start < edge_length - 1; y_start++) {
        if (grid[y_start + 1][0] != 0) continue;
        place_only(0, y_start);
    }
    

    /* find coordinate for lights 1, 2, 3 */

    advent::Point light1 = {};
    advent::Point light2 = {};
    advent::Point light3 = {};
    bool target_set = false;
    advent::Point target = {};
    advent::Point light1Target = {};
    advent::Point light2Target = {};
    advent::Point light3Target = {};
    for (int x = 0; x < edge_length; x++) {
        for (int y = 0; y < edge_length; y++) {
            if (grid[y][x] == 1) {
                light1 = advent::Point(x, y);
            }
            if (grid[y][x] == 2) {
                light2 = advent::Point(x, y);
            }
            if (grid[y][x] == 3) {
                light3 = advent::Point(x, y);
            }
            if (grid[y][x] == 7 && target_set == false) {
                target = advent::Point(x, y);
                light1Target = advent::Point(11, 20);
                light2Target = advent::Point(10, 22);
                light3Target = advent::Point(12, 20);
            }
            if (grid[y][x] == 2026) {
                target = advent::Point(x, y);
                target_set = true;
                light1Target = advent::Point(47, 30);
                light2Target = advent::Point(29, 59);
                light3Target = advent::Point(56, 35);
            }
        }
    }

    advent::Point light1Xform = {};
    advent::Point light2Xform = {};
    advent::Point light3Xform = {};
    advent::Point targetXform = {};

    for (int i = 0; i < 8; i++) {
        switch (i) {
        case 0:
            /* Do nothing */
            light1Xform = light1;
            light2Xform = light2;
            light3Xform = light3;
            targetXform = target;
            break;
        case 1:
            /* cw */
            light1Xform = advent::Point(edge_length - 1 - light1.y, light1.x);
            light2Xform = advent::Point(edge_length - 1 - light2.y, light2.x);
            light3Xform = advent::Point(edge_length - 1 - light3.y, light3.x);
            targetXform = advent::Point(edge_length - 1 - target.y, target.x);
            break;
        case 2:
            /* 180 */
            light1Xform = advent::Point(edge_length - 1 - light1.x, edge_length - 1 - light1.y);
            light2Xform = advent::Point(edge_length - 1 - light2.x, edge_length - 1 - light2.y);
            light3Xform = advent::Point(edge_length - 1 - light3.x, edge_length - 1 - light3.y);
            targetXform = advent::Point(edge_length - 1 - target.x, edge_length - 1 - target.y);
            break;
        case 3:
            /* ccw */
            light1Xform = advent::Point(light1.y, edge_length - 1 - light1.x);
            light2Xform = advent::Point(light2.y, edge_length - 1 - light2.x);
            light3Xform = advent::Point(light3.y, edge_length - 1 - light3.x);
            targetXform = advent::Point(target.y, edge_length - 1 - target.x);
            break;
        case 4: 
            /* flip horizontal */
            light1Xform = advent::Point(edge_length - 1 - light1.x, light1.y);
            light2Xform = advent::Point(edge_length - 1 - light2.x, light2.y);
            light3Xform = advent::Point(edge_length - 1 - light3.x, light3.y);
            targetXform = advent::Point(edge_length - 1 - target.x, target.y);
            break;
        case 5:
            /* flip vertical */
            light1Xform = advent::Point(light1.x, edge_length - 1 - light1.y);
            light2Xform = advent::Point(light2.x, edge_length - 1 - light2.y);
            light3Xform = advent::Point(light3.x, edge_length - 1 - light3.y);
            targetXform = advent::Point(target.x, edge_length - 1 - target.y);
            break;
        case 6:
            /* transpose */
            light1Xform = advent::Point(light1.y,light1.x);
            light2Xform = advent::Point(light2.y, light2.x);
            light3Xform = advent::Point(light3.y, light3.x);
            targetXform = advent::Point(target.y, target.x);
            break;
        case 7:
            light1Xform = advent::Point(edge_length - 1 - light1.y, edge_length - 1 - light1.x);
            light2Xform = advent::Point(edge_length - 1 - light2.y, edge_length - 1 - light2.x);
            light3Xform = advent::Point(edge_length - 1 - light3.y, edge_length - 1 - light3.x);
            targetXform = advent::Point(edge_length - 1 - target.y, edge_length - 1 - target.x);
        }

        advent::Point light2New = advent::Point(light1Target.x + light2Xform.x - light1Xform.x, light1Target.y + light2Xform.y - light1Xform.y);
        advent::Point light3New = advent::Point(light1Target.x + light3Xform.x - light1Xform.x, light1Target.y + light3Xform.y - light1Xform.y);


        if (light2New.x == light2Target.x && light2New.y == light2Target.y && light3New.x == light3Target.x && light3New.y == light3Target.y) {
            /* found the transform needed */
            
            advent::Point targetNew = advent::Point(light1Target.x + targetXform.x - light1Xform.x, light1Target.y + targetXform.y - light1Xform.y);
            std::cout << std::format("{},{}", targetNew.x, targetNew.y) << std::endl;
            return std::format("{},{}", targetNew.x, targetNew.y);
        }
        
    }

    return "Didn't find the answer :/";
}