#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <algorithm>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <memory>
#include <stdexcept>
#include <limits>

using namespace std;

// Exception Handling - Custom Exception Class
class BankException : public exception {
private:
    string message;
public:
    BankException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// Abstract Base Class - Polymorphism
class Account {
protected:
    string accountNumber;
    string accountHolderName;
    double balance;
    string accountType;
    vector<string> transactionHistory;

    // Static Member - Track total accounts
    static int totalAccounts;

public:
    Account(string accNum, string holderName, double initialBalance, string type)
        : accountNumber(accNum), accountHolderName(holderName), 
          balance(initialBalance), accountType(type) {
        totalAccounts++;
        transactionHistory.push_back("Account created with balance: $" + 
                                   to_string(initialBalance));
    }

    // Virtual Destructor - Polymorphism
    virtual ~Account() {
        totalAccounts--;
    }

    // Pure Virtual Functions - Abstract Class
    virtual void displayAccountInfo() const = 0;
    virtual double calculateInterest() const = 0;

    // Virtual Functions - Can be overridden
    virtual void deposit(double amount) {
        if (amount <= 0) {
            throw BankException("Deposit amount must be positive");
        }
        balance += amount;
        transactionHistory.push_back("Deposited: $" + to_string(amount));
    }

    virtual bool withdraw(double amount) {
        if (amount <= 0) {
            throw BankException("Withdrawal amount must be positive");
        }
        if (amount > balance) {
            return false;
        }
        balance -= amount;
        transactionHistory.push_back("Withdrawn: $" + to_string(amount));
        return true;
    }

    // Getters
    string getAccountNumber() const { return accountNumber; }
    string getAccountHolderName() const { return accountHolderName; }
    double getBalance() const { return balance; }
    string getAccountType() const { return accountType; }
    const vector<string>& getTransactionHistory() const { return transactionHistory; }

    // Static Member Function
    static int getTotalAccounts() {
        return totalAccounts;
    }

    // Friend Function - Operator Overloading
    friend ostream& operator<<(ostream& os, const Account& account);
};

// Static Member Initialization
int Account::totalAccounts = 0;

// Operator Overloading
ostream& operator<<(ostream& os, const Account& account) {
    os << "Account Number: " << account.accountNumber << endl;
    os << "Holder Name: " << account.accountHolderName << endl;
    os << "Balance: $" << fixed << setprecision(2) << account.balance << endl;
    os << "Account Type: " << account.accountType << endl;
    return os;
}

// Inheritance - Savings Account
class SavingsAccount : public Account {
private:
    double interestRate;
    double minimumBalance;

public:
    SavingsAccount(string accNum, string holderName, double initialBalance, 
                  double rate = 2.5, double minBal = 100.0)
        : Account(accNum, holderName, initialBalance, "Savings"), 
          interestRate(rate), minimumBalance(minBal) {}

    // Function Overriding - Polymorphism
    void displayAccountInfo() const override {
        cout << *this;
        cout << "Interest Rate: " << interestRate << "%" << endl;
        cout << "Minimum Balance: $" << minimumBalance << endl;
    }

    double calculateInterest() const override {
        return balance * (interestRate / 100);
    }

    bool withdraw(double amount) override {
        if (balance - amount < minimumBalance) {
            throw BankException("Withdrawal would violate minimum balance requirement");
        }
        return Account::withdraw(amount);
    }

    void applyInterest() {
        double interest = calculateInterest();
        deposit(interest);
        transactionHistory.push_back("Interest applied: $" + to_string(interest));
    }
};

// Inheritance - Current Account
class CurrentAccount : public Account {
private:
    double overdraftLimit;

public:
    CurrentAccount(string accNum, string holderName, double initialBalance, 
                  double overdraft = 1000.0)
        : Account(accNum, holderName, initialBalance, "Current"), 
          overdraftLimit(overdraft) {}

    void displayAccountInfo() const override {
        cout << *this;
        cout << "Overdraft Limit: $" << overdraftLimit << endl;
    }

    double calculateInterest() const override {
        return 0.0; // Current accounts typically don't earn interest
    }

    bool withdraw(double amount) override {
        if (amount <= 0) {
            throw BankException("Withdrawal amount must be positive");
        }
        if (amount > balance + overdraftLimit) {
            return false;
        }
        balance -= amount;
        transactionHistory.push_back("Withdrawn: $" + to_string(amount));
        return true;
    }
};

// Template Class - Generic Transaction Logger
template<typename T>
class TransactionLogger {
private:
    vector<T> transactions;
public:
    void logTransaction(const T& transaction) {
        transactions.push_back(transaction);
    }

