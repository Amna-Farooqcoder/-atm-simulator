#pragma once
#include "Bank.h"

class ATM {
private:
    Bank& bank;
    Account* currentUser;
    int loginAttempts;
    const int MAX_ATTEMPTS = 3;
    const std::string ADMIN_PIN = "admin123";

    void clearScreen() const;
    void printHeader(const std::string& title) const;
    void printDivider() const;
    void pressEnterToContinue() const;
    std::string getHiddenInput(const std::string& prompt) const;

    void showWelcomeScreen();
    void showUserMenu();
    void showAdminMenu();

    void doLogin();
    void doCheckBalance();
    void doTransfer();
    void doTransactionHistory();
    void doChangePIN();
    void doLogout();

    void adminLogin();
    void adminListAccounts();
    void adminCreateAccount();
    void adminDeleteAccount();
    void adminFreezeAccount();
    void adminViewTransactions();

public:
    ATM(Bank& b);
    void run();
};