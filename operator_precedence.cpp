#include <bits/stdc++.h>
using namespace std;

const string T = "i+*()$";  // row/column order of the table

//            i    +    *    (    )    $
char REL[6][6] = {
    /* i */ {' ', '>', '>', ' ', '>', '>'},
    /* + */ {'<', '>', '<', '<', '>', '>'},
    /* * */ {'<', '>', '>', '<', '>', '>'},
    /* ( */ {'<', '<', '<', '<', '=', ' '},
    /* ) */ {' ', '>', '>', ' ', '>', '>'},
    /* $ */ {'<', '<', '<', '<', ' ', 'A'}  // 'A' = accept
};

char rel(char a, char b) { return REL[T.find(a)][T.find(b)]; }

char topTerm(const string& s) {
    for (int i = (int)s.size() - 1; i >= 0; i--)
        if (s[i] != 'E') return s[i];
    return '$';
}

void printTable() {
    cout << "Operator precedence table:\n    ";
    for (char c : T) cout << setw(3) << c;
    cout << "\n";
    for (size_t i = 0; i < T.size(); i++) {
        cout << setw(3) << T[i] << " ";
        for (size_t j = 0; j < T.size(); j++) {
            char r = REL[i][j];
            string s = r == '<' ? "<." : r == '>' ? ".>" : r == '=' ? "=." : r == 'A' ? "ac" : "-";
            cout << setw(3) << s;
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

void row(const string& a, const string& r, const string& b, const string& c) {
    cout << left << setw(14) << a << setw(6) << r << setw(14) << b << c << right << "\n";
}

void parse(string w) {
    w += '$';
    string st = "$";
    size_t ip = 0;
    row("Stack", "Rel", "Input", "Action");

    while (true) {
        char a = topTerm(st), b = w[ip];
        string in = w.substr(ip);
        if (T.find(b) == string::npos) {
            cout << "\nString REJECTED (invalid symbol '" << b << "')\n";
            return;
        }
        char r = rel(a, b);
        string rs = r == '<' ? "<." : r == '>' ? ".>" : r == '=' ? "=." : r == 'A' ? "ac" : "-";

        if (r == 'A') {
            if (st == "$E") { row(st, rs, in, "Accept"); cout << "\nString ACCEPTED\n"; }
            else { row(st, rs, in, "Error"); cout << "\nString REJECTED (empty or incomplete input)\n"; }
            return;
        }
        if (r == ' ') {
            row(st, rs, in, "Error");
            cout << "\nString REJECTED (no relation between '" << a << "' and '" << b << "')\n";
            return;
        }
        if (r == '<' || r == '=') {
            row(st, rs, in, string("Shift ") + b);
            st += b;
            ip++;
        } else {  // '>' : reduce - pop the handle
            string handle;
            char last;
            do {
                if (st.back() == 'E') { handle = "E" + handle; st.pop_back(); }
                last = st.back();
                handle = string(1, last) + handle;
                st.pop_back();
                if (!st.empty() && st.back() == 'E') { handle = "E" + handle; st.pop_back(); }
            } while (rel(topTerm(st), last) != '<');

            if (handle == "i" || handle == "E+E" || handle == "E*E" || handle == "(E)") {
                row(st + handle, rs, in, "Reduce E -> " + handle);
                st += 'E';
            } else {
                row(st + handle, rs, in, "Error");
                cout << "\nString REJECTED (invalid handle '" << handle << "')\n";
                return;
            }
        }
    }
}

int main() {
    printTable();
    string line;
    cout << "Enter expression: ";
    getline(cin, line);
    cout << "\n";
    parse(normalize(line));
    return 0;
}