    void displayAllTransactions() const {
        for (const auto& transaction : transactions) {
            cout << transaction << endl;
        }
    }

    vector<T> getRecentTransactions(int count) const {
        vector<T> recent;
        int start = max(0, static_cast<int>(transactions.size()) - count);
        for (int i = start; i < transactions.size(); i++) {
            recent.push_back(transactions[i]);
        }
        return recent;
    }
};

// Bank Class - Main System
class Bank {
private:
    // STL Containers
    map<string, shared_ptr<Account>> accounts;
    set<string> accountNumbers;
    queue<string> transactionQueue;
    stack<string> recentOperations;
    
    // Template instance
    TransactionLogger<string> systemLogger;

    // Private constructor for Singleton Pattern
    Bank() {}

public:
    // Singleton Pattern
    static Bank& getInstance() {
        static Bank instance;
        return instance;
    }

    // Delete copy constructor and assignment operator
    Bank(const Bank&) = delete;
    Bank& operator=(const Bank&) = delete;

    // Account Management
    void createAccount(const string& type, const string& accNum, 
                      const string& holderName, double initialBalance) {
        // Algorithm - Search in Set (O(log n))
        if (accountNumbers.find(accNum) != accountNumbers.end()) {
            throw BankException("Account number already exists");
        }

        shared_ptr<Account> newAccount;
        if (type == "Savings") {
            newAccount = make_shared<SavingsAccount>(accNum, holderName, initialBalance);
        } else if (type == "Current") {
            newAccount = make_shared<CurrentAccount>(accNum, holderName, initialBalance);
        } else {
            throw BankException("Invalid account type");
        }

        // STL Map insertion
        accounts[accNum] = newAccount;
        accountNumbers.insert(accNum);
        
        systemLogger.logTransaction("Account created: " + accNum);
        recentOperations.push("Created account: " + accNum);
    }

    shared_ptr<Account> getAccount(const string& accNum) {
        auto it = accounts.find(accNum);
        if (it == accounts.end()) {
            throw BankException("Account not found");
        }
        return it->second;
    }

    // Transaction Methods
    void deposit(const string& accNum, double amount) {
        auto account = getAccount(accNum);
        account->deposit(amount);
        
        transactionQueue.push("Deposit: " + accNum + " - $" + to_string(amount));
        systemLogger.logTransaction("Deposit to " + accNum + ": $" + to_string(amount));
        recentOperations.push("Deposit to " + accNum);
    }

    bool withdraw(const string& accNum, double amount) {
        auto account = getAccount(accNum);
        bool success = account->withdraw(amount);
        
        if (success) {
            transactionQueue.push("Withdrawal: " + accNum + " - $" + to_string(amount));
            systemLogger.logTransaction("Withdrawal from " + accNum + ": $" + to_string(amount));
            recentOperations.push("Withdrawal from " + accNum);
        }
        return success;
    }

    bool transfer(const string& fromAcc, const string& toAcc, double amount) {
        auto fromAccount = getAccount(fromAcc);
        auto toAccount = getAccount(toAcc);

        if (fromAccount->withdraw(amount)) {
            toAccount->deposit(amount);
            
            string transferMsg = "Transfer: " + fromAcc + " -> " + toAcc + " - $" + to_string(amount);
            transactionQueue.push(transferMsg);
            systemLogger.logTransaction(transferMsg);
            recentOperations.push("Transfer from " + fromAcc + " to " + toAcc);
            
            return true;
        }
        return false;
    }

    // Algorithm - Sorting accounts by balance
    vector<shared_ptr<Account>> getAccountsSortedByBalance() {
        vector<shared_ptr<Account>> accountList;
        for (const auto& pair : accounts) {
            accountList.push_back(pair.second);
        }

        // STL Algorithm - Sort with Lambda Function
        sort(accountList.begin(), accountList.end(), 
             [](const shared_ptr<Account>& a, const shared_ptr<Account>& b) {
                 return a->getBalance() > b->getBalance();
             });

        return accountList;
    }

