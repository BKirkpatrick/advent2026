#include <fstream>
#include <iostream>
#include <array>
#include <unordered_map>
#include <algorithm>

int main(){
    constexpr std::array<std::array<int, 6>, 6> distance_table = {{
        {6, 1, 2, 3, 4, 5},  // R
        {5, 6, 1, 2, 3, 4},  // O
        {4, 5, 6, 1, 2, 3},  // Y
        {3, 4, 5, 6, 1, 2},  // G
        {2, 3, 4, 5, 6, 1},  // B
        {1, 2, 3, 4, 5, 6}   // V
    }};

    const std::unordered_map<char, int> lookup = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    std::ifstream file("inputs/day2_a.txt");
    std::string our_input;
    std::getline(file, our_input);

    std::sort(our_input.begin(), our_input.end(), [&](char a, char b) {
        return distance_table[0][lookup.at(a)] > distance_table[0][lookup.at(b)];
    });

    int start = lookup.at('r');  // we start at red
    int distance = 0;  // Initiate distance counter

    for (char c : our_input) {
        int end = lookup.at(c);
        distance += distance_table[start][end];
        start = end;
    }

    std::cout << distance << '\n';

    return 0;
}