#pragma once
#include "Account.h"
#include <vector>
#include <string>

class Bank {
private:
    std::vector<Account> accounts;
    int nextAccountNumber;

    const std::string ACCOUNTS_FILE     = "accounts.dat";
    const std::string TRANSACTIONS_FILE = "transactions.dat";

public:
    Bank();

    void loadFromFiles();
    void saveToFiles() const;

    Account* findAccount(int accNum);
    Account* findAccountByName(const std::string& name);
    int      createAccount(const std::string& name, const std::string& pin, double initialDeposit);
    bool     deleteAccount(int accNum);
    bool     freezeAccount(int accNum);
    bool     unfreezeAccount(int accNum);

    bool transfer(int fromAcc, int toAcc, double amount);

    void listAllAccounts() const;
    int  totalAccounts() const;
};