    // Algorithm - Search account by name (linear search)
    vector<shared_ptr<Account>> searchAccountsByName(const string& name) {
        vector<shared_ptr<Account>> result;
        // STL Algorithm - For each with Lambda
        for_each(accounts.begin(), accounts.end(), 
                [&](const pair<string, shared_ptr<Account>>& pair) {
                    if (pair.second->getAccountHolderName().find(name) != string::npos) {
                        result.push_back(pair.second);
                    }
                });
        return result;
    }

    // File Handling - Save and Load data
    void saveToFile(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            throw BankException("Cannot open file for writing");
        }

        for (const auto& pair : accounts) {
            auto account = pair.second;
            file << account->getAccountType() << ","
                 << account->getAccountNumber() << ","
                 << account->getAccountHolderName() << ","
                 << account->getBalance() << "\n";
        }
        file.close();
    }

    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            throw BankException("Cannot open file for reading");
        }

        accounts.clear();
        accountNumbers.clear();

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string type, accNum, holderName, balanceStr;
            
            getline(ss, type, ',');
            getline(ss, accNum, ',');
            getline(ss, holderName, ',');
            getline(ss, balanceStr, ',');
            
            double balance = stod(balanceStr);
            createAccount(type, accNum, holderName, balance);
        }
        file.close();
    }

    // Display Methods
    void displayAllAccounts() const {
        cout << "\n=== ALL ACCOUNTS ===" << endl;
        for (const auto& pair : accounts) {
            pair.second->displayAccountInfo();
            cout << "-------------------" << endl;
        }
    }

    void displayTransactionHistory(const string& accNum) {
        auto account = getAccount(accNum);
        const auto& history = account->getTransactionHistory();
        
        cout << "\n=== TRANSACTION HISTORY for " << accNum << " ===" << endl;
        for (const auto& transaction : history) {
            cout << transaction << endl;
        }
    }

    void displaySystemStats() const {
        cout << "\n=== SYSTEM STATISTICS ===" << endl;
        cout << "Total Accounts: " << Account::getTotalAccounts() << endl;
        cout << "Accounts in Bank: " << accounts.size() << endl;
    }

    // Process queued transactions
    void processTransactionQueue() {
        cout << "\n=== PROCESSING TRANSACTIONS ===" << endl;
        while (!transactionQueue.empty()) {
            cout << "Processing: " << transactionQueue.front() << endl;
            transactionQueue.pop();
        }
    }

    // Show recent operations
    void showRecentOperations() {
        cout << "\n=== RECENT OPERATIONS ===" << endl;
        stack<string> temp = recentOperations;
        int count = 0;
        while (!temp.empty() && count < 5) {
            cout << temp.top() << endl;
            temp.pop();
            count++;
        }
    }
};

// Utility Functions
void displayMenu() {
    cout << "\n=== BANK MANAGEMENT SYSTEM ===" << endl;
    cout << "1. Create Account" << endl;
    cout << "2. Deposit" << endl;
    cout << "3. Withdraw" << endl;
    cout << "4. Transfer" << endl;
    cout << "5. View Account Info" << endl;
    cout << "6. View Transaction History" << endl;
    cout << "7. View All Accounts" << endl;
    cout << "8. Search Accounts by Name" << endl;
    cout << "9. View Accounts Sorted by Balance" << endl;
    cout << "10. Save to File" << endl;
    cout << "11. Load from File" << endl;
    cout << "12. System Statistics" << endl;
    cout << "13. Process Transactions" << endl;
    cout << "14. Recent Operations" << endl;
    cout << "15. Apply Interest (Savings)" << endl;
    cout << "0. Exit" << endl;
    cout << "Choose an option: ";
}

double getAmountInput() {
    double amount;
    while (true) {
        cin >> amount;
        if (cin.fail() || amount < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid amount. Please enter a positive number: ";
        } else {
            break;
        }
    }
    return amount;
}

