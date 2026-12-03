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
    int square_count = 0;
    const size_t rows = tree_matrix.size();

    for (size_t r = 0; r < rows; ++r) {
        const size_t cols = tree_matrix[r].size();

        for (size_t c = 0; c < cols; ++c) {
            // TL — skip this cell if it isn't a 1
            if (tree_matrix[r][c] != 1) continue;

            for (size_t c2 = c + 1; c2 < cols; ++c2) {
                // TR — skip this cell if it isn't a 1
                if (tree_matrix[r][c2] != 1) continue;

                const size_t d = c2 - c; // this is the edge length of this potential square

                // bounds check — edge length larger than remaining map height
                if (r + d >= rows) break;

                // bottom corners: (r + d, c2) and (r + d, c)
                const auto& bottom = tree_matrix[r + d];

                if (bottom[c2] == 1 && bottom[c] == 1) {
                    ++square_count;
                    std::cout << "Square at (" << r << ", " << c << ") with side " << d << '\n';
                }
            }
        }
    }




    // ANSWER
    std::cout << '\n' << "Squares found: " << square_count << '\n';


    return 0;

}