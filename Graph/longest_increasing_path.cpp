// Longest strictly increasing path in a rectangular grid (four directions).
// Run from the repository root:
// g++ -std=c++17 Graph/longest_increasing_path.cpp -o lip && ./lip
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using Grid = std::vector<std::vector<int>>;

int longestIncreasingPath(const Grid& grid) {
    if (grid.empty() || grid.front().empty()) return 0;
    const int rows = static_cast<int>(grid.size());
    const int cols = static_cast<int>(grid.front().size());
    Grid indegree(rows, std::vector<int>(cols));
    std::queue<std::pair<int, int>> ready;

    // Each edge points uphill, so a cycle is impossible.
    auto forEachHigher = [&](int i, int j, auto visit) {
        constexpr int step[] = {-1, 0, 1, 0, -1};
        for (int k = 0; k < 4; ++k) {
            int r = i + step[k], c = j + step[k + 1];
            if (r >= 0 && r < rows && c >= 0 && c < cols &&
                grid[r][c] > grid[i][j]) {
                visit(r, c);
            }
        }
    };

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            forEachHigher(i, j, [&](int r, int c) { ++indegree[r][c]; });

    // Wait until all incoming edges have been counted before choosing sources.
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            if (indegree[i][j] == 0) ready.emplace(i, j);

    // A cell enters the next layer when its last smaller neighbor is removed.
    // Its layer is therefore 1 + the maximum layer of its predecessors.
    int layers = 0;
    while (!ready.empty()) {
        ++layers;
        for (auto remaining = ready.size(); remaining > 0; --remaining) {
            auto [i, j] = ready.front();
            ready.pop();
            forEachHigher(i, j, [&](int r, int c) {
                if (--indegree[r][c] == 0) ready.emplace(r, c);
            });
        }
    }
    return layers;  // O(rows * cols) time and auxiliary space.
}

int main() {
    const std::vector<std::pair<Grid, int>> cases = {
        {{}, 0},
        {{{}}, 0},
        {{{42}}, 1},
        {{{7, 7}, {7, 7}}, 1},
        {{{4, 3, 2, 1}}, 4},
        {{{-3}, {-2}, {-1}}, 3},
        {{{1, 2, 3}, {6, 5, 4}}, 6},
        {{{1, 6}, {2, 5}, {3, 4}}, 6},
        {{{9, 9, 4}, {6, 6, 8}, {2, 1, 1}}, 4},
        {{{1, 3}, {3, 2}}, 2}  // Diagonal moves would incorrectly give 3.
    };
    int index = 0;
    for (const auto& [grid, expected] : cases) {
        ++index;
        int actual = longestIncreasingPath(grid);
        if (actual != expected) {
            std::cerr << "Case " << index << " expected " << expected
                      << ", got " << actual << '\n';
            return 1;
        }
    }
    std::cout << cases.size() << " cases passed\n";
}