// Main Function
int main() {
    Bank& bank = Bank::getInstance();
    int choice;
    
    // Sample data for demonstration
    try {
        bank.createAccount("Savings", "SA001", "John Doe", 1000.0);
        bank.createAccount("Current", "CA001", "Jane Smith", 5000.0);
        bank.createAccount("Savings", "SA002", "Alice Johnson", 2500.0);
    } catch (const BankException& e) {
        cout << "Error: " << e.what() << endl;
    }

    do {
        displayMenu();
        cin >> choice;
        cin.ignore(); // Clear newline character

        try {
            switch (choice) {
                case 1: {
                    string type, accNum, name;
                    double initialDeposit;
                    
                    cout << "Enter account type (Savings/Current): ";
                    getline(cin, type);
                    cout << "Enter account number: ";
                    getline(cin, accNum);
                    cout << "Enter account holder name: ";
                    getline(cin, name);
                    cout << "Enter initial deposit: $";
                    initialDeposit = getAmountInput();
                    
                    bank.createAccount(type, accNum, name, initialDeposit);
                    cout << "Account created successfully!" << endl;
                    break;
                }
                
                case 2: {
                    string accNum;
                    double amount;
                    
                    cout << "Enter account number: ";
                    getline(cin, accNum);
                    cout << "Enter deposit amount: $";
                    amount = getAmountInput();
                    
                    bank.deposit(accNum, amount);
                    cout << "Deposit successful!" << endl;
                    break;
                }
                
                case 3: {
                    string accNum;
                    double amount;
                    
                    cout << "Enter account number: ";
                    getline(cin, accNum);
                    cout << "Enter withdrawal amount: $";
                    amount = getAmountInput();
                    
                    if (bank.withdraw(accNum, amount)) {
                        cout << "Withdrawal successful!" << endl;
                    } else {
                        cout << "Withdrawal failed! Insufficient balance." << endl;
                    }
                    break;
                }
                
                case 4: {
                    string fromAcc, toAcc;
                    double amount;
                    
                    cout << "Enter source account number: ";
                    getline(cin, fromAcc);
                    cout << "Enter destination account number: ";
                    getline(cin, toAcc);
                    cout << "Enter transfer amount: $";
                    amount = getAmountInput();
                    
                    if (bank.transfer(fromAcc, toAcc, amount)) {
                        cout << "Transfer successful!" << endl;
                    } else {
                        cout << "Transfer failed! Insufficient balance." << endl;
                    }
                    break;
                }
                
                case 5: {
                    string accNum;
                    cout << "Enter account number: ";
                    getline(cin, accNum);
                    
                    auto account = bank.getAccount(accNum);
                    account->displayAccountInfo();
                    break;
                }
                
                case 6: {
                    string accNum;
                    cout << "Enter account number: ";
                    getline(cin, accNum);
                    
                    bank.displayTransactionHistory(accNum);
                    break;
                }
                
                case 7:
                    bank.displayAllAccounts();
                    break;
                
                case 8: {
                    string name;
                    cout << "Enter name to search: ";
                    getline(cin, name);
                    
                    auto results = bank.searchAccountsByName(name);
                    cout << "\n=== SEARCH RESULTS ===" << endl;
                    for (const auto& account : results) {
                        account->displayAccountInfo();
                        cout << "-------------------" << endl;
                    }
                    break;
                }
                
                case 9: {
                    auto sortedAccounts = bank.getAccountsSortedByBalance();
                    cout << "\n=== ACCOUNTS SORTED BY BALANCE ===" << endl;
                    for (const auto& account : sortedAccounts) {
                        account->displayAccountInfo();
                        cout << "-------------------" << endl;
                    }
                    break;
                }
                
                case 10: {
                    bank.saveToFile("bank_data.txt");
                    cout << "Data saved to file successfully!" << endl;
                    break;
                }
                
                case 11: {
                    bank.loadFromFile("bank_data.txt");
                    cout << "Data loaded from file successfully!" << endl;
                    break;
                }
                
                case 12:
                    bank.displaySystemStats();
                    break;
                
                case 13:
                    bank.processTransactionQueue();
                    break;
                
                case 14:
                    bank.showRecentOperations();
                    break;
                
                case 15: {
                    string accNum;
                    cout << "Enter savings account number: ";
                    getline(cin, accNum);
                    
                    auto account = bank.getAccount(accNum);
                    if (auto savings = dynamic_pointer_cast<SavingsAccount>(account)) {
                        savings->applyInterest();
                        cout << "Interest applied successfully!" << endl;
                    } else {
                        cout << "This account is not a savings account!" << endl;
                    }
                    break;
                }
                
                case 0:
                    cout << "Thank you for using Bank Management System!" << endl;
                    break;
                
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
        } catch (const BankException& e) {
            cout << "Error: " << e.what() << endl;
        } catch (const exception& e) {
            cout << "Unexpected error: " << e.what() << endl;
        }
        
    } while (choice != 0);

    return 0;
}
