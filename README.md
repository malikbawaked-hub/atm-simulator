# ATM Simulator

A C++17 and Qt 6 Widgets educational desktop app, based on Malik Bawaked's original console ATM project.

## Features

- Sign in to one of three fictional accounts.
- View balance, withdraw, deposit, transfer between accounts, and change the four-digit PIN.
- View transaction history for the signed-in account.
- Sign out and sign in as another account to verify transfers.

The original array-of-accounts approach is adapted into an `ATM` class in `atm.h`, separate from the interface in `main.cpp`. The interface was developed with AI assistance. Amounts are whole simulated currency units.

## Build on Windows (MSYS2 UCRT64)

With Qt 6, CMake, Ninja, and the UCRT64 C++ compiler installed, run from the folder containing CMakeLists.txt:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/ATMSimulator.exe
```

## Demo accounts

| Username | PIN | Initial balance |
|---|---|---:|
| malik | 1234 | 10000 |
| ahmed | 4321 | 5000 |
| ali | 1000 | 8000 |

## Limitations

For learning only, not a real banking application. Credentials are hardcoded demo values; all balances, transactions and PIN changes are in memory and reset on closing the app. No actual money, persistence, encryption or banking integration.

## Screenshots

### Login Screen
![Login](login.png)

### Dashboard
![Dashboard](dashboard.png)
