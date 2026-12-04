#include <iostream>
#include <fstream>
#include <string>
#include <set>

int main(){
    std::ifstream file("inputs/day4_test_a.txt");
    std::string input_row;

    std::cout << '\n';

    int n_instructions = 0;

    while (std::getline(file, input_row))
    {
        int barcode_length = int(input_row.length());
        std::set<char> unique_letters;
        // Build up the unique characters in this input line
        for (char c : input_row) {
            if (c != '?'){
                unique_letters.insert(c);
            }
        }

        // if we have zero or one unique colours in the barcode then we have trivial solution
        if (unique_letters.size() == 0 || unique_letters.size() == 1){
            n_instructions++;
        }
        // We are in a non-trivial case
        else {
            // Try unit lengths 1, 2, 3, ... and stop at the first one that works.

            // If we can't find one then the answer will be the length of the full barcode
            int shortest_unit = barcode_length;

            for (int unit_length = 2; unit_length <= barcode_length; unit_length++) {
                bool fits = true;

                // Check each group: positions k, k+L, k+2L, ... must share one letter (ignoring '?')
                for (int k = 0; k < unit_length; k++) {
                    std::set<char> group_letters;
                    for (int i = k; i < barcode_length; i += unit_length) {
                        if (input_row[i] != '?') {
                            group_letters.insert(input_row[i]);
                        }
                    }

                    if (group_letters.size() > 1) {
                        fits = false;
                        break;
                    }
                }

                if (fits) {
                    shortest_unit = unit_length;
                    break;
                }
            }

            // std::cout << "  shortest unit: " << shortest_unit << '\n';
            n_instructions += shortest_unit;
        }

        // std::cout << input_row << " - length: " << barcode_length << " // unique: ";
        // for (char c : unique_letters) {
        //     std::cout << c;
        // }
        // std::cout << '\n';


    }

    std::cout << "N Instructions: " << n_instructions << '\n';



    return 0;
}