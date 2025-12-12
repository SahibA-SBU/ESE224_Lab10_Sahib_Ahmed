#include <iostream>
#include <string>
#include <unordered_map>
#include <cctype>
using namespace std;

template <typename T>
struct Vec2 {
    T x, y;
    Vec2() : x(0), y(0) {}
    Vec2(T a, T b) : x(a), y(b) {}
    Vec2 operator+(const Vec2& r) const { return Vec2(x + r.x, y + r.y); }
    Vec2 operator-(const Vec2& r) const { return Vec2(x - r.x, y - r.y); }
    Vec2 operator-() const { return Vec2(-x, -y); }
    Vec2 operator*(T s) const { return Vec2(x * s, y * s); }
    T operator*(const Vec2& r) const { return x * r.x + y * r.y; }
    friend Vec2 operator*(T s, const Vec2& v) { return v * s; }
};

struct Value {
    bool isScalar;
    double scalar;
    Vec2<double> vec;
};

Value makeScalar(double x) {
    Value v;
    v.isScalar = true;
    v.scalar = x;
    return v;
}

Value makeVector(const Vec2<double>& vv) {
    Value v;
    v.isScalar = false;
    v.vec = vv;
    return v;
}

Value add(const Value& a, const Value& b) {
    if (a.isScalar && b.isScalar) return makeScalar(a.scalar + b.scalar);
    return makeVector(a.vec + b.vec);
}

Value sub(const Value& a, const Value& b) {
    if (a.isScalar && b.isScalar) return makeScalar(a.scalar - b.scalar);
    return makeVector(a.vec - b.vec);
}

Value mul(const Value& a, const Value& b) {
    if (a.isScalar && b.isScalar) return makeScalar(a.scalar * b.scalar);
    if (a.isScalar) return makeVector(a.scalar * b.vec);
    if (b.isScalar) return makeVector(a.vec * b.scalar);
    return makeScalar(a.vec * b.vec);
}

Value negateVal(const Value& v) {
    if (v.isScalar) return makeScalar(-v.scalar);
    return makeVector(-v.vec);
}

string trim(const string& t) {
    size_t i = 0, j = t.size();
    while (i < j && isspace((unsigned char)t[i])) ++i;
    while (j > i && isspace((unsigned char)t[j - 1])) --j;
    return t.substr(i, j - i);
}

struct Parser {
    string s;
    size_t pos;
    unordered_map<string, Vec2<double>>& vars;

    Parser(const string& str, unordered_map<string, Vec2<double>>& m)
        : s(str), pos(0), vars(m) {}

    void skipSpaces() {
        while (pos < s.size() && isspace((unsigned char)s[pos])) ++pos;
    }

    Value parseExpr() {
        Value v = parseTerm();
        while (true) {
            skipSpaces();
            if (pos >= s.size()) break;
            char c = s[pos];
            if (c != '+' && c != '-') break;
            ++pos;
            Value r = parseTerm();
            if (c == '+') v = add(v, r);
            else v = sub(v, r);
        }
        return v;
    }

    Value parseTerm() {
        Value v = parseUnary();
        while (true) {
            skipSpaces();
            if (pos >= s.size() || s[pos] != '*') break;
            ++pos;
            Value r = parseUnary();
            v = mul(v, r);
        }
        return v;
    }

    Value parseUnary() {
        skipSpaces();
        if (pos < s.size() && s[pos] == '-') {
            ++pos;
            return negateVal(parseUnary());
        }
        return parsePrimary();
    }

    Value parsePrimary() {
        skipSpaces();
        if (pos >= s.size()) return makeScalar(0);
        char c = s[pos];

        if (c == '(') {
            ++pos;
            Value v = parseExpr();
            skipSpaces();
            if (pos < s.size() && s[pos] == ')') ++pos;
            return v;
        }

        if (isalpha((unsigned char)c)) {
            string name;
            while (pos < s.size() && (isalnum((unsigned char)s[pos]) || s[pos] == '_'))
                name.push_back(s[pos++]);
            return makeVector(vars[name]);
        }

        string num;
        while (pos < s.size() && (isdigit((unsigned char)s[pos]) || s[pos] == '.'))
            num.push_back(s[pos++]);
        return makeScalar(stod(num));
    }
};

int main() {
    int N;
    cout << "N: ";
    cin >> N;
    string dummy;
    getline(cin, dummy);

    unordered_map<string, Vec2<double>> vars;

    for (int i = 0; i < N; ++i) {
        string line;
        getline(cin, line);

        size_t eq = line.find('=');
        string left = trim(line.substr(0, eq));
        string right = line.substr(eq + 1);

        string r;
        for (char c : right)
            if (!isspace((unsigned char)c)) r.push_back(c);

        r = r.substr(1, r.size() - 2);
        size_t comma = r.find(',');
        double x = stod(r.substr(0, comma));
        double y = stod(r.substr(comma + 1));

        vars[left] = Vec2<double>(x, y);
    }

    string expr;
    cout << "Expr: ";
    getline(cin, expr);

    Parser p(expr, vars);
    Value res = p.parseExpr();

    if (res.isScalar)
        cout << res.scalar << endl;
    else
        cout << "(" << res.vec.x << "," << res.vec.y << ")" << endl;

    return 0;
}
