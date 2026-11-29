#include <bits/stdc++.h>
using namespace std;

typedef tuple<int, int, char> Item;  // (production no., dot position, lookahead)
typedef set<Item> State;

vector<pair<char, string>> G = {
    {'Z', "S"},
    {'S', "CC"},
    {'C', "cC"},
    {'C', "d"}
};

set<char> NT, TERM, nullable_set;
vector<char> nts;
map<char, set<char>> FIRST;

vector<State> C;                       // canonical LR(1) states
map<State, int> idOf;
map<pair<int, char>, int> GO1;         // LR(1) transitions

vector<State> M;                       // merged LALR states
map<pair<int, char>, int> GO;          // LALR transitions
map<pair<int, char>, string> ACTION;
bool conflict = false;

bool isNT(char c) { return isupper((unsigned char)c); }

string prodStr(int p) {
    return string(1, G[p].first) + " -> " + (G[p].second.empty() ? "e" : G[p].second);
}

//FIRST
void computeFirst() {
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
}

set<char> firstOf(const string& beta, char la) {  // FIRST(beta la)
    set<char> res;
    for (char X : beta) {
        if (!isNT(X)) { res.insert(X); return res; }
        res.insert(FIRST[X].begin(), FIRST[X].end());
        if (!nullable_set.count(X)) return res;
    }
    res.insert(la);
    return res;
}

//canonical LR(1) item sets
State closure(State I) {
    vector<Item> work(I.begin(), I.end());
    while (!work.empty()) {
        auto [p, d, la] = work.back();
        work.pop_back();
        const string& r = G[p].second;
        if (d < (int)r.size() && isNT(r[d])) {
            set<char> f = firstOf(r.substr(d + 1), la);
            for (int q = 0; q < (int)G.size(); q++)
                if (G[q].first == r[d])
                    for (char b : f)
                        if (I.insert({q, 0, b}).second) work.push_back({q, 0, b});
        }
    }
    return I;
}

State gotoSet(const State& I, char X) {
    State J;
    for (auto [p, d, la] : I)
        if (d < (int)G[p].second.size() && G[p].second[d] == X) J.insert({p, d + 1, la});
    return closure(J);
}

void buildCLR() {
    State I0 = closure({{0, 0, '$'}});
    C.push_back(I0);
    idOf[I0] = 0;
    for (size_t i = 0; i < C.size(); i++) {
        set<char> syms;
        for (auto [p, d, la] : C[i])
            if (d < (int)G[p].second.size()) syms.insert(G[p].second[d]);
        for (char X : syms) {
            State J = gotoSet(C[i], X);
            if (!idOf.count(J)) { idOf[J] = C.size(); C.push_back(J); }
            GO1[{(int)i, X}] = idOf[J];
        }
    }
}

//merge states with the same core -> LALR
vector<vector<int>> groups;  // groups[k] = CLR states merged into LALR state k

void mergeStates() {
    map<set<pair<int, int>>, int> coreId;
    vector<int> newId(C.size());
    for (size_t i = 0; i < C.size(); i++) {
        set<pair<int, int>> core;
        for (auto [p, d, la] : C[i]) core.insert({p, d});
        if (!coreId.count(core)) {
            coreId[core] = M.size();
            M.push_back(State());
            groups.push_back({});
        }
        newId[i] = coreId[core];
        M[newId[i]].insert(C[i].begin(), C[i].end());
        groups[newId[i]].push_back(i);
    }
    for (auto& [k, v] : GO1) GO[{newId[k.first], k.second}] = newId[v];
}

//ACTION table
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
    for (int i = 0; i < (int)M.size(); i++)
        for (auto [p, d, la] : M[i]) {
            const string& r = G[p].second;
            if (d < (int)r.size()) {
                if (!isNT(r[d])) addAct(i, r[d], "s" + to_string(GO[{i, r[d]}]));
            } else if (p == 0 && la == '$')
                addAct(i, '$', "acc");
            else if (p != 0)
                addAct(i, la, "r" + to_string(p));
        }
}

//printing
void printState(const State& I) {
    map<pair<int, int>, set<char>> g;
    for (auto [p, d, la] : I) g[{p, d}].insert(la);
    for (auto& [k, las] : g) {
        const string& r = G[k.first].second;
        cout << "    [" << G[k.first].first << " -> " << r.substr(0, k.second) << "." << r.substr(k.second) << ", ";
        bool first = true;
        for (char a : las) { cout << (first ? "" : "/") << a; first = false; }
        cout << "]\n";
    }
}

vector<char> termCols() {
    vector<char> ts(TERM.begin(), TERM.end());
    ts.erase(remove(ts.begin(), ts.end(), '$'), ts.end());
    ts.push_back('$');
    return ts;
}

void printAll() {
    cout << "Productions:\n";
    for (size_t p = 0; p < G.size(); p++) cout << "  (" << p << ") " << prodStr(p) << "\n";

    cout << "\nCanonical LR(1) collection has " << C.size() << " states.\n";
    cout << "After merging states with the same core, LALR has " << M.size() << " states.\n";
    for (size_t k = 0; k < groups.size(); k++)
        if (groups[k].size() > 1) {
            cout << "  merged CLR states { ";
            for (int s : groups[k]) cout << "I" << s << ' ';
            cout << "} -> LALR state " << k << "\n";
        }

    cout << "\nLALR item sets:\n";
    for (size_t i = 0; i < M.size(); i++) {
        cout << "I" << i << ":\n";
        printState(M[i]);
    }

    vector<char> ts = termCols();
    cout << "\nLALR parsing table:\n" << setw(6) << "State";
    for (char a : ts) cout << setw(6) << a;
    for (char A : nts) if (A != G[0].first) cout << setw(6) << A;
    cout << "\n";
    for (int i = 0; i < (int)M.size(); i++) {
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
    computeFirst();
    buildCLR();
    mergeStates();
    buildTable();
    printAll();
    if (conflict) { cout << "Grammar is NOT LALR(1).\n"; return 0; }

    string line, w;
    cout << "Enter string: ";
    getline(cin, line);
    for (char c : line) if (!isspace((unsigned char)c)) w += c;
    cout << "\n";
    parse(w);
    return 0;
}
