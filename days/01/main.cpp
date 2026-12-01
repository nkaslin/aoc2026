// Advent of Code 2026 - Day 1
#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using ll = long long;

void part1(const vector<string>& lines) {
    int n = lines.size();
    vector<int> counts(1000, 0);
    for (string line: lines) {
        counts[stoi(line)]++;
    }
    auto cmp = [](pii left, pii right) {return (left.first < right.first);};
    priority_queue<pii, vector<pii>, decltype(cmp)> pq(cmp);
    for (int i=0; i<1000; i++) {
        if (counts[i] == 0) continue;
        pq.push({counts[i], i});
    }
    ll res = 1;
    for (int i=0; i<3; ++i) {
        res *= (ll) pq.top().second;
        pq.pop();
    }
    cout << res << '\n';
}

void part2(const vector<string>& lines) {
    int n = lines.size();
    vector<int> counts(1000, 0);
    for (string line: lines) {
        counts[stoi(line)]++;
    }
    auto cmp = [](pii left, pii right) {return (left.first > right.first);};
    priority_queue<pii, vector<pii>, decltype(cmp)> pq(cmp);
    for (int i=0; i<1000; i++) {
        if (counts[i] == 0) continue;
        pq.push({counts[i], i});
    }
    ll res = 1;
    for (int i=0; i<3; ++i) {
        res *= (ll) pq.top().second;
        pq.pop();
    }
    cout << res << '\n';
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
