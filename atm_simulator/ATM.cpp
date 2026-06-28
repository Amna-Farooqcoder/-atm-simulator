#include "ATM.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <thread>
#include <chrono>

#ifdef _WIN32
  #include <conio.h>
  #define CLEAR "cls"
#else
  #include <termios.h>
  #include <unistd.h>
  #define CLEAR "clear"
#endif

ATM::ATM(Bank& b) : bank(b), currentUser(nullptr), loginAttempts(0) {}

void ATM::clearScreen() const { system(CLEAR); }

void ATM::printDivider() const {
    std::cout << "  " << std::string(46, '-') << "\n";
}

void ATM::printHeader(const std::string& title) const {
    clearScreen();
    std::cout << "\n";
    std::cout << "  +----------------------------------------------+\n";
    std::cout << "  |         PAKISTAN NATIONAL BANK  ATM          |\n";
    std::cout << "  +----------------------------------------------+\n";
    std::cout << "  |  " << std::left << std::setw(44) << title << "|\n";
    std::cout << "  +----------------------------------------------+\n\n";
}

void ATM::pressEnterToContinue() const {
    std::cout << "\n  Press ENTER to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

std::string ATM::getHiddenInput(const std::string& prompt) const {
    std::cout << "  " << prompt;
    std::string input;
#ifdef _WIN32
    char ch;
    while ((ch = _getch()) != '\r') {
        if (ch == '\b') {
            if (!input.empty()) { input.pop_back(); std::cout << "\b \b"; }
        } else { input += ch; std::cout << '*'; }
    }
    std::cout << "\n";
#else
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    std::getline(std::cin, input);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    std::cout << "\n";
#endif
    return input;
}

void ATM::run() {
    bank.loadFromFiles();
    while (true) {
        showWelcomeScreen();
    }
}

void ATM::showWelcomeScreen() {
    printHeader("Welcome");
    std::cout << "  [1]  Customer Login\n";
    std::cout << "  [2]  Admin Panel\n";
    std::cout << "  [0]  Exit\n\n";
    printDivider();
    std::cout << "  Choice: ";
    int choice; std::cin >> choice;
    std::cin.ignore();

    switch (choice) {
        case 1: doLogin();    break;
        case 2: adminLogin(); break;
        case 0:
            printHeader("Goodbye!");
            std::cout << "  Thank you for using PNB ATM.\n\n";
            exit(0);
        default:
            std::cout << "  Invalid option.\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(800));
    }
}

void ATM::doLogin() {
    loginAttempts = 0;
    while (loginAttempts < MAX_ATTEMPTS) {
        printHeader("Customer Login");

        int accNum;
        std::cout << "  Account Number: ";
        std::cin >> accNum;
        std::cin.ignore();

        Account* acc = bank.findAccount(accNum);
        if (!acc) {
            std::cout << "\n  X  Account not found.\n";
            loginAttempts++;
            pressEnterToContinue();
            continue;
        }

        std::string pin = getHiddenInput("Enter PIN: ");

        if (!acc->verifyPIN(pin)) {
            loginAttempts++;
            std::cout << "\n  X  Wrong PIN. Attempts left: "
                      << (MAX_ATTEMPTS - loginAttempts) << "\n";
            pressEnterToContinue();
            continue;
        }

        if (!acc->getIsActive()) {
            std::cout << "\n  X  This account is frozen. Contact the bank.\n";
            pressEnterToContinue();
            return;
        }

        currentUser = acc;
        loginAttempts = 0;
        showUserMenu();
        return;
    }

    printHeader("Account Locked");
    std::cout << "  Too many failed attempts.\n";
    pressEnterToContinue();
}

void ATM::showUserMenu() {
    while (currentUser != nullptr) {
        printHeader("Main Menu  --  " + currentUser->getHolderName());
        std::cout << "  [1]  Check Balance\n";
        std::cout << "  [2]  Transfer Funds\n";
        std::cout << "  [3]  Transaction History\n";
        std::cout << "  [4]  Change PIN\n";
        std::cout << "  [0]  Logout\n\n";
        printDivider();
        std::cout << "  Choice: ";
        int choice; std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
            case 1: doCheckBalance();       break;
            case 2: doTransfer();           break;
            case 3: doTransactionHistory(); break;
            case 4: doChangePIN();          break;
            case 0: doLogout();             return;
            default:
                std::cout << "  Invalid option.\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(600));
        }
    }
}

