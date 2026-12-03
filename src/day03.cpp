#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

int main(){
    std::ifstream file("inputs/day3_a.txt");
    std::string input_row;

    std::vector<std::vector<int>> tree_matrix;

    const std::unordered_map<char, int> tree_map = {
        {'.', 0},
        {'#', 1}
    };

    while (std::getline(file, input_row))
    {
        // read each character in the line, use map, store 1/0 in vector
        std::vector<int> row;                    // fresh, empty vector for this row
        for (char c : input_row) {
            int is_tree = tree_map.at(c);
            row.push_back(is_tree);              // this is how you append to vectors. sick.
        }
        tree_matrix.push_back(row);              // slot this finished vector into the matrix

    }

    // This is all about printing the tree matrix
    std::cout << '\n';
    std::cout << "Map size: (" << tree_matrix.size() << ", " << tree_matrix[0].size() << ")" << '\n';

    std::cout << '\n';
    for (const auto& row : tree_matrix) {
        for (int cell : row) {
            std::cout << cell;
        }
        std::cout << '\n';
    }
    std::cout << '\n';

    // Now that I have my tree matrix I want to start searching it for squares
    const int rows = static_cast<int>(tree_matrix.size());

    // helper: is (r, c) inside the map AND a tree? checks all four edges of the map
    auto tree_at = [&](int r, int c) {
        if (r < 0 || r >= rows) return false;
        if (c < 0 || c >= static_cast<int>(tree_matrix[r].size())) return false;
        return tree_matrix[r][c] == 1;
    };

    // step 1: collect the (row, col) of every tree, so we can pair any tree with any other
    std::vector<std::pair<int, int>> trees;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < static_cast<int>(tree_matrix[r].size()); ++c) {
            if (tree_matrix[r][c] == 1) trees.push_back({r, c});
        }
    }

    // step 2: treat every ordered pair (A, B) as one side of a possible square
    int square_count = 0;
    for (const auto& [ar, ac] : trees) {
        for (const auto& [br, bc] : trees) {
            if (ar == br && ac == bc) continue;   // A and B are the same tree

            // step from A to B
            const int dr = br - ar;
            const int dc = bc - ac;

            // turn that step 90 degrees: (dr, dc) -> (-dc, dr)
            const int pr = -dc;
            const int pc = dr;

            // the other two corners are A + turn and B + turn
            if (tree_at(ar + pr, ac + pc) && tree_at(br + pr, bc + pc)) {
                ++square_count;
            }
        }
    }

    // each square has 4 sides, and each side gets found once as an (A, B) pair
    square_count /= 4;


    // ANSWER
    std::cout << '\n' << "Squares found: " << square_count << '\n';


    return 0;

}