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
#include <filesystem>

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
    cerr << filesystem::current_path() << '\n';

    ifstream file("./day_03/day_03.txt");
    if (!file) { cerr << "can't open file\n"; return 1; }

    vector<vector<char>> grid = format_grid_input(file);
    // print_grid(grid);
    int m = grid.size(), n = grid[0].size();
    int squares = 0;

    for (int k = 1; k <= min(m, n); k++) {
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '#')
                    if (i + k < m && j + k < n &&
                        grid[i + k][j] == '#' && 
                        grid[i][j + k] == '#' &&
                        grid[i + k][j + k] == '#') squares++;
            }
        }
    }

    cout << squares << endl;
    cout << ((squares == 366) ? "TRUE!\n" : "FALSE!\n"); 
    return 0;
}
