#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool check1(const vector<string>& grid, int i, int j, int k) {
    return (grid[i][j+k] == '#') && (grid[i+k][j] == '#') && (grid[i+k][j+k] == '#');
}

void part1(const vector<string>& grid) {
    int n = grid.size(), m = grid[0].length();
    int res = 0;
    for (int i=0; i<n; ++i) {
        for (int j=0; j<m; ++j) {
            if (grid[i][j] == '.') continue;
            for (int k=1; k<min(n-i, m-j); ++k) {
                res += check1(grid, i, j, k);
            }
        }
    }
    cout << res << '\n';
}

bool check2(const vector<string>& grid, int n, int m, int i, int j, int x, int y) {
    int cur_x = j + x, cur_y = i + y;
    if ((cur_x < 0) || (cur_x >= m) || (cur_y < 0) || (cur_y >= n)) return false;
    if (grid[cur_y][cur_x] == '.') return false;
    cur_x += -y;
    cur_y += x;
    if ((cur_x < 0) || (cur_x >= m) || (cur_y < 0) || (cur_y >= n)) return false;
    if (grid[cur_y][cur_x] == '.') return false;
    cur_x += -x;
    cur_y += -y;
    if ((cur_x < 0) || (cur_x >= m) || (cur_y < 0) || (cur_y >= n)) return false;
    if (grid[cur_y][cur_x] == '.') return false;
    return true;
}

void part2(const vector<string>& grid) {
    int n = grid.size(), m = grid[0].length();
    int res = 0;
    for (int i=0; i<n; ++i) {
        for (int j=0; j<m; ++j) {
            if (grid[i][j] == '.') continue;
            for (int x=0; x<m-j; ++x) {
                for (int y=1; y<n-i; ++y) {
                    res += check2(grid, n, m, i, j, x, y);
                }
            }
        }
    }
    cout << res <<  '\n';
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
