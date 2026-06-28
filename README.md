# -atm-simulator
ATM Simulator built in C++ with OOP. Features: customer login with PIN, balance check, fund transfer, transaction history, and admin panel. Data persists using file storage.
# ATM Simulator in C++

A fully functional ATM Simulator built using C++ and Object-Oriented Programming concepts.

## Features
- Customer login with PIN (3 attempts max)
- Check account balance
- Fund transfer between accounts
- Transaction history (last 10 transactions)
- Change PIN
- Admin panel (create, delete, freeze/unfreeze accounts)
- Data persistence using file storage (accounts.dat, transactions.dat)

## Project Structure
| File | Description |
|------|-------------|
| main.cpp | Entry point |
| Account.h/.cpp | Account class - data and operations |
| Bank.h/.cpp | Bank class - manages all accounts and file I/O |
| ATM.h/.cpp | ATM class - full terminal UI |

## How to Run

### Compile
```bash
g++ -std=c++17 -o atm main.cpp Account.cpp Bank.cpp ATM.cpp
```

### Run
```bash
./atm
```

## Default Credentials
- Admin Password: `admin123`
- Create customer accounts from Admin Panel

## Concepts Used
- Object-Oriented Programming (OOP)
- File I/O (fstream)
- STL (vector, map, string)
- Cross-platform support (Windows & Linux)

## Author
Amna Farooq — BSc Mathematics with AI, UET Lahore
