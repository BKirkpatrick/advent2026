// Sounds like a problem where we are traversing a tree
// You start at 0 and you can step in one of N directions
// From the input I can see thta N = 9, but we should extract that
// programmatically

#include <fstream>
#include <iostream>
#include <string>
#include <set>
#include <vector>
#include <numeric>

// ---------------------------------------------------------------------------
// Button functions - TODO: these are stubs for you to fill in.
// Each one takes the current display value and returns the new one.
// Right now they all just return the value unchanged so the program compiles.
// ---------------------------------------------------------------------------

long press_append(long value, long a) {
    if (value==0){
        return a;
    }
    else {
        std::string value_s = std::to_string(value);
        std::string a_s = std::to_string(a);
        return std::stol(value_s + a_s);
    }
}

long press_multiply(long value, long a) {
    return value * a;
}

long press_divide(long value, long a) {
    return value / a;
}

long press_replace(long value, const std::string& from, const std::string& to) {
    std::string value_s = std::to_string(value);

    size_t pos = value_s.find(from);
    while (pos != std::string::npos) {
        value_s.replace(pos, from.length(), to);
        // jump past what we just inserted, so we never re-match our own replacement
        pos = value_s.find(from, pos + to.length());
    }

    return std::stol(value_s);
}

long press_oct(long value) {
    // Peel off octal digits from the right with % 8
    // then slot them into the answer in correct "tens" column
    long result = 0;
    long place = 1;

    while (value > 0) {
        result += (value % 8) * place;  // rightmost octal digit
        value /= 8;                     // drop that digit
        place *= 10;                    // next digit goes one column further left
    }

    return result;  // 0 stays 0
}

long press_bksp(long value) {
    // okay this is kinda cool - dividing by 10 works! :)
    return value / 10;
}

// Need a function that looks at a button and works out
// what type of button it is.
long press_button(long value, const std::string& button) {
    if (button == "oct") {
        return press_oct(value);
    }
    if (button == "bksp") {
        return press_bksp(value);
    }

    // [*A] and [/A]: first character reveals the operation
    if (button[0] == '*') {
        return press_multiply(value, std::stoll(button.substr(1)));
    }
    if (button[0] == '/') {
        return press_divide(value, std::stoll(button.substr(1)));
    }

    // [A->B]: split around the arrow.
    // Keep as strings because this is digit swapping, not maths
    size_t arrow = button.find("->");
    if (arrow != std::string::npos) {
        std::string from = button.substr(0, arrow);
        std::string to   = button.substr(arrow + 2);  // +2 skips both '-' and '>'
        return press_replace(value, from, to);
    }

    // Anything left should be a plain number: [A]
    return press_append(value, std::stoll(button));
}

int main() {
    std::ifstream file("inputs/day5_a.txt");
    std::string input_row;

    std::getline(file, input_row);

    std::vector<std::string> buttons;
    size_t pos = 0;

    while (true) {
        size_t open = input_row.find('[', pos);
        if (open == std::string::npos) {
            break;  // no more '[' left in the line
        }

        size_t close = input_row.find(']', open);
        if (close == std::string::npos) {
            break;  // a '[' with no matching ']' - I know this never actually happens
        }

        // +1 skips the '[', and close - open - 1 is the number of chars between the brackets
        buttons.push_back(input_row.substr(open + 1, close - open - 1));

        // carry on searching just after this ']'
        pos = close + 1;
    }

    std::cout << '\n';
    std::cout << buttons.size() << " Microwave buttons: " << '\n';
    for (const std::string& button : buttons) {
        std::cout << button << ", ";
    }
    std::cout << '\n';

    // Now we search through the tree of reachable positions.
    // Search outwards from 0, one press per round.
    // 'reached' collects everything seen; 'current' holds just the previous round's values.
    std::set<long> reached = {0};  // zero presses counts, so include 0
    std::set<long> current = {0};

    const int max_presses = 3;
    for (int press = 1; press <= max_presses; press++) {
        std::set<long> next;  // values produced by this round only

        for (long value : current) {
            for (const std::string& button : buttons) {
                long result = press_button(value, button);
                next.insert(result);
                reached.insert(result);
            }
        }

        current = next;  // moving on...
        std::cout << "After " << press << " press(es): " << reached.size() << " distinct values\n";
    }

    std::cout << "Reachable values: ";
    for (long value : reached) {
        std::cout << value << " ";
    }
    std::cout << '\n';
    std::cout << "Total reachable: " << reached.size() << '\n';

    long answer = std::accumulate(reached.begin(), reached.end(), 0L);
    std::cout << "Part 1 answer: " << answer << '\n';

    // Part 2
    // max of 10,000 possibilites. If a step would give an answer larger than 9999
    // then it does nothing instead.

    const long max_display = 9999;

    std::set<long> reached2 = {0};
    std::set<long> current2 = {0};
    int rounds = 0;

    while (!current2.empty()) {  // stop once a round finds nothing new
        std::set<long> next;

        for (long value : current2) {
            for (const std::string& button : buttons) {
                long result = press_button(value, button);
                if (result > max_display) {
                    result = value;  // too many digits - the button does nothing
                }

                // insert() returns a pair; .second is true only if the value wasn't already there
                if (reached2.insert(result).second) {
                    next.insert(result);  // only brand-new values get explored next round
                }
            }
        }

        current2 = next;
        rounds++;
    }

    long answer2 = std::accumulate(reached2.begin(), reached2.end(), 0L);
    std::cout << "Part 2: " << reached2.size() << " distinct values, found in " << rounds << " rounds\n";
    std::cout << "Part 2 answer: " << answer2 << '\n';

    return 0;
}