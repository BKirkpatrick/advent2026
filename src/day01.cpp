#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <format>
#include <vector>
#include <algorithm>


int main(){
    std::unordered_map<std::string, uint32_t> freq;
    std::ifstream file("inputs/day1_a.txt");
    std::string our_input;
    while (std::getline(file, our_input))
    {
        ++freq[our_input];
    }
    // so here I have k,v pairs but I cant sort this map
    // so instead a common pattern is copy over to vector
    std::vector<std::pair<std::string, uint32_t>> sorted(freq.begin(), freq.end());

    // and then sort that vector
    std::sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b) {
            if (a.second != b.second) {
                return a.second > b.second;
            }
            return a.first < b.first;
        });

    for (const auto& [line, count] : sorted) {
        std::cout << line << ": " << count << '\n';
    }

    std::size_t n = 3;
    uint64_t prod = 1;

    for (std::size_t i = 0; i < n && i < sorted.size(); ++i) {
        prod *= std::stoull(sorted[i].first);
    }

    std::cout << "Prod of top " << n << ": " << prod << '\n';
    
    return 0;
}