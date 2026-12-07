#include "Day5.h"
#include <iostream>
#include "Utilities.h"
#include <regex>
#include <format>
#include <unordered_set>
#include <stack>

static enum ButtonType {
    NUM, MUL, DIV, REP, OCT, BKS
};

static struct Button {
    ButtonType Type;
    int Op1;
    int Op2;
};

static std::vector<Button> Buttons = {};

void Day5::Init() {
    Day::Init();
    std::regex buttonPattern(R"(\[(?:\*(\d)|\/(\d)|(\d)->(\d)|(oct)|(bksp)|(\d))\])");

    std::smatch matches;
    std::string buttonList = InputLines[0];
    // Create begin and end iterators
    auto begin = std::sregex_iterator(buttonList.begin(), buttonList.end(), buttonPattern);
    auto end = std::sregex_iterator();

    for (std::sregex_iterator i = begin; i != end; ++i) {
        std::smatch match = *i;

        if (match[1].matched) {
            Buttons.push_back({ .Type = ButtonType::MUL, .Op1 = std::stoi(match[1].str()) });
        }
        else if (match[2].matched) {
            Buttons.push_back({ .Type = ButtonType::DIV, .Op1 = std::stoi(match[2].str()) });
        }
        else if (match[3].matched && match[4].matched) {
            Buttons.push_back({ .Type = ButtonType::REP, .Op1 = std::stoi(match[3].str()), .Op2 = std::stoi(match[4].str()) });
        }
        else if (match[5].matched) {
            Buttons.push_back({ .Type = ButtonType::OCT });
        }
        else if (match[6].matched) {
            Buttons.push_back({ .Type = ButtonType::BKS });
        }
        else if (match[7].matched) {
            Buttons.push_back({.Type = ButtonType::NUM, .Op1 = std::stoi(match[7].str())});
        }
    }
}

static int step_microwave(int value, Button b) {
    std::string display = {};
    switch (b.Type) {
    case NUM:
        value = value * 10 + b.Op1;
        break;
    case MUL:
        value = value * b.Op1;
        break;
    case DIV:
        value = value / b.Op1;
        break;
    case REP:
        display = std::to_string(value);
        std::replace(display.begin(), display.end(), (char)(b.Op1 + 0x30), (char)(b.Op2 + 0x30));
        value = std::stoi(display);
        break;
    case OCT:
        value = std::stoi(std::format("{:o}", value));
        break;
    case BKS:
        value = value / 10;
        break;
    }

    return value;
};

std::string Day5::SolvePart1()
{
    std::unordered_set<int> seen = {};
    int value;
    int sum = 0;
    for (int x = 0; x < Buttons.size(); x++) {
        for (int y = 0; y < Buttons.size(); y++) {
            for (int z = 0; z < Buttons.size(); z++) {
                value = 0;
                value = step_microwave(value, Buttons[x]);
                value = step_microwave(value, Buttons[y]);
                value = step_microwave(value, Buttons[z]);
                
                if (!seen.contains(value)) {
                    seen.insert(value);
                    sum += value;
                }
            }
        }
    }

    return std::to_string(sum);
}

std::string Day5::SolvePart2()
{
    std::unordered_set<int> seen = {};
    std::stack<int> states = {};

    states.push(0);

    while (!states.empty()) {
        int current = states.top();
        states.pop();

        for (int x = 0; x < Buttons.size(); x++) {
            int next_value = step_microwave(current, Buttons[x]);
            if (seen.contains(next_value) || next_value > 9999) continue;

            states.push(next_value);
            seen.insert(next_value);
        }
    }

    int sum = 0;
    
    for (const auto& item : seen) {
        sum += item;
    }

    return std::to_string(sum);
}
