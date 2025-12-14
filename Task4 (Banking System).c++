#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ---------------- Transaction Class ----------------
class Transaction {
public:
    string type;
    double amount;

    Transaction(string t, double a) {
        type = t;
        amount = a;
    }
};

// ---------------- Account Class ----------------
class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> transactions;

public:
    Account(int accNo) {
        accountNumber = accNo;
        balance = 0.0;
    }

    int getAccountNumber() {
        return accountNumber;
    }

    double getBalance() {
        return balance;
    }

    void deposit(double amount) {
        balance += amount;
        transactions.push_back(Transaction("Deposit", amount));
        cout << "✅ Deposit successful!\n";
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "❌ Insufficient balance!\n";
            return;
        }
        balance -= amount;
        transactions.push_back(Transaction("Withdraw", amount));
        cout << "✅ Withdrawal successful!\n";
    }

    void transfer(Account &toAccount, double amount) {
        if (amount > balance) {
            cout << "❌ Insufficient balance!\n";
            return;
        }
        balance -= amount;
        toAccount.balance += amount;

        transactions.push_back(Transaction("Transfer Sent", amount));
        toAccount.transactions.push_back(Transaction("Transfer Received", amount));

        cout << "✅ Transfer successful!\n";
    }

    void showTransactions() {
        cout << "\n--- Transaction History ---\n";
        for (auto &t : transactions) {
            cout << t.type << " : " << t.amount << endl;
        }
    }

    void showAccountInfo() {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nBalance: " << balance << endl;
    }
};

// ---------------- Customer Class ----------------
class Customer {
private:
    int customerID;
    string name;
    Account account;

public:
    Customer(int id, string n, int accNo)
        : account(accNo) {
        customerID = id;
        name = n;
    }

    Account& getAccount() {
        return account;
    }

    void showCustomerInfo() {
        cout << "\nCustomer ID: " << customerID;
        cout << "\nName: " << name << endl;
        account.showAccountInfo();
    }
};

// ---------------- Main Function ----------------
int main() {

    Customer customer1(1, "Ali", 1001);
    Customer customer2(2, "Sara", 1002);

    int choice;
    double amount;

    do {
        cout << "\n=============================\n";
        cout << "      Banking System\n";
        cout << "=============================\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Transfer\n";
        cout << "4. View Account Info\n";
        cout << "5. View Transactions\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter deposit amount: ";
            cin >> amount;
            customer1.getAccount().deposit(amount);
            break;

        case 2:
            cout << "Enter withdrawal amount: ";
            cin >> amount;
            customer1.getAccount().withdraw(amount);
            break;

        case 3:
            cout << "Enter transfer amount: ";
            cin >> amount;
            customer1.getAccount().transfer(customer2.getAccount(), amount);
            break;

        case 4:
            customer1.showCustomerInfo();
            break;

        case 5:
            customer1.getAccount().showTransactions();
            break;

        case 6:
            cout << "👋 Exiting Banking System...\n";
            break;

        default:
            cout << "❌ Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}