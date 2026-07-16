#include <iostream>
using namespace std;

class Grandfather {
public:
    void house() {
        cout << "Grandfather's House" << endl;
    }
};

class Father : public Grandfather {
};

class Child : public Father {
};

int main() {
    Child c;
    c.house();
}

// ex 2

#include <iostream>
using namespace std;

class Student {
public:
    void attendClass() {
        cout << "Attending Class" << endl;
    }
};

class Employee {
public:
    void receiveSalary() {
        cout << "Receiving Salary" << endl;
    }
};

class StudentAssistant : public Student, public Employee {
};

int main() {
    StudentAssistant sa;

    sa.attendClass();
    sa.receiveSalary();

    return 0;
}

// ex 3
class Camera {
public:
    void takePhoto() {
        cout << "Photo Taken" << endl;
    }
};

class Phone {
public:
    void call() {
        cout << "Calling..." << endl;
    }
};

class SmartPhone : public Camera, public Phone {
};