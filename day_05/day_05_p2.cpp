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

int press_machine(int value, string cmd) {
    string display = to_string(value);
    if (all_of(cmd.begin(), cmd.end(), ::isdigit)) return stoi(display + cmd);
    else if (cmd[0] == '*') return (value * stoi(cmd.substr(1)));
    else if (cmd[0] == '/') return (value / stoi(cmd.substr(1))); 
    else if (cmd.find("->") != string::npos) {
        size_t pos = cmd.find("->");
        string first = cmd.substr(0, pos);
        string second = cmd.substr(pos + 2);
        size_t i = 0;
        while ((i = display.find(first, i)) != string::npos) {
            display.replace(i, first.size(), second);
            i += second.size();
        }
        return stoi(display);
    }
    else if (cmd == "oct") {
        stringstream ss;
        ss << oct << value;
        return stoi(ss.str());
    }
    else if (cmd == "bksp") {
        string rest = display.substr(0, display.size() - 1);
        return rest.empty() ? 0 : stoi(rest);
    }
    return value;
}


int main() {
    ifstream file("./day_05/day_05.txt");
    if (!file) { cerr << "can't open file\n"; return 1; }

    vector<string> components;
    istringstream ss(format_input(file)[0]);
    string str;
    while(ss >> str) {
        if (!str.empty() && str.back() == '\r') str.pop_back();
        components.push_back(str.substr(1, str.size() - 2));
    }
    
    vector<bool> seen(10000, false);
    seen[0] = true;
    vector<int> stack;
    stack.push_back(0);

    long long total_sum = 0;
    
    while(!stack.empty()) {
        int value = stack.back();
        stack.pop_back();

        for (const auto& p : components) {
            int curr_display = press_machine(value, p);
            if (curr_display >= 0 && curr_display <= 9999 && !seen[curr_display]) {
                seen[curr_display] = true;
                total_sum += curr_display;
                stack.push_back(curr_display);
            }
        }
    }

    cout << "\n" << total_sum << "\n";

    return 0;
}
