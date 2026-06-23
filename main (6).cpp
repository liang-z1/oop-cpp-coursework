#include <iostream>
#include <string>

class Account {
protected:
    std::string accountNumber;
    std::string accountHolderName;
    double balance;

public:
    Account(std::string num, std::string name, double bal) {
        accountNumber = num;
        accountHolderName = name;
        balance = bal;
    }

    virtual ~Account() {}

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            std::cout << "Deposit successful. New balance: " << balance << std::endl;
        } else {
            std::cout << "Deposit amount must be positive." << std::endl;
        }
    }

    virtual bool withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            std::cout << "Withdrawal successful. New balance: " << balance << std::endl;
            return true;
        } else {
            std::cout << "Withdrawal failed: Insufficient balance." << std::endl;
            return false;
        }
    }

    void displayBalance() {
        std::cout << "Account Number: " << accountNumber << std::endl;
        std::cout << "Account Holder: " << accountHolderName << std::endl;
        std::cout << "Current Balance: " << balance << std::endl;
    }

    virtual void calculateInterest() = 0;
};

class SavingsAccount : public Account {
private:
    double interestRate;

public:
    SavingsAccount(std::string num, std::string name, double bal, double rate)
        : Account(num, name, bal) {
        interestRate = rate;
    }

    void calculateInterest() {
        double interest = balance * interestRate;
        balance += interest;
        std::cout << "Savings account interest calculated. Interest added: " << interest << std::endl;
        std::cout << "New balance: " << balance << std::endl;
    }
};

class CurrentAccount : public Account {
private:
    double overdraftLimit;

public:
    CurrentAccount(std::string num, std::string name, double bal, double limit)
        : Account(num, name, bal) {
        overdraftLimit = limit;
    }

    bool withdraw(double amount) {
        if (balance + overdraftLimit >= amount) {
            balance -= amount;
            std::cout << "Withdrawal successful. New balance: " << balance << std::endl;
            return true;
        } else {
            std::cout << "Withdrawal failed: Exceeded overdraft limit." << std::endl;
            return false;
        }
    }

    void calculateInterest() {
        std::cout << "Current accounts do not calculate interest." << std::endl;
    }
};

int main() {
    Account* accounts[10];
    int accountCount = 0;

    accounts[accountCount++] = new SavingsAccount("S123", "Alice", 10000.0, 0.03);
    accounts[accountCount++] = new CurrentAccount("C456", "Bob", 5000.0, 2000.0);

    std::cout << "--- Initial Account Status ---" << std::endl;
    for (int i = 0; i < accountCount; ++i) {
        accounts[i]->displayBalance();
        std::cout << "--------------------" << std::endl;
    }

    std::cout << "\n--- Transaction Demo ---" << std::endl;
    std::cout << "\nDepositing 500 into account S123:" << std::endl;
    accounts[0]->deposit(500);

    std::cout << "\nWithdrawing 6000 from account C456:" << std::endl;
    accounts[1]->withdraw(6000);

    std::cout << "\n--- Calculating Interest for All Accounts ---" << std::endl;
    for (int i = 0; i < accountCount; ++i) {
        accounts[i]->calculateInterest();
    }

    std::cout << "\n--- Final Account Status ---" << std::endl;
    for (int i = 0; i < accountCount; ++i) {
        accounts[i]->displayBalance();
        std::cout << "--------------------" << std::endl;
    }

    for (int i = 0; i < accountCount; ++i) {
        delete accounts[i];
    }

    return 0;
}


