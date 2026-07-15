

#include <iostream>
#include <string>
using namespace std;


// BASE CLASS: BankAccount
// Demonstrates: Encapsulation, Abstraction, Constructor/Destructor

class BankAccount {
protected:                     // protected so child classes can access, outside world cannot
    string accountHolder;
    string accountNumber;
    double balance;

private:
    // Internal logic hidden from outside world -> ABSTRACTION
    bool isFraudSuspected(double amount) {
        return amount > 500000;  // dummy fraud-check rule
    }

public:
    // ---------- CONSTRUCTOR ----------
    BankAccount(string holder, string accNo, double initialDeposit) {
        accountHolder = holder;
        accountNumber = accNo;
        balance = initialDeposit;
        cout << "[Account Created] " << accountHolder
             << " | Acc No: " << accountNumber
             << " | Opening Balance: " << balance << endl;
    }

    // ---------- DESTRUCTOR ----------
    virtual ~BankAccount() {
        cout << "[Account Closed] " << accountHolder << "'s account has been closed." << endl;
    }

    // ---------- ENCAPSULATION ----------
    void deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid deposit amount!" << endl;
            return;
        }
        balance += amount;
        cout << amount << " deposited. New Balance: " << balance << endl;
    }

    void withdraw(double amount) {
        if (isFraudSuspected(amount)) {                 // abstraction: user doesn't see fraud logic
            cout << "Transaction blocked for security review!" << endl;
            return;
        }
        if (amount > balance) {
            cout << "Insufficient balance!" << endl;
            return;
        }
        balance -= amount;
        cout << amount << " withdrawn. New Balance: " << balance << endl;
    }

    // Overload 1: normal cash deposit -> COMPILE-TIME POLYMORPHISM (Function Overloading)
    void depositVia(double amount) {
        balance += amount;
        cout << amount << " deposited via cash." << endl;
    }

    // Overload 2: deposit with a method name (online/cheque etc.)
    void depositVia(double amount, string method) {
        balance += amount;
        cout << amount << " deposited via " << method << "." << endl;
    }

    // ---------- RUN-TIME POLYMORPHISM ----------
    virtual void calculateInterest() {
        cout << accountHolder << " (Standard Account): No interest applicable." << endl;
    }

    void showDetails() {
        cout << "\n--- Account Details ---" << endl;
        cout << "Holder      : " << accountHolder << endl;
        cout << "Account No  : " << accountNumber << endl;
        cout << "Balance     : " << balance << endl;
    }
};


// DERIVED CLASS 1: SavingsAccount
// Demonstrates: Inheritance + Polymorphism (override)

class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(string holder, string accNo, double initialDeposit, double rate)
        : BankAccount(holder, accNo, initialDeposit) {   // parent constructor called first
        interestRate = rate;
        cout << "[Savings Account Initialized] Interest Rate: " << interestRate << "%" << endl;
    }

    ~SavingsAccount() {
        cout << "[Savings Account Destructor] Cleaning up savings-specific data." << endl;
    }

    // Overriding base class version -> RUN-TIME POLYMORPHISM
    void calculateInterest() override {
        double interest = balance * interestRate / 100;
        balance += interest;
        cout << accountHolder << " (Savings Account): Interest of "
             << interest << " added. New Balance: " << balance << endl;
    }
};


// DERIVED CLASS 2: CurrentAccount
// Demonstrates: Inheritance + Polymorphism (different override)

class CurrentAccount : public BankAccount {
private:
    double overdraftLimit;

public:
    CurrentAccount(string holder, string accNo, double initialDeposit, double overdraft)
        : BankAccount(holder, accNo, initialDeposit) {
        overdraftLimit = overdraft;
        cout << "[Current Account Initialized] Overdraft Limit: " << overdraftLimit << endl;
    }

    ~CurrentAccount() {
        cout << "[Current Account Destructor] Cleaning up current-account-specific data." << endl;
    }

    void calculateInterest() override {
        cout << accountHolder << " (Current Account): No interest, but overdraft limit is "
             << overdraftLimit << endl;
    }
};

// MAIN FUNCTION

int main() {
    cout << "========== BANK SYSTEM DEMO ==========\n" << endl;

    // ---- Constructor called automatically when object is created ----
    SavingsAccount sa("Maida", "SA-001", 10000, 5);
    CurrentAccount ca("Ali", "CA-002", 20000, 15000);

    cout << "\n--- Deposits & Withdrawals ---" << endl;
    sa.deposit(2000);
    sa.withdraw(1000);
    sa.depositVia(500);                      // overload 1
    sa.depositVia(1500, "Online Transfer");  // overload 2

    cout << "\n--- Run-time Polymorphism (via Base class pointer) ---" << endl;
    BankAccount* accPtr;   // single base class pointer

    accPtr = &sa;
    accPtr->calculateInterest();   // Savings version runs

    accPtr = &ca;
    accPtr->calculateInterest();   // Current version runs

    sa.showDetails();
    ca.showDetails();

    cout << "\n========== END OF PROGRAM (Destructors will now run) ==========\n" << endl;

    return 0;
}   