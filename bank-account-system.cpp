#include <iostream>
using namespace std;

class BankAccount {
private:
    string accountNumber;
    string ownerName;
    double balance;
    double annualInterestRate;

public:
    BankAccount();
    BankAccount(string accNum, string owner, double bal, double rate);

    string getAccountNumber() const;
    string getOwnerName() const;
    double getBalance() const;
    double getAnnualInterestRate() const;

    void setOwnerName(string name);
    void setAnnualInterestRate(double rate);

    void deposit(double amount);
    bool withdraw(double amount);
    void applyMonthlyInterest();
    void printInfo() const;
};

BankAccount::BankAccount() {
    accountNumber = "000000";
    ownerName = "unknown";
    balance = 0.0;
    annualInterestRate = 0.0;
}

BankAccount::BankAccount(string accNum, string owner, double bal, double rate) {
    accountNumber = accNum;
    ownerName = owner;

    if (bal < 0)
        balance = 0.0;
    else
        balance = bal;

    if (rate < 0)
        annualInterestRate = 0.0;
    else
        annualInterestRate = rate;
}

string BankAccount::getAccountNumber() const {
    return accountNumber;
}

string BankAccount::getOwnerName() const {
    return ownerName;
}

double BankAccount::getBalance() const {
    return balance;
}

double BankAccount::getAnnualInterestRate() const {
    return annualInterestRate;
}

void BankAccount::setOwnerName(string name) {
    ownerName = name;
}

void BankAccount::setAnnualInterestRate(double rate) {
    if (rate >= 0)
        annualInterestRate = rate;
}

void BankAccount::deposit(double amount) {
    if (amount > 0)
        balance += amount;
}

bool BankAccount::withdraw(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        return true;
    }
    return false;
}

void BankAccount::applyMonthlyInterest() {
    double monthlyRate = (annualInterestRate / 100.0) / 12.0;
    balance += balance * monthlyRate;
}

void BankAccount::printInfo() const {
    cout << "account: " << accountNumber << endl;
    cout << "owner: " << ownerName << endl;
    cout << "balance: " << balance << endl;
    cout << "annual Interest Rate: " << annualInterestRate << " %" << endl;
}

int main() {
    BankAccount acc("123456", "Alice", 1000, 6.0);

    cout << "initial account info:" << endl;
    acc.printInfo();
    cout << endl;

    cout << "depositing 500" << endl;
    acc.deposit(500);
    cout << "new balance: " << acc.getBalance() << endl << endl;

    cout << "withdrawing 200" << endl;
    acc.withdraw(200);
    cout << "new balance: \n" << acc.getBalance() << endl << endl;

    cout << "trying to withdraw 2000" << endl;
    if (!acc.withdraw(2000))
        cout << "error: insufficient funds." << endl;
    cout << "balance is still: " << acc.getBalance() << endl << endl;

    cout << "applying one month of interest" << endl;
    acc.applyMonthlyInterest();
    cout << "new balance after interest: " << acc.getBalance() << endl << endl;

    cout << "final account info:" << endl;
    acc.printInfo();

    return 0;
}