#include <iostream>
#include <utility>
#include <vector>

#include "ReversiBoard.hpp"
#include "StaticReversiAI.hpp"

std::vector<int> toIntPriorities(std::vector<float> floatPriorities) {
    std::vector<int> intPriorities;
    std::vector<std::pair<int, float>> indexedPriorities(64);
    std::vector<int> intPriorities(64, 0);
    for (int i = 0; i < 64; ++i) {
        indexedPriorities[i] = std::make_pair(i, floatPriorities[i]);
    }
    std::sort(
        indexedPriorities.begin(), indexedPriorities.end(),
        [](const std::pair<int, float>& a, const std::pair<int, float>& b) {
            return a.second < b.second;
        });
    for (int rank = 0; rank < 64; ++rank) {
        int index = indexedPriorities[rank].first;
        intPriorities[index] = rank;
    }
    return intPriorities;
}


int main() {}
