#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// Add a wire between two lights
void connect(std::map<int, std::set<int>>& grid, int a, int b) {
    grid[a].insert(b);
    grid[b].insert(a);
}

// Parse one line and add all its wires to the grid
void parse_line(std::map<int, std::set<int>>& grid, const std::string& line) {
    size_t dash = line.find('-');
    if (dash == std::string::npos) {
        return;
    }

    int light = std::stoi(line.substr(0, dash));

    // Everything after the dash is a comma-separated list
    std::stringstream rest(line.substr(dash + 1));
    std::string neighbour;
    while (std::getline(rest, neighbour, ',')) {
        connect(grid, light, std::stoi(neighbour));
    }
}

// Remove the outer ring of the grid: every light with fewer than 4 neighbours.
// Returns how many lights were removed.
int peel_ring(std::map<int, std::set<int>>& grid) {
    std::vector<int> ring;
    for (const auto& [light, neighbours] : grid) {
        if (neighbours.size() < 4) {
            ring.push_back(light);
        }
    }

    for (int light : ring) {
        // unhook this light from each of its neighbours...
        for (int neighbour : grid[light]) {
            grid[neighbour].erase(light);
        }
        // ...then drop it from the grid entirely
        grid.erase(light);
    }

    return int(ring.size());
}

// ---------------------------------------------------------------------------
// Part 2 helpers
// ---------------------------------------------------------------------------

struct Point {
    int x;
    int y;
};

// Give every light a (row, col) position, in whatever orientation falls out.
// row goes in .x and col goes in .y.
//   - pick any corner (2 neighbours) as (0,0)
//   - walk along the edge from there to fill in row 0
//   - then each light's only unplaced neighbour is the one directly below it
std::map<int, Point> build_layout(const std::map<int, std::set<int>>& grid) {
    // Find a corner
    int corner = -1;
    for (const auto& [light, neighbours] : grid) {
        if (neighbours.size() == 2) {
            corner = light;
            break;
        }
    }

    std::set<int> placed;
    std::vector<std::vector<int>> rows;

    // Row 0: walk along the edge.
    // Edge lights have fewer than 4 neighbours; the light pointing inwards has 4,
    // so "next" is the unplaced neighbour with fewer than 4 neighbours.
    std::vector<int> first_row = {corner};
    placed.insert(corner);
    int current = corner;
    while (true) {
        int next = -1;
        for (int neighbour : grid.at(current)) {
            if (!placed.count(neighbour) && grid.at(neighbour).size() < 4) {
                next = neighbour;
                break;  // from the corner there are two choices - either is fine
            }
        }
        first_row.push_back(next);
        placed.insert(next);
        current = next;

        // Stop at the far corner - otherwise we'd turn it and keep walking round the edge
        if (grid.at(current).size() == 2) {
            break;
        }
    }
    rows.push_back(first_row);

    // Every following row: the light below each light is its one unplaced neighbour.
    // (Left, right and above are all placed already.)
    while (true) {
        std::vector<int> next_row;
        for (int light : rows.back()) {
            for (int neighbour : grid.at(light)) {
                if (!placed.count(neighbour)) {
                    next_row.push_back(neighbour);
                    break;
                }
            }
        }
        if (next_row.empty()) {
            break;  // that was the bottom row
        }
        for (int light : next_row) {
            placed.insert(light);
        }
        rows.push_back(next_row);
    }

    // Turn the rows into a lookup from light ID -> position
    std::map<int, Point> layout;
    for (int r = 0; r < int(rows.size()); r++) {
        for (int c = 0; c < int(rows[r].size()); c++) {
            layout[rows[r][c]] = {r, c};
        }
    }
    return layout;
}

// Rotate/flip a point into one of the 8 ways a square can face.
// Swapping x and y is a mirror along the diagonal; negating x or y is a flip.
// Between them, these cover all 4 rotations x flipped-or-not.
Point orient(Point p, bool swap, int sign_x, int sign_y) {
    if (swap) {
        return {sign_x * p.y, sign_y * p.x};
    }
    return {sign_x * p.x, sign_y * p.y};
}

int main() {
    std::ifstream file("inputs/day6_a.txt");
    std::string input_row;

    std::map<int, std::set<int>> grid;

    while (std::getline(file, input_row)) {
        parse_line(grid, input_row);
    }

    std::cout << '\n';
    std::cout << grid.size() << " lights in the grid\n";

    // Sanity check: count how many lights have 2, 3 and 4 neighbours.
    // For an N x N grid we expect 4 corners, 4*(N-2) edges and (N-2)^2 interior.
    std::map<size_t, int> degree_counts;
    for (const auto& [light, neighbours] : grid) {
        degree_counts[neighbours.size()]++;
    }
    for (const auto& [degree, count] : degree_counts) {
        std::cout << "  " << count << " lights with " << degree << " neighbours\n";
    }

    // Peeling destroys the grid, so keep an untouched copy for part 2
    std::map<int, std::set<int>> full_grid = grid;

    // Peel the onion until we're down to the middle
    int rounds = 0;
    while (grid.size() > 1) {
        int removed = peel_ring(grid);
        rounds++;
        std::cout << "Round " << rounds << ": removed " << removed << ", "
                  << grid.size() << " left\n";

        if (removed == 0) {
            std::cout << "Nothing removed - something's wrong with the grid!\n";
            return 1;
        }
    }

    if (grid.empty()) {
        // Happens with an even-sized grid - there's no single middle light
        std::cout << "No single middle light - grid must be an even size\n";
        return 1;
    }

    std::cout << "Part 1 answer: " << grid.begin()->first << '\n';

    // Part 2
    // Lay the grid out any old way, then try all 8 orientations until
    // lights 1, 2 and 3 all land on their required coordinates.

    std::map<int, Point> layout = build_layout(full_grid);

    std::map<int, Point> targets = {
        {1, {47, 30}},
        {2, {29, 59}},
        {3, {56, 35}},
    };
    const int wanted = 2026;

    for (bool swap : {false, true}) {
        for (int sign_x : {1, -1}) {
            for (int sign_y : {1, -1}) {
                // Light 1 decides where the grid sits: work out the shift that puts it on target
                Point one = orient(layout[1], swap, sign_x, sign_y);
                int shift_x = targets[1].x - one.x;
                int shift_y = targets[1].y - one.y;

                // Then check lights 2 and 3 also land where they should
                bool fits = true;
                for (const auto& [light, target] : targets) {
                    Point p = orient(layout[light], swap, sign_x, sign_y);
                    if (p.x + shift_x != target.x || p.y + shift_y != target.y) {
                        fits = false;
                    }
                }

                if (fits) {
                    Point p = orient(layout[wanted], swap, sign_x, sign_y);
                    std::cout << "Part 2 answer: " << p.x + shift_x << "," << p.y + shift_y << '\n';
                    return 0;
                }
            }
        }
    }

    std::cout << "No orientation fits - something's wrong!\n";
    return 1;
}
