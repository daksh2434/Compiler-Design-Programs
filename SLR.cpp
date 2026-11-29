#include <bits/stdc++.h>
using namespace std;

typedef set<pair<int, int>> State;  // item = (production no., dot position)

vector<pair<char, string>> G = {
    {'Z', "E"},
    {'E', "E+T"}, {'E', "T"},
    {'T', "T*F"}, {'T', "F"},
    {'F', "(E)"}, {'F', "i"}
};

set<char> NT, TERM, nullable_set;
vector<char> nts;
map<char, set<char>> FIRST, FOLLOW;
vector<State> C;
map<State, int> idOf;
map<pair<int, char>, int> GO;
map<pair<int, char>, string> ACTION;
bool conflict = false;

bool isNT(char c) { return isupper((unsigned char)c); }

string prodStr(int p) {
    return string(1, G[p].first) + " -> " + (G[p].second.empty() ? "e" : G[p].second);
}
string itemStr(int p, int d) {
    const string& r = G[p].second;
    return string(1, G[p].first) + " -> " + r.substr(0, d) + "." + r.substr(d);
}

//FIRST / FOLLOW
void computeSets() {
    for (auto& p : G) {
        if (!NT.count(p.first)) { NT.insert(p.first); nts.push_back(p.first); }
        for (char c : p.second) if (!isNT(c)) TERM.insert(c);
    }
    TERM.insert('$');

    bool ch = true;
    while (ch) {
        ch = false;
        for (auto& p : G) {
            bool allNull = true;
            for (char X : p.second) {
                if (!isNT(X)) { ch |= FIRST[p.first].insert(X).second; allNull = false; break; }
                set<char> f = FIRST[X];
                for (char a : f) ch |= FIRST[p.first].insert(a).second;
                if (!nullable_set.count(X)) { allNull = false; break; }
            }
            if (allNull && !nullable_set.count(p.first)) { nullable_set.insert(p.first); ch = true; }
        }
    }

    FOLLOW[G[0].second[0]].insert('$');
    ch = true;
    while (ch) {
        ch = false;
        for (auto& p : G) {
            const string& r = p.second;
            for (size_t i = 0; i < r.size(); i++) {
                if (!isNT(r[i])) continue;
                bool allNull = true;
                for (size_t j = i + 1; j < r.size() && allNull; j++) {
                    char Y = r[j];
                    if (!isNT(Y)) { ch |= FOLLOW[r[i]].insert(Y).second; allNull = false; }
                    else {
                        set<char> f = FIRST[Y];
                        for (char a : f) ch |= FOLLOW[r[i]].insert(a).second;
                        if (!nullable_set.count(Y)) allNull = false;
                    }
                }
                if (allNull) {
                    set<char> fl = FOLLOW[p.first];
                    for (char a : fl) ch |= FOLLOW[r[i]].insert(a).second;
                }
            }
        }
    }
}

//LR(0) item sets
State closure(State I) {
    vector<pair<int, int>> work(I.begin(), I.end());
    while (!work.empty()) {
        auto [p, d] = work.back();
        work.pop_back();
        const string& r = G[p].second;
        if (d < (int)r.size() && isNT(r[d]))
            for (int q = 0; q < (int)G.size(); q++)
                if (G[q].first == r[d] && I.insert({q, 0}).second) work.push_back({q, 0});
    }
    return I;
}

State gotoSet(const State& I, char X) {
    State J;
    for (auto [p, d] : I)
        if (d < (int)G[p].second.size() && G[p].second[d] == X) J.insert({p, d + 1});
    return closure(J);
}

void buildStates() {
    State I0 = closure({{0, 0}});
    C.push_back(I0);
    idOf[I0] = 0;
    for (size_t i = 0; i < C.size(); i++) {
        set<char> syms;
        for (auto [p, d] : C[i])
            if (d < (int)G[p].second.size()) syms.insert(G[p].second[d]);
        for (char X : syms) {
            State J = gotoSet(C[i], X);
            if (!idOf.count(J)) { idOf[J] = C.size(); C.push_back(J); }
            GO[{(int)i, X}] = idOf[J];
        }
    }
}

