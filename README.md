# Bank System

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=flat&logo=cplusplus&logoColor=white)

A console banking application in C++ built to practise object-oriented design. Data is stored in text files.

## Preview

```text
===========================================
                Main Menue
===========================================
        [1] Show Client List.
        [2] Add New Client.
        [3] Delete Client.
        [4] Update Client Info.
        [5] Find Client.
        [6] Transactions.
        [7] Manage Users.
        [8] Logout.
===========================================
```

## Features

- **Clients:** list, add, update, delete, find
- **Transactions:** deposit, withdraw, total balances
- **Users:** list, add, update, delete, find, with a login screen
- **Currencies:** a class for finding and updating exchange rates (not in the menu yet)

## Design

- `clsPerson` is the base class for `clsBankClient` and `clsUser`
- Every screen has its own class derived from `clsScreen`
- Input validation, dates, strings and utilities are separate helper classes

## Run

Open `OOPCORSEE.sln` in Visual Studio 2022 with the **Desktop development with C++** workload. The code uses the Microsoft-only `__declspec(property)` feature, so it needs the MSVC compiler.

Press **F5** and sign in with the sample account `User1` / `1234`.

## Notes

The client and user records are sample data. Passwords are stored as plain text, so this is a learning project and not suitable for real accounts.

## Credits

Built while following the object-oriented programming material by Mohammed Abu-Hadhoud (ProgrammingAdvices.com). `clsInputValidate.h` is based on his library.
