#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Account {
    int accountNumber;
    string accountHolder;
    double balance;
    string pin;
};

vector<Account> accounts;

void createAccount() {
    Account newAccount;
    cout << "\n--- Create New Account ---\n";
    cout << "Enter Account Number: ";
    cin >> newAccount.accountNumber;
    cout << "Enter Account Holder Name: ";
    cin.ignore();
    getline(cin, newAccount.accountHolder);
    cout << "Enter Initial Balance: ";
    cin >> newAccount.balance;
    cout << "Set 4-digit PIN: ";
    cin >> newAccount.pin;
    
    accounts.push_back(newAccount);
    cout << "Account created successfully!\n";
}

void deposit() {
    int accNum;
    double amount;
    cout << "\n--- Deposit Money ---\n";
    cout << "Enter Account Number: ";
    cin >> accNum;
    cout << "Enter Amount to Deposit: ";
    cin >> amount;
    
    for (auto& acc : accounts) {
        if (acc.accountNumber == accNum) {
            acc.balance += amount;
            cout << "Deposit successful! New Balance: " << acc.balance << "\n";
            return;
        }
    }
    cout << "Account not found!\n";
}

void withdraw() {
    int accNum;
    double amount;
    string pin;
    cout << "\n--- Withdraw Money ---\n";
    cout << "Enter Account Number: ";
    cin >> accNum;
    cout << "Enter PIN: ";
    cin >> pin;
    cout << "Enter Amount to Withdraw: ";
    cin >> amount;
    
    for (auto& acc : accounts) {
        if (acc.accountNumber == accNum && acc.pin == pin) {
            if (acc.balance >= amount) {
                acc.balance -= amount;
                cout << "Withdrawal successful! New Balance: " << acc.balance << "\n";
            } else {
                cout << "Insufficient balance!\n";
            }
            return;
        }
    }
    cout << "Invalid Account Number or PIN!\n";
}

void checkBalance() {
    int accNum;
    string pin;
    cout << "\n--- Check Balance ---\n";
    cout << "Enter Account Number: ";
    cin >> accNum;
    cout << "Enter PIN: ";
    cin >> pin;
    
    for (const auto& acc : accounts) {
        if (acc.accountNumber == accNum && acc.pin == pin) {
            cout << "Account Holder: " << acc.accountHolder << "\n";
            cout << "Balance: " << acc.balance << "\n";
            return;
        }
    }
    cout << "Invalid Account Number or PIN!\n";
}

void displayMenu() {
    cout << "\n===== Banking System Menu =====";
    cout << "\n1. Create Account";
    cout << "\n2. Deposit Money";
    cout << "\n3. Withdraw Money";
    cout << "\n4. Check Balance";
    cout << "\n5. Exit";
    cout << "\nEnter your choice: ";
}

int main() {
    int choice;
    while (true) {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                checkBalance();
                break;
            case 5:
                cout << "Thank you for using Banking System!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
