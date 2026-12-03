import os

import datetime as dt
day = (dt.datetime.now()).day
year = dt.datetime.now().year

prefix = f"day_{str(day).zfill(2)}"

CPP_TEMPLATE = """#include <iostream>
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
    ifstream file("./__PREFIX__/__PREFIX__.txt");
    if (!file) { cerr << "can't open file\\n"; return 1; }

    vector<string> lines = format_input(file);

    return 0;
}
"""

if not prefix in os.listdir():
    os.mkdir(prefix)
    os.chdir(prefix)
    os.mkdir("C++ executables")  # g++ won't create the output folder itself
    for part in ("p1", "p2"):
        with open(f"./{prefix}_{part}.py", "w") as fout:
            fout.write(f"""with open("./{prefix}/{prefix}.txt") as fin:
        lines = fin.readlines()

""")
    for part in ("p1", "p2"):
        with open(f"./{prefix}_{part}.cpp", "w") as fout:
            fout.write(CPP_TEMPLATE.replace("__PREFIX__", prefix))
    open(f"./{prefix}.txt", "w")