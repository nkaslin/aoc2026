#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool check(string& s, int l) {
    vector<char> instr(l, '?');
    for (int i=0; i < (int) s.length(); i++) {
        if (s[i] == '?' || s[i] == instr[i%l]) continue;
        if (instr[i%l] != '?') return false;
        instr[i%l] = s[i];
    }
    return true;
}

void part1(const vector<string>& lines) {
    int res = 0;
    for (auto line: lines) {
        int n = line.length();
        for (int i=1; i<=n; i++) {
            if (check(line, i)) {
                res += i;
                break;
            }
        }
    }
    cout << res << '\n';
}

void part2(const vector<string>& lines) {
    string line = "";
    for (auto ln: lines) {
        line = line + ln;
    }
    part1({line});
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
