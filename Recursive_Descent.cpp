#include <iostream>
#include <string>
using namespace std;

string s;
int i = 0;

bool E();
bool T();
bool F();

bool E() {
    if (!T()) return false;
    while (s[i] == '+') {
        i++;
        if (!T()) return false;
    }
    return true;
}

bool T() {
    if (!F()) return false;
    while (s[i] == '*') {
        i++;
        if (!F()) return false;
    }
    return true;
}

bool F() {
    if (s[i] == 'i') {
        i++;
        return true;
    }
    if (s[i] == '(') {
        i++;
        if (E() && s[i] == ')') {
            i++;
            return true;
        }
    }
    return false;
}

int main() {
    cout << "Enter expression: ";
    cin >> s;

    if (E() && i == s.length())
        cout << "Accepted";
    else
        cout << "Rejected";
}
