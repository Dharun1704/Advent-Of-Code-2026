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

void print_input(vector<string> lines) {
    for (const string& line : lines) {
        cout << line << "\n";
    }
}

int main() {
    ifstream file("./day_01/day_01.txt");
    if (!file) { cerr << "can't open file\n"; return 1; } 

    vector<string> lines = format_input(file);

    vector<int> nums(lines.size());
    transform(lines.begin(), lines.end(), nums.begin(),  
    ///> Inline lambda function 
    ///> [] is the capture list. It's empty because the function doesn't use any outside variables.
    ///> (const string& str) takes each element
    [](const string& str) {return stoi(str); }); 
                                                
    unordered_map<int, int> freq;
    for(int num : nums) {
        freq[num]++;
    }

    ///> min-heap of the freq and keep size <= 3
    using P = pair<int, int>;
    priority_queue<P, vector<P>> heap;

    for (const auto& [key, val] : freq) {
        heap.push({val, key});
        if (heap.size() > 3) heap.pop();
    }

    long long ans = 1;

    while (!heap.empty()) {
        ans *= heap.top().second;
        heap.pop();
    }

    cout << ans << '\n';

    if (ans == 388672872) cout << "True!\n";
    else cout << "False!\n";

    return 0;
}