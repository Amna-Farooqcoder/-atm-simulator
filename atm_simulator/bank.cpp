#include "Bank.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <map>
#include <algorithm>

Bank::Bank() : nextAccountNumber(1001) {}

void Bank::loadFromFiles() {
    accounts.clear();

    std::ifstream accFile(ACCOUNTS_FILE);
    if (accFile.is_open()) {
        std::string line;
        while (std::getline(accFile, line)) {
            if (line.empty()) continue;
            Account acc = Account::fromFileString(line);
            accounts.push_back(acc);
            if (acc.getAccountNumber() >= nextAccountNumber)
                nextAccountNumber = acc.getAccountNumber() + 1;
        }
        accFile.close();
    }

    std::ifstream txFile(TRANSACTIONS_FILE);
    if (txFile.is_open()) {
        std::map<int, std::vector<std::string>> txMap;
        std::string line;
        while (std::getline(txFile, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string accNumStr;
            std::getline(ss, accNumStr, '|');
            int accNum = std::stoi(accNumStr);
            txMap[accNum].push_back(line);
        }
        txFile.close();

        for (auto& acc : accounts) {
            auto it = txMap.find(acc.getAccountNumber());
            if (it != txMap.end())
                acc.loadTransactions(it->second);
        }
    }
}

void Bank::saveToFiles() const {
    std::ofstream accFile(ACCOUNTS_FILE);
    for (const auto& acc : accounts)
        accFile << acc.toFileString() << "\n";
    accFile.close();

    std::ofstream txFile(TRANSACTIONS_FILE);
    for (const auto& acc : accounts)
        txFile << acc.transactionsToString();
    txFile.close();
}

Account* Bank::findAccount(int accNum) {
    for (auto& acc : accounts)
        if (acc.getAccountNumber() == accNum)
            return &acc;
    return nullptr;
}

Account* Bank::findAccountByName(const std::string& name) {
    for (auto& acc : accounts)
        if (acc.getHolderName() == name)
            return &acc;
    return nullptr;
}

int Bank::createAccount(const std::string& name, const std::string& pin, double initialDeposit) {
    int newNum = nextAccountNumber++;
    Account acc(newNum, name, pin, 0.0);
    if (initialDeposit > 0)
        acc.deposit(initialDeposit, "Initial deposit");
    accounts.push_back(acc);
    saveToFiles();
    return newNum;
}

bool Bank::deleteAccount(int accNum) {
    auto it = std::remove_if(accounts.begin(), accounts.end(),
        [accNum](const Account& a){ return a.getAccountNumber() == accNum; });
    if (it == accounts.end()) return false;
    accounts.erase(it, accounts.end());
    saveToFiles();
    return true;
}

bool Bank::freezeAccount(int accNum) {
    Account* acc = findAccount(accNum);
    if (!acc) return false;
    acc->setActive(false);
    saveToFiles();
    return true;
}

bool Bank::unfreezeAccount(int accNum) {
    Account* acc = findAccount(accNum);
    if (!acc) return false;
    acc->setActive(true);
    saveToFiles();
    return true;
}

bool Bank::transfer(int fromAccNum, int toAccNum, double amount) {
    Account* from = findAccount(fromAccNum);
    Account* to   = findAccount(toAccNum);
    if (!from || !to) return false;
    if (!from->getIsActive() || !to->getIsActive()) return false;

    std::string noteOut = "Transfer to Acc#"   + std::to_string(toAccNum);
    std::string noteIn  = "Transfer from Acc#" + std::to_string(fromAccNum);

    if (!from->withdraw(amount, noteOut)) return false;
    to->deposit(amount, noteIn);
    saveToFiles();
    return true;
}

void Bank::listAllAccounts() const {
    if (accounts.empty()) {
        std::cout << "  No accounts found.\n";
        return;
    }
    for (const auto& acc : accounts)
        acc.displayMini();
}

int Bank::totalAccounts() const { return (int)accounts.size(); }