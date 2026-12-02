// Advent of Code 2026 - Day DAYNUM
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void part1(const vector<string>& lines) {
    string s = "roygbv";
    int ptr = 0, res = 0;
    string instr = lines[0];

    for (auto i: instr) {
        res++;
        ptr = (ptr + 1) % 6;
        while (s[ptr] != i) {
            ptr = (ptr + 1) % 6;
            res++;
        }
    }
    cout << res << '\n';
}

void part2(const vector<string>& lines) {
    cout << lines[0].length() * 6 - 5 << '\n';
}

// usage: ./main <input-file> <1|2>
int main(int argc, char** argv) {
    if (argc != 3) { cerr << "usage: " << argv[0] << " <input-file> <1|2>\n"; return 1; }
    const string path = argv[1];
    const int part = atoi(argv[2]);

    ifstream in(path);
    if (!in) { cerr << "cannot open " << path << "\n"; return 1; }

    vector<string> lines;
    for (string line; getline(in, line);) lines.push_back(line);

    if (part == 1) part1(lines);
    else if (part == 2) part2(lines);
    else { cerr << "part must be 1 or 2\n"; return 1; }
}
