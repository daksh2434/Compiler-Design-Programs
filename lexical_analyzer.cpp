#include <iostream>
#include <string>
#include <set>
#include <vector>
#include <cctype>
using namespace std;
int main() {
    const set<string> keywords = {
        "auto", "break", "case", "char", "const", "continue", "default", "do",
        "double", "else", "enum", "extern", "float", "for", "goto", "if",
        "int", "long", "register", "return", "short", "signed", "sizeof",
        "static", "struct", "switch", "typedef", "union", "unsigned", "void",
        "volatile", "while", "bool", "class", "public", "private", "protected",
        "new", "delete", "namespace", "using", "template", "true", "false"
    };
    const vector<string> operators = {
        "<<=", ">>=", "...",
        "++", "--", "->", "<<", ">>", "<=", ">=", "==", "!=", "&&", "||",
        "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "::",
        "+", "-", "*", "/", "%", "=", "<", ">", "!", "&", "|", "^", "~",
        "?", ":", "."
    };
    const string delimiters = "(){}[];,#";
    string s, code;
    cout << "Enter code (Ctrl+Z, then Enter to finish):\n";
    while (getline(cin, s))
        code += s + "\n";
    for (int i = 0; i < code.length();) {
        if (isspace(code[i])) {
            i++;
        }
        else if (isalpha(code[i]) || code[i] == '_') {
            string word = "";
            while (i < code.length() &&
                   (isalnum(code[i]) || code[i] == '_'))
                word += code[i++];
            cout << word << " : "
                 << (keywords.count(word) ? "Keyword" : "Identifier")
                 << "\n";
        }
        else if (isdigit(code[i])) {
            string num = "";
            while (i < code.length() &&
                   (isalnum(code[i]) || code[i] == '.'))
                num += code[i++];
            cout << num << " : Constant\n";
        }
        else if (code[i] == '"' || code[i] == '\'') {
            char q = code[i++];
            string str = "";
            while (i < code.length() && code[i] != q) {
                if (code[i] == '\\' && i + 1 < code.length())
                    i++;
                str += code[i++];
            }
            if (i < code.length()) i++;

            cout << q << str << q << " : String/Character Literal\n";
        }
        else if (i + 1 < code.length() &&
                 code.substr(i, 2) == "//") {
            while (i < code.length() && code[i] != '\n')
                i++;
        }
        else if (i + 1 < code.length() &&
                 code.substr(i, 2) == "/*") {
            i += 2;
            while (i + 1 < code.length() &&
                   code.substr(i, 2) != "*/")
                i++;
            i = min(i + 2, (int)code.length());
        }
        else {
            bool found = false;
            for (auto op : operators) {
                if (code.substr(i, op.length()) == op) {
                    cout << op << " : Operator\n";
                    i += op.length();
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (delimiters.find(code[i]) != string::npos)
                    cout << code[i] << " : Delimiter\n";
                else
                    cout << code[i] << " : Unknown Symbol\n";
                i++;
            }
        }
    }
    return 0;
}
