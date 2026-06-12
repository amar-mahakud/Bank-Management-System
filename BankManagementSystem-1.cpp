#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

// ---------------- Account Class ----------------
class Account {
public:
    int accNo;
    char name[50];
    char accType[15];
    double balance;

    void getData() {
        cout << "Enter Account Number: ";
        cin >> accNo;
        cin.ignore();
        cout << "Enter Account Holder Name: ";
        cin.getline(name, 50);
        cout << "Enter Account Type (Savings/Current): ";
        cin.getline(accType, 15);
        cout << "Enter Initial Deposit: ";
        cin >> balance;
    }

    void showData() {
        cout << "Account No: " << accNo << "\n";
        cout << "Name: " << name << "\n";
        cout << "Type: " << accType << "\n";
        cout << "Balance: " << balance << "\n";
        cout << "------------------------\n";
    }

    int getAccNo() {
        return accNo;
    }
};

// ---------------- Create Account ----------------
void createAccount() {
    Account acc;
    acc.getData();

    fstream file;
    file.open("accounts.dat", ios::binary | ios::out | ios::app);

    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    file.write((char*)&acc, sizeof(Account));
    file.close();

    cout << "Account created successfully!\n";
}

// ---------------- Display All Accounts ----------------
void displayAllAccounts() {
    Account acc;
    fstream file;
    file.open("accounts.dat", ios::binary | ios::in);

    if (!file) {
        cout << "Error opening file or no records found!\n";
        return;
    }

    cout << "\n----- All Accounts -----\n";
    bool found = false;

    while (file.read((char*)&acc, sizeof(Account))) {
        acc.showData();
        found = true;
    }

    if (!found) {
        cout << "No accounts found.\n";
    }

    file.close();
}

// ---------------- Deposit Money ----------------
void depositMoney() {
    int accNo;
    double amount;
    cout << "Enter Account Number: ";
    cin >> accNo;
    cout << "Enter amount to deposit: ";
    cin >> amount;

    Account acc;
    fstream file;
    file.open("accounts.dat", ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    bool found = false;

    while (file.read((char*)&acc, sizeof(Account))) {
        if (acc.getAccNo() == accNo) {
            acc.balance += amount;

            int pos = -1 * (int)sizeof(Account);
            file.seekp(pos, ios::cur);
            file.write((char*)&acc, sizeof(Account));

            found = true;
            cout << "Deposit successful! New balance: " << acc.balance << "\n";
            break;
        }
    }

    if (!found) {
        cout << "Account not found.\n";
    }

    file.close();
}

// ---------------- Withdraw Money ----------------
void withdrawMoney() {
    int accNo;
    double amount;
    cout << "Enter Account Number: ";
    cin >> accNo;
    cout << "Enter amount to withdraw: ";
    cin >> amount;

    Account acc;
    fstream file;
    file.open("accounts.dat", ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    bool found = false;

    while (file.read((char*)&acc, sizeof(Account))) {
        if (acc.getAccNo() == accNo) {
            found = true;

            if (acc.balance < amount) {
                cout << "Insufficient balance! Current balance: " << acc.balance << "\n";
                break;
            }

            acc.balance -= amount;

            int pos = -1 * (int)sizeof(Account);
            file.seekp(pos, ios::cur);
            file.write((char*)&acc, sizeof(Account));

            cout << "Withdrawal successful! New balance: " << acc.balance << "\n";
            break;
        }
    }

    if (!found) {
        cout << "Account not found.\n";
    }

    file.close();
}

// ---------------- Check Balance ----------------
void checkBalance() {
    int accNo;
    cout << "Enter Account Number: ";
    cin >> accNo;

    Account acc;
    fstream file;
    file.open("accounts.dat", ios::binary | ios::in);

    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    bool found = false;

    while (file.read((char*)&acc, sizeof(Account))) {
        if (acc.getAccNo() == accNo) {
            cout << "\n----- Account Details -----\n";
            acc.showData();
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Account not found.\n";
    }

    file.close();
}

// ---------------- Main Menu ----------------
int main() {
    int choice;

    do {
        cout << "\n===== Bank Management System =====\n";
        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Check Balance\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                displayAllAccounts();
                break;
            case 3:
                depositMoney();
                break;
            case 4:
                withdrawMoney();
                break;
            case 5:
                checkBalance();
                break;
            case 6:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
