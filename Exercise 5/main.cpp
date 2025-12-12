#include <iostream>
#include <vector>
using namespace std;

int josephus(int n, int k) {
    vector<int> v;
    for (int i = 1; i <= n; i++) v.push_back(i);

    int idx = 0;
    while (v.size() > 1) {
        idx = (idx + k - 1) % v.size();
        v.erase(v.begin() + idx);
    }
    return v[0];
}

int main() {
    int n, k;

    cout << "Enter n: ";
    cin >> n;

    cout << "Enter k: ";
    cin >> k;

    cout << "Winner: " << josephus(n, k) << endl;

    return 0;
}