void ATM::doCheckBalance() {
    printHeader("Account Balance");
    std::cout << "  Account Holder : " << currentUser->getHolderName() << "\n";
    std::cout << "  Account Number : " << currentUser->getAccountNumber() << "\n";
    printDivider();
    std::cout << "  Available Balance : Rs. "
              << std::fixed << std::setprecision(2)
              << currentUser->getBalance() << "\n";
    pressEnterToContinue();
}

void ATM::doTransfer() {
    printHeader("Transfer Funds");
    std::cout << "  Your Balance: Rs. "
              << std::fixed << std::setprecision(2)
              << currentUser->getBalance() << "\n\n";

    int toAcc;
    std::cout << "  Recipient Account Number: ";
    std::cin >> toAcc;
    std::cin.ignore();

    if (toAcc == currentUser->getAccountNumber()) {
        std::cout << "\n  X  Cannot transfer to your own account.\n";
        pressEnterToContinue();
        return;
    }

    Account* recipient = bank.findAccount(toAcc);
    if (!recipient || !recipient->getIsActive()) {
        std::cout << "\n  X  Recipient account not found or inactive.\n";
        pressEnterToContinue();
        return;
    }

    std::cout << "  Recipient Name : " << recipient->getHolderName() << "\n";
    std::cout << "  Amount to Transfer: Rs. ";
    double amount; std::cin >> amount;
    std::cin.ignore();

    if (amount <= 0 || amount > currentUser->getBalance()) {
        std::cout << "\n  X  Invalid amount or insufficient funds.\n";
        pressEnterToContinue();
        return;
    }

    std::cout << "\n  Confirm transfer of Rs. "
              << std::fixed << std::setprecision(2)
              << amount << " to " << recipient->getHolderName()
              << "? [y/n]: ";
    char confirm; std::cin >> confirm; std::cin.ignore();

    if (confirm != 'y' && confirm != 'Y') {
        std::cout << "  Transfer cancelled.\n";
        pressEnterToContinue();
        return;
    }

    if (bank.transfer(currentUser->getAccountNumber(), toAcc, amount)) {
        std::cout << "\n  Transfer successful!\n";
        std::cout << "  New Balance: Rs. "
                  << std::fixed << std::setprecision(2)
                  << currentUser->getBalance() << "\n";
    } else {
        std::cout << "\n  X  Transfer failed.\n";
    }
    pressEnterToContinue();
}

void ATM::doTransactionHistory() {
    printHeader("Transaction History  --  Acc#" +
                std::to_string(currentUser->getAccountNumber()));

    const auto& txs = currentUser->getTransactions();
    if (txs.empty()) {
        std::cout << "  No transactions yet.\n";
        pressEnterToContinue();
        return;
    }

    int start = std::max(0, (int)txs.size() - 10);
    std::cout << "  " << std::left
              << std::setw(14) << "Type"
              << std::setw(12) << "Amount"
              << std::setw(14) << "Balance After"
              << "Date/Time\n";
    printDivider();

    for (int i = start; i < (int)txs.size(); i++) {
        const auto& t = txs[i];
        std::cout << "  " << std::left
                  << std::setw(14) << t.type
                  << "Rs." << std::setw(9) << std::fixed << std::setprecision(2) << t.amount
                  << "Rs." << std::setw(11) << t.balanceAfter
                  << t.timestamp << "\n";
    }
    pressEnterToContinue();
}

void ATM::doChangePIN() {
    printHeader("Change PIN");
    std::string current = getHiddenInput("Current PIN  : ");
    if (!currentUser->verifyPIN(current)) {
        std::cout << "\n  X  Incorrect current PIN.\n";
        pressEnterToContinue();
        return;
    }
    std::string newPin  = getHiddenInput("New PIN      : ");
    std::string confirm = getHiddenInput("Confirm PIN  : ");
    if (newPin != confirm || newPin.empty()) {
        std::cout << "\n  X  PINs do not match.\n";
        pressEnterToContinue();
        return;
    }
    currentUser->changePIN(newPin);
    bank.saveToFiles();
    std::cout << "\n  PIN changed successfully.\n";
    pressEnterToContinue();
}

