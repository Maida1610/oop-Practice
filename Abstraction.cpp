#include <iostream>
using namespace std;

class ATM
{
public:
    // User sirf is function ko call karega
    void withdrawMoney()
    {
        verifyPIN();        // Hidden
        updateDatabase();   // Hidden
        cout << "Money Withdraw Successfully!" << endl;
    }

private:
    // Hidden implementation
    void verifyPIN()
    {
        cout << "PIN Verified..." << endl;
    }

    void updateDatabase()
    {
        cout << "Database Updated..." << endl;
    }
};

int main()
{
    ATM user;

    // User ko sirf ye function nazar aata hai
    user.withdrawMoney();

    return 0;
}

//Example 2

#include <iostream>
using namespace std;

class Car {
public:
    void startCar() {
        startEngine();
        cout << "Car Started Successfully" << endl;
    }

private:
    void startEngine() {
        cout << "Engine Started..." << endl;
    }
};

int main() {
    Car c;
    c.startCar();
}

//Example 3

#include <iostream>
using namespace std;

class CoffeeMachine {
public:
    void makeCoffee() {
        boilWater();
        mixIngredients();
        cout << "Coffee Ready!" << endl;
    }

private:
    void boilWater() {
        cout << "Boiling Water..." << endl;
    }

    void mixIngredients() {
        cout << "Mixing Coffee and Milk..." << endl;
    }
};

int main() {
    CoffeeMachine cm;
    cm.makeCoffee();
}