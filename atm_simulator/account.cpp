#include "Account.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

static std::string currentTimestamp() {
    std::time_t t = std::time(nullptr);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    return std::string(buf);
}

static std::string doubleToStr(double v) {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2) << v;
    return ss.str();
}

Account::Account(int accNum, const std::string& name, const std::string& p, double initialBalance)
    : accountNumber(accNum), holderName(name), pin(p),
      balance(initialBalance), isActive(true) {}

int    Account::getAccountNumber() const  { return accountNumber; }
std::string Account::getHolderName() const { return holderName; }
double Account::getBalance()        const  { return balance; }
bool   Account::getIsActive()       const  { return isActive; }
const std::vector<Transaction>& Account::getTransactions() const { return transactions; }

bool Account::verifyPIN(const std::string& inputPin) const {
    return pin == inputPin;
}

bool Account::deposit(double amount, const std::string& note) {
    if (amount <= 0) return false;
    balance += amount;
    addTransactionRecord("DEPOSIT", amount, balance, note);
    return true;
}

bool Account::withdraw(double amount, const std::string& note) {
    if (amount <= 0 || amount > balance) return false;
    balance -= amount;
    addTransactionRecord("WITHDRAW", amount, balance, note);
    return true;
}

void Account::addTransactionRecord(const std::string& type, double amount,
                                   double balAfter, const std::string& note) {
    Transaction t;
    t.type        = type;
    t.amount      = amount;
    t.balanceAfter = balAfter;
    t.timestamp   = currentTimestamp();
    t.note        = note;
    transactions.push_back(t);
}

void Account::setActive(bool status) { isActive = status; }
void Account::changePIN(const std::string& newPin) { pin = newPin; }

std::string Account::toFileString() const {
    std::ostringstream ss;
    ss << accountNumber << "|"
       << holderName    << "|"
       << pin           << "|"
       << std::fixed << std::setprecision(2) << balance << "|"
       << (isActive ? 1 : 0);
    return ss.str();
}

Account Account::fromFileString(const std::string& line) {
    std::istringstream ss(line);
    std::string token;
    std::vector<std::string> parts;
    while (std::getline(ss, token, '|')) parts.push_back(token);

    Account acc;
    acc.accountNumber = std::stoi(parts[0]);
    acc.holderName    = parts[1];
    acc.pin           = parts[2];
    acc.balance       = std::stod(parts[3]);
    acc.isActive      = (parts[4] == "1");
    return acc;
}

std::string Account::transactionsToString() const {
    std::ostringstream ss;
    for (const auto& t : transactions) {
        ss << accountNumber << "|"
           << t.type        << "|"
           << doubleToStr(t.amount)      << "|"
           << doubleToStr(t.balanceAfter)<< "|"
           << t.timestamp   << "|"
           << t.note        << "\n";
    }
    return ss.str();
}

void Account::loadTransactions(const std::vector<std::string>& lines) {
    transactions.clear();
    for (const auto& line : lines) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string token;
        std::vector<std::string> parts;
        while (std::getline(ss, token, '|')) parts.push_back(token);
        if (parts.size() < 6) continue;

        Transaction t;
        t.type         = parts[1];
        t.amount       = std::stod(parts[2]);
        t.balanceAfter = std::stod(parts[3]);
        t.timestamp    = parts[4];
        t.note         = parts[5];
        transactions.push_back(t);
    }
}

void Account::displayMini() const {
    std::cout << std::left
              << "Acc#" << std::setw(6) << accountNumber
              << "  " << std::setw(20) << holderName
              << "  Rs." << std::setw(10) << std::fixed << std::setprecision(2) << balance
              << "  " << (isActive ? "ACTIVE" : "FROZEN") << "\n";
}