#pragma once
#include <string>
#include <vector>

struct Transaction {
    std::string type;
    double amount;
    double balanceAfter;
    std::string timestamp;
    std::string note;
};

class Account {
private:
    int accountNumber;
    std::string holderName;
    std::string pin;
    double balance;
    bool isActive;
    std::vector<Transaction> transactions;

public:
    Account() {}
    Account(int accNum, const std::string& name, const std::string& pin, double initialBalance);

    int getAccountNumber() const;
    std::string getHolderName() const;
    double getBalance() const;
    bool getIsActive() const;
    const std::vector<Transaction>& getTransactions() const;

    bool verifyPIN(const std::string& inputPin) const;
    bool deposit(double amount, const std::string& note = "");
    bool withdraw(double amount, const std::string& note = "");
    void addTransactionRecord(const std::string& type, double amount, double balAfter, const std::string& note);
    void setActive(bool status);
    void changePIN(const std::string& newPin);

    std::string toFileString() const;
    static Account fromFileString(const std::string& line);
    std::string transactionsToString() const;
    void loadTransactions(const std::vector<std::string>& lines);

    void displayMini() const;
};