void ATM::doLogout() {
    printHeader("Logged Out");
    std::cout << "  Goodbye, " << currentUser->getHolderName() << "!\n";
    std::cout << "  Please collect your card.\n";
    currentUser = nullptr;
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

void ATM::adminLogin() {
    printHeader("Admin Login");
    std::string pin = getHiddenInput("Admin Password: ");
    if (pin != ADMIN_PIN) {
        std::cout << "\n  X  Wrong password.\n";
        pressEnterToContinue();
        return;
    }
    showAdminMenu();
}

void ATM::showAdminMenu() {
    while (true) {
        printHeader("Admin Panel");
        std::cout << "  [1]  List All Accounts\n";
        std::cout << "  [2]  Create New Account\n";
        std::cout << "  [3]  Delete Account\n";
        std::cout << "  [4]  Freeze / Unfreeze Account\n";
        std::cout << "  [5]  View Account Transactions\n";
        std::cout << "  [0]  Exit Admin Panel\n\n";
        printDivider();
        std::cout << "  Choice: ";
        int choice; std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
            case 1: adminListAccounts();     break;
            case 2: adminCreateAccount();    break;
            case 3: adminDeleteAccount();    break;
            case 4: adminFreezeAccount();    break;
            case 5: adminViewTransactions(); break;
            case 0: return;
            default:
                std::cout << "  Invalid option.\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(600));
        }
    }
}

void ATM::adminListAccounts() {
    printHeader("All Accounts  (" + std::to_string(bank.totalAccounts()) + " total)");
    bank.listAllAccounts();
    pressEnterToContinue();
}

void ATM::adminCreateAccount() {
    printHeader("Create New Account");

    std::cout << "  Full Name     : ";
    std::string name;
    std::getline(std::cin, name);

    std::string pin     = getHiddenInput("Set PIN       : ");
    std::string pinConf = getHiddenInput("Confirm PIN   : ");

    if (pin != pinConf || pin.empty()) {
        std::cout << "\n  X  PINs do not match.\n";
        pressEnterToContinue();
        return;
    }

    std::cout << "  Initial Deposit (Rs.): ";
    double deposit; std::cin >> deposit;
    std::cin.ignore();

    int newNum = bank.createAccount(name, pin, deposit);
    std::cout << "\n  Account created successfully!\n";
    std::cout << "  Account Number: " << newNum << "\n";
    pressEnterToContinue();
}

void ATM::adminDeleteAccount() {
    printHeader("Delete Account");
    std::cout << "  Account Number to delete: ";
    int accNum; std::cin >> accNum; std::cin.ignore();

    Account* acc = bank.findAccount(accNum);
    if (!acc) {
        std::cout << "\n  X  Account not found.\n";
        pressEnterToContinue();
        return;
    }

    std::cout << "  Delete account of " << acc->getHolderName()
              << "? This is PERMANENT. [y/n]: ";
    char c; std::cin >> c; std::cin.ignore();
    if (c != 'y' && c != 'Y') {
        std::cout << "  Cancelled.\n";
        pressEnterToContinue();
        return;
    }

    if (bank.deleteAccount(accNum))
        std::cout << "\n  Account deleted.\n";
    else
        std::cout << "\n  X  Failed.\n";
    pressEnterToContinue();
}

void ATM::adminFreezeAccount() {
    printHeader("Freeze / Unfreeze Account");
    std::cout << "  Account Number: ";
    int accNum; std::cin >> accNum; std::cin.ignore();

    Account* acc = bank.findAccount(accNum);
    if (!acc) {
        std::cout << "\n  X  Account not found.\n";
        pressEnterToContinue();
        return;
    }

    std::string action = acc->getIsActive() ? "Freeze" : "Unfreeze";
    std::cout << "  " << action << " account of "
              << acc->getHolderName() << "? [y/n]: ";
    char c; std::cin >> c; std::cin.ignore();
    if (c != 'y' && c != 'Y') {
        std::cout << "  Cancelled.\n";
        pressEnterToContinue();
        return;
    }

    if (acc->getIsActive())
        bank.freezeAccount(accNum);
    else
        bank.unfreezeAccount(accNum);

    bank.saveToFiles();
    std::cout << "\n  Done. Account is now "
              << (acc->getIsActive() ? "ACTIVE" : "FROZEN") << ".\n";
    pressEnterToContinue();
}

void ATM::adminViewTransactions() {
    printHeader("View Account Transactions");
    std::cout << "  Account Number: ";
    int accNum; std::cin >> accNum; std::cin.ignore();

    Account* acc = bank.findAccount(accNum);
    if (!acc) {
        std::cout << "\n  X  Account not found.\n";
        pressEnterToContinue();
        return;
    }

    currentUser = acc;
    doTransactionHistory();
    currentUser = nullptr;
}