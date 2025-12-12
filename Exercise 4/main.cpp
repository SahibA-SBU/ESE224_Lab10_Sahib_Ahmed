#include <iostream>
#include <vector>
using namespace std;

class character {
protected:
    string name;
public:
    character() : name("Unknown") {}
    character(const string& n) : name(n) {}
    virtual void makeSound() const {
        cout << name << " makes a sound." << endl;
    }
    virtual ~character() {}
};





class Order1 : public character {
public:
    Order1(const string& n) : character(n) {}
    void makeSound() const override {
        cout << name << " says: Two number 9s, a number 9 large, a number 6 with extra dip, a number 7, two number 45s, one with cheese, and a large soda." << endl;
    }
};

class Order2 : public character {
public:
    Order2(const string& n) : character(n) {}
    void makeSound() const override {
        cout << name << " says: Big Mac's a Big Mac, but they call it Le Big Mac!" << endl;
    }
};

int main() {
    string n1, n2;

    cout << "Enter name for Order1:\n";
    getline(cin, n1);

    cout << "Enter name for Order2:\n";
    getline(cin, n2);

    Order1 c1(n1);
    Order2 c2(n2);

    cout << "\nDirect calls:" << endl;
    c1.makeSound();
    c2.makeSound();
    cout << endl;

    cout << "Polymorphic calls via base-class pointers:" << endl;
    vector<character*> arr;
    arr.push_back(&c1);
    arr.push_back(&c2);

    for (character* p : arr)
        p->makeSound();

    return 0;
}
