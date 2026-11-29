#include <bits/stdc++.h>
using namespace std;

map<char, vector<string>> G = {
    {'S', {"cAd"}},
    {'A', {"ab", "a"}}
};
char START = 'S';

string w;
vector<pair<char, string>> used;  // productions on the current path

bool isNT(char c) { return isupper((unsigned char)c); }
string ind(int d) { return string(2 * d, ' '); }

// form = symbols still to be matched, pos = position in the input
bool derive(const string& form, size_t pos, int depth) {
    if (depth > 60) return false;  // protects against left recursion
    if (form.empty()) return pos == w.size();

    char X = form[0];
    string rest = form.substr(1);

    if (!isNT(X)) {
        if (pos < w.size() && w[pos] == X) {
            cout << ind(depth) << "match '" << X << "'\n";
            if (derive(rest, pos + 1, depth)) return true;
            cout << ind(depth) << "un-match '" << X << "'  (backtrack)\n";
            return false;
        }
        cout << ind(depth) << "mismatch: need '" << X << "', have '"
             << (pos < w.size() ? string(1, w[pos]) : string("end of input")) << "'  -> FAIL\n";
        return false;
    }

    for (const string& alt : G[X]) {
        cout << ind(depth) << "try " << X << " -> " << (alt.empty() ? "e" : alt) << "\n";
        used.push_back({X, alt});
        if (derive(alt + rest, pos, depth + 1)) return true;
        used.pop_back();
        cout << ind(depth) << "backtrack from " << X << " -> " << (alt.empty() ? "e" : alt) << "\n";
    }
    return false;
}

void printDerivation() {
    string cur(1, START);
    cout << "\nLeftmost derivation:\n  " << cur;
    for (auto& p : used) {
        size_t i = cur.find(p.first);  // leftmost non-terminal
        for (size_t k = 0; k < cur.size(); k++)
            if (isNT(cur[k])) { i = k; break; }
        cur = cur.substr(0, i) + p.second + cur.substr(i + 1);
        cout << "  =>  " << (cur.empty() ? "e" : cur);
    }
    cout << "\n";
}

int main() {
    string line;
    cout << "Enter string: ";
    getline(cin, line);
    for (char c : line) if (!isspace((unsigned char)c)) w += c;
    cout << "\n";

    if (derive(string(1, START), 0, 0)) {
        printDerivation();
        cout << "\nString ACCEPTED\n";
    } else
        cout << "\nString REJECTED (all alternatives exhausted)\n";
    return 0;
}
