#include <bits/stdc++.h>
using namespace std;

int prec(char c) {
    if (c == '+') return 1;
    if (c == '*') return 2;
    return 0;  // ')' , '$' , anything else
}

// can 'la' legally follow the symbol on top of the stack?
bool canShift(char top, char la) {
    if (la == '$') return false;
    if (top == 'E' || top == ')') return la == '+' || la == '*' || la == ')';
    return la == 'i' || la == '(';  // top is $ ( + *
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
    cout << left << setw(16) << a << setw(16) << b << c << right << "\n";
}

void parse(string w) {
    w += '$';
    string st = "$";
    size_t ip = 0;
    row("Stack", "Input", "Action");

    while (true) {
        string in = w.substr(ip);
        char la = w[ip];
        size_t n = st.size();

        if (st == "$E" && la == '$') { row(st, in, "Accept"); cout << "\nString ACCEPTED\n"; return; }

        // ---- try to reduce a handle on top of the stack ----
        string act;
        if (st.back() == 'i') {
            st.back() = 'E';
            act = "Reduce E -> id";
        } else if (n >= 3 && st.substr(n - 3) == "(E)") {
            st.erase(n - 3);
            st += 'E';
            act = "Reduce E -> (E)";
        } else if (n >= 4 && st[n - 1] == 'E' && (st[n - 2] == '+' || st[n - 2] == '*') && st[n - 3] == 'E') {
            char op = st[n - 2];
            if (prec(la) <= prec(op)) {  // lookahead binds weaker or equal -> reduce now
                act = string("Reduce E -> E") + op + "E";
                st.erase(n - 3);
                st += 'E';
            }
        }
        if (!act.empty()) { row(st, in, act); continue; }

        // ---- otherwise shift ----
        if (canShift(st.back(), la)) {
            row(st, in, string("Shift ") + la);
            st += la;
            ip++;
        } else {
            row(st, in, "Error");
            cout << "\nString REJECTED (cannot shift or reduce on '" << la << "')\n";
            return;
        }
    }
}

int main() {
    string line;
    cout << "Enter expression: ";
    getline(cin, line);
    cout << "\n";
    parse(normalize(line));
    return 0;
}
