#include <bits/stdc++.h>
using namespace std;

vector<pair<char, string>> G = {
    {'E', "TR"}, {'R', "+TR"}, {'R', ""},
    {'T', "FY"}, {'Y', "*FY"}, {'Y', ""},
    {'F', "(E)"}, {'F', "i"}
};

bool isNT(char c) { return isupper((unsigned char)c); }
string show(char c) { return c == 'R' ? "E'" : c == 'Y' ? "T'" : string(1, c); }
string showRhs(const string& r) {
    if (r.empty()) return "e";
    string s;
    for (char c : r) s += show(c);
    return s;
}

set<char> NT_set, TERM, nullable_set;
vector<char> nts;
map<char, set<char>> FIRST, FOLLOW;
map<pair<char, char>, int> M;
bool ll1 = true;

// FIRST of a string of symbols; 'nul' tells whether the whole string can vanish
set<char> firstOf(const string& s, bool& nul) {
    set<char> res;
    nul = true;
    for (char X : s) {
        if (!isNT(X)) { res.insert(X); nul = false; break; }
        res.insert(FIRST[X].begin(), FIRST[X].end());
        if (!nullable_set.count(X)) { nul = false; break; }
    }
    return res;
}

void computeSets() {
    for (auto& p : G) {
        if (!NT_set.count(p.first)) { NT_set.insert(p.first); nts.push_back(p.first); }
        for (char c : p.second) if (!isNT(c)) TERM.insert(c);
    }
    bool ch = true;
    while (ch) {
        ch = false;
        for (auto& p : G) {
            bool nul;
            set<char> f = firstOf(p.second, nul);
            for (char a : f) ch |= FIRST[p.first].insert(a).second;
            if (nul && !nullable_set.count(p.first)) { nullable_set.insert(p.first); ch = true; }
        }
    }
    FOLLOW[G[0].first].insert('$');
    ch = true;
    while (ch) {
        ch = false;
        for (auto& p : G) {
            const string& r = p.second;
            for (size_t i = 0; i < r.size(); i++) {
                if (!isNT(r[i])) continue;
                bool nul;
                set<char> f = firstOf(r.substr(i + 1), nul);
                for (char a : f) ch |= FOLLOW[r[i]].insert(a).second;
                if (nul) {
                    set<char> fl = FOLLOW[p.first];
                    for (char a : fl) ch |= FOLLOW[r[i]].insert(a).second;
                }
            }
        }
    }
}

void setCell(char A, char a, int p) {
    auto it = M.find({A, a});
    if (it != M.end() && it->second != p) {
        cout << "Conflict at M[" << show(A) << "," << a << "] -> grammar is not LL(1)\n";
        ll1 = false;
        return;
    }
    M[{A, a}] = p;
}

void buildTable() {
    for (size_t p = 0; p < G.size(); p++) {
        bool nul;
        set<char> f = firstOf(G[p].second, nul);
        for (char a : f) setCell(G[p].first, a, p);
        if (nul) for (char b : FOLLOW[G[p].first]) setCell(G[p].first, b, p);
    }
}

void printSets() {
    cout << "FIRST sets:\n";
    for (char A : nts) {
        cout << "  FIRST(" << show(A) << ") = { ";
        for (char a : FIRST[A]) cout << a << ' ';
        cout << (nullable_set.count(A) ? "e " : "") << "}\n";
    }
    cout << "FOLLOW sets:\n";
    for (char A : nts) {
        cout << "  FOLLOW(" << show(A) << ") = { ";
        for (char a : FOLLOW[A]) cout << a << ' ';
        cout << "}\n";
    }
}

vector<char> termCols() {
    vector<char> ts(TERM.begin(), TERM.end());
    ts.push_back('$');
    return ts;
}

void printTable() {
    vector<char> ts = termCols();
    cout << "\nPredictive parsing table:\n" << setw(6) << " ";
    for (char a : ts) cout << setw(12) << a;
    cout << "\n";
    for (char A : nts) {
        cout << setw(6) << show(A);
        for (char a : ts) {
            auto it = M.find({A, a});
            string cell = it == M.end() ? "" : show(A) + "->" + showRhs(G[it->second].second);
            cout << setw(12) << cell;
        }
        cout << "\n";
    }
}

string normalize(const string& s) {
    string r;
    for (size_t k = 0; k < s.size();) {
        if (isspace((unsigned char)s[k])) { k++; continue; }
        if (isalnum((unsigned char)s[k])) {
            while (k < s.size() && isalnum((unsigned char)s[k])) k++;
            r += 'i';
        } else
            r += s[k++];
    }
    return r;
}

void row(const string& a, const string& b, const string& c) {
    cout << left << setw(18) << a << setw(18) << b << c << right << "\n";
}

void parse(string w) {
    w += '$';
    vector<char> st = {'$', G[0].first};  // top of stack = back
    size_t ip = 0;
    cout << "\n";
    row("Stack", "Input", "Action");
    while (true) {
        string s;
        for (int i = (int)st.size() - 1; i >= 0; i--) s += show(st[i]);
        string in = w.substr(ip);
        char X = st.back(), a = w[ip];
        if (X == '$' && a == '$') { row(s, in, "Accept"); cout << "\nString ACCEPTED\n"; return; }
        if (!isNT(X)) {
            if (X == a) { row(s, in, string("match ") + a); st.pop_back(); ip++; }
            else { row(s, in, "Error"); cout << "\nString REJECTED (expected '" << X << "', found '" << a << "')\n"; return; }
        } else {
            auto it = M.find({X, a});
            if (it == M.end()) { row(s, in, "Error"); cout << "\nString REJECTED (no entry M[" << show(X) << "," << a << "])\n"; return; }
            const string& rhs = G[it->second].second;
            row(s, in, show(X) + " -> " + showRhs(rhs));
            st.pop_back();
            for (int i = (int)rhs.size() - 1; i >= 0; i--) st.push_back(rhs[i]);
        }
    }
}

int main() {
    computeSets();
    buildTable();
    printSets();
    printTable();
    if (!ll1) return 0;
    string line;
    cout << "\nEnter expression: ";
    getline(cin, line);
    parse(normalize(line));
    return 0;
}
