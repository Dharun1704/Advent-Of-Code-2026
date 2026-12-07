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
    ifstream file("./day_04/day_04.txt");
    if (!file) { cerr << "can't open file\n"; return 1; }

    vector<string> lines = format_input(file);

    long long total = 0;  
    
    for(auto& line : lines) {
        int n = line.size();
        int ans = 0;
        for (int repeat_interval = 1; repeat_interval <= n; repeat_interval++) {
            bool is_possible = true;
            for (int group = 0; group < repeat_interval; group++) {
                set<char> known_colors;
                for (int i = group; i < n; i+= repeat_interval)
                    if (line[i] != '?') known_colors.insert(line[i]);
                if (known_colors.size() > 1) {
                    is_possible = false;
                    break;
                }
            }
            if (is_possible) {
                ans += repeat_interval;
                break;
            }
        }
        total += ans;
    }

    cout << total << endl;
    return 0;
}
