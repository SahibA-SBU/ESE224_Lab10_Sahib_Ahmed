#include <iostream>
#include <iomanip>
using namespace std;

class Time {
private:
    int hours, minutes, seconds;

    void normalize() {
        if (hours < 0 || minutes < 0 || seconds < 0) {
            hours = minutes = seconds = 0;
            return;
        }
        minutes += seconds / 60;
        seconds %= 60;
        hours += minutes / 60;
        minutes %= 60;
    }

public:
    Time() : hours(0), minutes(0), seconds(0) {}
    Time(int h, int m, int s) : hours(h), minutes(m), seconds(s) { normalize(); }

    Time operator+(const Time& t) const {
        return Time(hours + t.hours, minutes + t.minutes, seconds + t.seconds);
    }

    Time operator-(const Time& t) const {
        int H = hours - t.hours;
        int M = minutes - t.minutes;
        int S = seconds - t.seconds;
        if (H < 0 || M < 0 || S < 0) return Time(0,0,0);
        return Time(H, M, S);
    }

    bool operator==(const Time& t) const {
        return hours == t.hours && minutes == t.minutes && seconds == t.seconds;
    }

    bool operator<(const Time& t) const {
        if (hours != t.hours) return hours < t.hours;
        if (minutes != t.minutes) return minutes < t.minutes;
        return seconds < t.seconds;
    }

    void print(const string& label) const {
        cout << label
             << setw(2) << setfill('0') << hours << ":"
             << setw(2) << setfill('0') << minutes << ":"
             << setw(2) << setfill('0') << seconds << "\n";
    }
};

int main() {
    int h1, m1, s1, h2, m2, s2;

    cout << "Time 1:\n";
    cin >> h1 >> m1 >> s1;

    cout << "Time 2:\n";
    cin >> h2 >> m2 >> s2;

    Time t1(h1, m1, s1);
    Time t2(h2, m2, s2);

    cout << "\n";
    t1.print("Time 1: ");
    t2.print("Time 2: ");
    cout << "\n";

    Time sum = t1 + t2;
    cout << "Sum of Time 1 and Time 2: ";
    sum.print("");

    Time diff = t1 - t2;
    cout << "Difference between Time 1 and Time 2: ";
    diff.print("");

    if (t1 == t2) cout << "Time 1 is equal to Time 2.\n";
    else if (t1 < t2) cout << "Time 1 is earlier than Time 2.\n";
    else cout << "Time 1 is later than Time 2.\n";

    return 0;
}
