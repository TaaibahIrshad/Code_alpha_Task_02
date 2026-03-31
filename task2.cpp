#include <iostream>
#include <vector>
using namespace std;
class Transaction {
public:
    string type;
    double amount;
    Transaction(string t, double a) {
        type = t;
        amount = a;
    }
    void display() {
        cout << type << " : " << amount << endl;
    }
};
class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> history;
public:
    Account(int accNo) {
        accountNumber = accNo;
        balance = 0;
    }
    int getAccountNumber() {
        return accountNumber;
    }
    double getBalance() {
        return balance;
    }
    void deposit(double amount) {
        balance += amount;
        history.push_back(Transaction("Deposit", amount));
    }
    void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            history.push_back(Transaction("Withdraw", amount));
        } else {
            cout << "Insufficient balance!" << endl;
        }
    }
    void transfer(Account &receiver, double amount) {
        if (amount <= balance) {
            balance -= amount;
            receiver.balance += amount;

            history.push_back(Transaction("Transfer Sent", amount));
            receiver.history.push_back(Transaction("Transfer Received", amount));
        } else {
            cout << "Transfer failed! Not enough balance." << endl;
        }
    }
    void showTransactions() {
        cout << "\nTransaction History:\n";
        for (int i = 0; i < history.size(); i++) {
            history[i].display();
        }
    }
    void displayAccount() {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nBalance: " << balance << endl;
    }
};
class Customer {
private:
    string name;
    int customerID;
    vector<Account> accounts;
public:
    Customer(string n, int id) {
        name = n;
        customerID = id;
    }
void createAccount(int accNo) {
        accounts.push_back(Account(accNo));
    }
Account* getAccount(int accNo) {
        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accNo) {
                return &accounts[i];
            }
        }
        return NULL;
    }
void displayCustomer() {
        cout << "\nCustomer Name: " << name;
        cout << "\nCustomer ID: " << customerID << endl;
    }
};
int main() {
    Customer c1("Ali", 101);
    c1.createAccount(1);
    c1.createAccount(2);
    Account* acc1 = c1.getAccount(1);
    Account* acc2 = c1.getAccount(2);
    if (acc1 && acc2) {
        acc1->deposit(1000);
        acc1->withdraw(200);
        acc1->transfer(*acc2, 300);
        acc1->displayAccount();
        acc1->showTransactions();
        acc2->displayAccount();
        acc2->showTransactions();
    }
    return 0;
}