// ACTION table
void addAct(int s, char a, const string& v) {
    auto it = ACTION.find({s, a});
    if (it != ACTION.end() && it->second != v) {
        cout << "Conflict in state " << s << " on '" << a << "': " << it->second << " / " << v << "\n";
        conflict = true;
        return;
    }
    ACTION[{s, a}] = v;
}

void buildTable() {
    for (int i = 0; i < (int)C.size(); i++)
        for (auto [p, d] : C[i]) {
            const string& r = G[p].second;
            if (d < (int)r.size()) {
                if (!isNT(r[d])) addAct(i, r[d], "s" + to_string(GO[{i, r[d]}]));
            } else if (p == 0)
                addAct(i, '$', "acc");
            else
                for (char a : FOLLOW[G[p].first]) addAct(i, a, "r" + to_string(p));
        }
}

//printing
vector<char> termCols() {
    vector<char> ts(TERM.begin(), TERM.end());
    ts.erase(remove(ts.begin(), ts.end(), '$'), ts.end());
    ts.push_back('$');
    return ts;
}

void printAll() {
    cout << "Productions:\n";
    for (size_t p = 0; p < G.size(); p++) cout << "  (" << p << ") " << prodStr(p) << "\n";

    cout << "\nFOLLOW sets:\n";
    for (char A : nts) {
        cout << "  FOLLOW(" << A << ") = { ";
        for (char a : FOLLOW[A]) cout << a << ' ';
        cout << "}\n";
    }

    cout << "\nLR(0) item sets (" << C.size() << " states):\n";
    for (size_t i = 0; i < C.size(); i++) {
        cout << "I" << i << ":\n";
        for (auto [p, d] : C[i]) cout << "    " << itemStr(p, d) << "\n";
    }

    vector<char> ts = termCols();
    cout << "\nSLR parsing table:\n" << setw(6) << "State";
    for (char a : ts) cout << setw(6) << a;
    for (char A : nts) if (A != G[0].first) cout << setw(6) << A;
    cout << "\n";
    for (int i = 0; i < (int)C.size(); i++) {
        cout << setw(6) << i;
        for (char a : ts) {
            auto it = ACTION.find({i, a});
            cout << setw(6) << (it == ACTION.end() ? "" : it->second);
        }
        for (char A : nts) if (A != G[0].first) {
            auto it = GO.find({i, A});
            cout << setw(6) << (it == GO.end() ? "" : to_string(it->second));
        }
        cout << "\n";
    }
    cout << "\n";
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
    cout << left << setw(26) << a << setw(16) << b << c << right << "\n";
}

//parsing
void parse(string w) {
    w += '$';
    vector<int> st = {0};
    vector<char> sym;
    size_t ip = 0;
    row("Stack", "Input", "Action");

    while (true) {
        string stk = "0";
        for (size_t i = 0; i < sym.size(); i++) { stk += sym[i]; stk += to_string(st[i + 1]); }
        string in = w.substr(ip);
        int s = st.back();
        char a = w[ip];

        auto it = ACTION.find({s, a});
        if (it == ACTION.end()) {
            row(stk, in, "Error");
            cout << "\nString REJECTED (no action in state " << s << " on '" << a << "')\n";
            return;
        }
        string act = it->second;
        if (act == "acc") { row(stk, in, "Accept"); cout << "\nString ACCEPTED\n"; return; }
        if (act[0] == 's') {
            row(stk, in, "Shift " + act.substr(1));
            sym.push_back(a);
            st.push_back(stoi(act.substr(1)));
            ip++;
        } else {
            int p = stoi(act.substr(1));
            row(stk, in, "Reduce by " + prodStr(p));
            for (size_t k = 0; k < G[p].second.size(); k++) { st.pop_back(); sym.pop_back(); }
            auto g = GO.find({st.back(), G[p].first});
            if (g == GO.end()) { cout << "\nString REJECTED (missing GOTO)\n"; return; }
            sym.push_back(G[p].first);
            st.push_back(g->second);
        }
    }
}

int main() {
    computeSets();
    buildStates();
    buildTable();
    printAll();
    if (conflict) { cout << "Grammar is NOT SLR(1).\n"; return 0; }

    string line;
    cout << "Enter expression: ";
    getline(cin, line);
    cout << "\n";
    parse(normalize(line));
    return 0;
}
