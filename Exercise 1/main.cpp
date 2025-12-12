#include <iostream>
#include <string>
using namespace std;

struct Parser {
    string s;
    size_t pos = 0;

    Parser(const string& str) : s(str) {}

    void skipSpaces() {
        while (pos < s.size() && isspace((unsigned char)s[pos])) ++pos;
    }

    void expect(char c) {
        skipSpaces();
        if (pos < s.size() && s[pos] == c) ++pos;
        else exit(1);
    }

    unsigned char parseExpr() {
        skipSpaces();
        char c = s[pos];
        if (c == 'b') return parseLiteral();
        if (c == '!') return parseNot();
        if (c == '&' || c == '|') return parseAndOr();
        exit(1);
    }

    unsigned char parseLiteral() {
        expect('b');
        unsigned char v = 0;
        for (int i = 0; i < 8; i++) {
            if (s[pos] != '0' && s[pos] != '1') exit(1);
            v <<= 1;
            if (s[pos] == '1') v |= 1;
            ++pos;
        }
        return v;
    }

    unsigned char parseNot() {
        expect('!');
        expect('(');
        unsigned char x = parseExpr();
        expect(')');
        return (unsigned char)((~x) & 0xFF);
    }

    unsigned char parseAndOr() {
        skipSpaces();
        char op = s[pos++];
        expect('(');
        unsigned char r = parseExpr();
        skipSpaces();
        while (pos < s.size() && s[pos] == ',') {
            ++pos;
            unsigned char x = parseExpr();
            if (op == '&') r &= x;
            else r |= x;
            skipSpaces();
        }
        expect(')');
        return r;
    }
};

string toBinary8(unsigned char v) {
    string out(8, '0');
    for (int i = 7; i >= 0; i--) out[7 - i] = ((v >> i) & 1) ? '1' : '0';
    return out;
}

int main() {
    string expr;
    cout << "Enter bitmask expression: ";
    getline(cin, expr);
    Parser p(expr);
    unsigned char result = p.parseExpr();
    cout << toBinary8(result) << endl;
    return 0;
}
