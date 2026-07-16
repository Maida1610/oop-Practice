#include <iostream>
using namespace std;

class BankAccount {
private:
    int balance;   // Hidden Data

public:
    void deposit(int amount) {
        balance += amount;
    }

    void showBalance() {
        cout << "Balance: " << balance << endl;
    }
};

int main() {
    BankAccount acc;

    acc.deposit(5000);
    acc.showBalance();

    // acc.balance = 10000; ❌ Error (private hai)

    return 0;
}