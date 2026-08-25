#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Class to store individual transaction details
class Transaction {
public:
    string type;
    double amount;

    Transaction(string t, double a) : type(t), amount(a) {}
};

// Class to manage Customer Account details and operations
class Account {
private:
    int accountNumber;
    string customerName;
    double balance;
    vector<Transaction> transactionHistory;

public:
    Account(int accNum, string name, double initialDeposit) {
        accountNumber = accNum;
        customerName = name;
        balance = initialDeposit;
        transactionHistory.push_back(Transaction("Initial Deposit", initialDeposit));
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            transactionHistory.push_back(Transaction("Deposit", amount));
            cout << "Deposit successful! New Balance: $" << fixed << setprecision(2) << balance << endl;
        } else {
            cout << "Error: Invalid deposit amount!" << endl;
        }
    }

    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            transactionHistory.push_back(Transaction("Withdrawal", amount));
            cout << "Withdrawal successful! Remaining Balance: $" << fixed << setprecision(2) << balance << endl;
        } else {
            cout << "Error: Insufficient balance or invalid amount!" << endl;
        }
    }

    void displayAccountDetails() const {
        cout << "\n=========================================" << endl;
        cout << "           ACCOUNT INFORMATION           " << endl;
        cout << "=========================================" << endl;
        cout << "Account Number : " << accountNumber << endl;
        cout << "Customer Name  : " << customerName << endl;
        cout << "Current Balance: $" << fixed << setprecision(2) << balance << endl;
        cout << "-----------------------------------------" << endl;
    }

    void displayTransactionHistory() const {
        cout << "\n--- TRANSACTION HISTORY ---" << endl;
        if (transactionHistory.empty()) {
            cout << "No transactions available." << endl;
            return;
        }
        cout << left << setw(20) << "Type" << setw(15) << "Amount ($)" << endl;
        cout << "-----------------------------------------" << endl;
        for (const auto& t : transactionHistory) {
            cout << left << setw(20) << t.type << setw(15) << fixed << setprecision(2) << t.amount << endl;
        }
    }
};

int main() {
    vector<Account> accounts;
    int nextAccountNumber = 1001;
    int choice;

    while (true) {
        cout << "\n=========================================" << endl;
        cout << "          CODEALPHA BANKING SYSTEM       " << endl;
        cout << "=========================================" << endl;
        cout << "1. Create New Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. View Account Details" << endl;
        cout << "5. View Transaction History" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        if (choice == 6) {
            cout << "Thank you for using CodeAlpha Banking System. Goodbye!" << endl;
            break;
        }

        if (choice == 1) {
            string name;
            double depositAmount;
            cout << "\nEnter Customer Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter Initial Deposit Amount: $";
            cin >> depositAmount;

            accounts.push_back(Account(nextAccountNumber, name, depositAmount));
            cout << "\nAccount created successfully! Your Account Number is: " << nextAccountNumber << endl;
            nextAccountNumber++;
        } else {
            int accNum;
            cout << "Enter Account Number: ";
            cin >> accNum;

            Account* currentAccount = nullptr;
            for (auto& acc : accounts) {
                if (acc.getAccountNumber() == accNum) {
                    currentAccount = &acc;
                    break;
                }
            }

            if (currentAccount == nullptr) {
                cout << "Error: Account not found!" << endl;
                continue;
            }

            switch (choice) {
                case 2: {
                    double amount;
                    cout << "Enter Deposit Amount: $";
                    cin >> amount;
                    currentAccount->deposit(amount);
                    break;
                }
                case 3: {
                    double amount;
                    cout << "Enter Withdrawal Amount: $";
                    cin >> amount;
                    currentAccount->withdraw(amount);
                    break;
                }
                case 4:
                    currentAccount->displayAccountDetails();
                    break;
                case 5:
                    currentAccount->displayTransactionHistory();
                    break;
                default:
                    cout << "Invalid choice!" << endl;
            }
        }
    }

    return 0;
}