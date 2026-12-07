#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int append(int x, int A) {
    return 10 * x + A;
}

int replace(int x, int A, int B) {
    if (x == 0 && A == 0) return B;
    int res = 0;
    int mult = 1;
    while (x != 0) {
        int nxt = x % 10;
        x /= 10;
        res += ((nxt == A) ? B : nxt) * mult;
        mult *= 10;
    }
    return res;
}

int oct(int x) {
    vector<int> digits;
    while (x > 0) {
        digits.push_back(x % 8);
        x /= 8;
    }
    int mult = 1, res = 0;
    for (int i=0; i<(int) digits.size(); i++) {
        res += mult * digits[i];
        mult *= 10;
    }
    return res;
}

int bksp(int x) {
    return x / 10;
}

int find_next_ptr(string& buttons, int ptr) {
    int nxt_ptr = ptr;
    while (buttons[nxt_ptr] != '[') {
        if (nxt_ptr == (int) buttons.length()) {
            return 1000;
        }
        nxt_ptr++;
    }
    return ++nxt_ptr;
}

int apply(string& buttons, int ptr, int cur) {
    if (buttons[ptr] == 'o') {
        return oct(cur);
    } else if (buttons[ptr] == 'b') {
        return bksp(cur);
    } else if (buttons[ptr] == '*') {
        int A = buttons[ptr+1] - 48;
        return cur * A;
    } else if (buttons[ptr] == '/') {
        int A = buttons[ptr+1] - 48;
        return cur / A;
    } else if (buttons[ptr + 1] == '-') {
        int A = buttons[ptr] - 48, B = buttons[ptr + 3] - 48;
        return replace(cur, A, B);
    } else {
        int A = buttons[ptr] - 48;
        return append(cur, A);
    }
}

void part1(const vector<string>& lines) {
    string buttons = lines[0];
    unordered_set<int> res;
    int len = buttons.length();
    for (int i=1; i<len; i=find_next_ptr(buttons, i)) {
        res.insert(apply(buttons, i, 0));
        for (int j=1; j<len; j=find_next_ptr(buttons, j)) {
            res.insert(apply(buttons, j, apply(buttons, i, 0)));
            for (int k=1; k<len; k=find_next_ptr(buttons, k)) {
                res.insert(apply(buttons, k, apply(buttons, j, apply(buttons, i, 0))));
            }
        }
    }    
    cout << accumulate(res.begin(), res.end(), 0LL) << '\n';
}

void part2(const vector<string>& lines) {
    string buttons = lines[0];
    int len = buttons.length();
    unordered_set<int> res;
    vector<int> cur = {0};
    
    int y;
    while (!cur.empty()) {
        vector<int> nxt = {};
        for (auto x: cur) {
            for (int i=1; i<len; i=find_next_ptr(buttons, i)) {
                y = apply(buttons, i, x);
                if (y > 9999) continue;
                if (res.find(y) == 0) {
                    nxt.push_back(y);
                    res.insert(y);
                }
            }
        }
        cur = nxt;
    }
    cout << accumulate(res.begin(), res.end(), 0LL) << '\n';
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
