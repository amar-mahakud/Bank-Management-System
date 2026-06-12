# Bank Management System (C++)

A console-based banking application built in C++ that simulates core banking
operations using object-oriented programming and binary file handling for
persistent storage.

## Features

- **Create Account** – Register a new account with account number, holder
  name, account type (Savings/Current), and an initial deposit.
- **Display All Accounts** – Lists every account stored in `accounts.dat`.
- **Deposit Money** – Adds a specified amount to an existing account's balance.
- **Withdraw Money** – Subtracts a specified amount from an account's balance,
  with a check to prevent withdrawals that exceed the current balance.
- **Check Balance** – Looks up an account by account number and displays its
  full details (account number, name, type, balance).
- **Exit** – Closes the program.

## How It Works

- Account data is modeled by an `Account` class with fixed-size fields
  (`int accNo`, `char name[50]`, `char accType[15]`, `double balance`).
- All records are stored in a single binary file, `accounts.dat`, created
  automatically in the same directory as the executable the first time an
  account is added.
- Records are written and read as raw bytes (`sizeof(Account)` per record)
  using `fstream` in binary mode — no text parsing involved.
- **Deposit/Withdraw** locate the matching account by scanning the file
  record-by-record, then use `seekp` to move the write pointer back to the
  start of that record and overwrite it in place with the updated balance.
- The program runs in a loop showing a numbered menu (1–6) until the user
  selects "Exit".

## Requirements

- A C++ compiler (e.g., g++)
- C++11 or later (no special flags required)

## Build & Run

```bash
g++ -o bank BankManagementSystem.cpp
./bank
```

On Windows:

```bash
g++ -o bank.exe BankManagementSystem.cpp
bank.exe
```

## Notes / Limitations

- Account numbers are not checked for duplicates — creating an account with
  an account number that already exists will add a separate record rather
  than updating the existing one.
- There is no account deletion or update feature; only create, deposit,
  withdraw, display, and balance check are supported.
- `accounts.dat` is a binary file and is not human-readable; deleting it
  will erase all stored accounts.
- Name and account type fields are limited to 49 and 14 characters
  respectively (plus a null terminator), per the fixed array sizes in the
  `Account` class.
- No input validation is performed (e.g., negative deposit/withdrawal
  amounts, non-numeric input for account number).

  Author Amar
  
  Developed as part of the Thiranex Internship Program.
