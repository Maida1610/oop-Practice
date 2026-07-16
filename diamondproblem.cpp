

//Example 2

#include <iostream>
using namespace std;

class A {
public:
    void display() {
        cout << "Class A";
    }
};

class B : public A { };

class C : public A { };

class D : public B, public C { };

int main() {
    D obj;

    obj.display();   // ❌ Error (Ambiguity)
}

// sol

#include <iostream>
using namespace std;

class A {
public:
    void display() {
        cout << "Class A";
    }
};

class B : virtual public A { };

class C : virtual public A { };

class D : public B, public C { };

int main() {
    D obj;

    obj.display();   // ✅ No Error
}