#include <iostream>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

vector<string> format_input(istream& file) {
    vector<string> lines;
    string line;
    while (getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

vector<vector<char>> format_grid_input(istream& file) {
    vector<vector<char>> grid;
    string line;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        grid.emplace_back(line.begin(), line.end());
    }
    return grid;
}

template <typename T>
void print_input(vector<T> lines) {
    for (const auto& line : lines) {
        cout << line << "\n";
    }
}

template <typename T>
void print_grid(const vector<vector<T>>& grid) {
    for (const auto& row : grid) {
        for (const auto& item : row) {
            cout << item << '\t';
        }
        cout << endl;
    }
}

int main() {
    ifstream file("./day_03/day_03.txt");
    if (!file) { cerr << "can't open file\n"; return 1; }

    vector<vector<char>> grid = format_grid_input(file);
    // print_grid(grid);
    int m = grid.size(), n = grid[0].size();

    using P = pair<int, int>;
    vector<P> pts;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '#') pts.push_back({i, j});
        }
    }
    set<P> point_set(pts.begin(), pts.end());
    auto has = [&](int r, int c) { return point_set.count({r, c}) > 0; };

    // Each pair of trees is treated as one side of a square. The other two
    // corners come from rotating the side vector by +/-90 degrees. A square
    // has 4 sides, so it is found 4 times; divide by 4 at the end.
    long long hits = 0;
    for (size_t i = 0; i < pts.size(); i++) {
        auto [r1, c1] = pts[i];
        for (size_t j = i + 1; j < pts.size(); j++) {
            auto [r2, c2] = pts[j];
            int dr = r2 - r1, dc = c2 - c1;
            if (has(r1 + dc, c1 - dr) && has(r2 + dc, c2 - dr)) hits++;
            if (has(r1 - dc, c1 + dr) && has(r2 - dc, c2 + dr)) hits++;
        }
    }

    cout << hits / 4 << endl;

    return 0;
}
