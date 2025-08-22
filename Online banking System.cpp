#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <limits>

using namespace std;

class Transaction {
private:
    string type;
    double amount;
    string timestamp;
    string description;

public:
    Transaction(const string& t, double amt, const string& desc) 
        : type(t), amount(amt), description(desc) {
        time_t now = time(0);
        timestamp = ctime(&now);
        timestamp.pop_back(); 
    }

    void display() const {
        	 cout << left << setw(12) << type 
                  << setw(10) << fixed << setprecision(2) << amount
                  << setw(25) << timestamp 
                  << description << endl;
    }

    string toString() const {
        return type + "," + to_string(amount) + "," + timestamp + "," + description;
    }
};

class BankAccount {
private:
    string accountNumber;
    string accountHolderName;
    string pin;
    double balance;
    vector<Transaction> transactionHistory;
    bool isActive;

public:
    BankAccount() : balance(0.0), isActive(true) {}

    BankAccount(const string& accNum, const string& name, const string& p, double initialBalance = 0.0)
        : accountNumber(accNum), accountHolderName(name), pin(p), balance(initialBalance), isActive(true) {
        if (initialBalance > 0) {
            transactionHistory.push_back(Transaction("DEPOSIT", initialBalance, "Initial deposit"));
        }
    }

    
    string getAccountNumber() const { return accountNumber; }
    string getAccountHolderName() const { return accountHolderName; }
    double getBalance() const { return balance; }
    bool getIsActive() const { return isActive; }

    bool verifyPin(const string& inputPin) const {
        return pin == inputPin;
    }

    bool deposit(double amount) {
        if (!isActive) {
            cout << "Account is inactive. Cannot perform transaction." << endl;
            return false;
        }
        if (amount <= 0) {
            cout << "Invalid deposit amount. Amount must be positive." << endl;
            return false;
        }
        balance += amount;
        transactionHistory.push_back(Transaction("DEPOSIT", amount, "Cash deposit"));
        cout << "Successfully deposited $" << fixed << setprecision(2) << amount << endl;
        cout << "New balance: $" << balance << endl;
        return true;
    }

    bool withdraw(double amount) {
        if (!isActive) {
            cout << "Account is inactive. Cannot perform transaction." << endl;
            return false;
        }
        if (amount <= 0) {
            cout << "Invalid withdrawal amount. Amount must be positive." << endl;
            return false;
        }
        if (amount > balance) {
            cout << "Insufficient funds. Available balance: $" << fixed << setprecision(2) << balance << endl;
            return false;
        }
        balance -= amount;
        transactionHistory.push_back(Transaction("WITHDRAW", amount, "Cash withdrawal"));
        cout << "Successfully withdrew $" << fixed << setprecision(2) << amount << endl;
        cout << "New balance: $" << balance << endl;
        return true;
    }

    bool transferOut(double amount, const string& toAccount) {
        if (!isActive) {
            cout << "Account is inactive. Cannot perform transaction." << endl;
            return false;
        }
        if (amount <= 0) {
            cout << "Invalid transfer amount. Amount must be positive." << endl;
            return false;
        }
        if (amount > balance) {
            cout << "Insufficient funds for transfer. Available balance: $" << fixed << setprecision(2) << balance << endl;
            return false;
        }
        balance -= amount;
        transactionHistory.push_back(Transaction("TRANSFER", amount, "Transfer to account " + toAccount));
        return true;
    }

    void transferIn(double amount, const string& fromAccount) {
        if (isActive) {
            balance += amount;
            transactionHistory.push_back(Transaction("RECEIVE", amount, "Transfer from account " + fromAccount));
        }
    }

    void displayAccountInfo() const {
        cout << "\n========== ACCOUNT INFORMATION ==========\n";
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Current Balance: $" << fixed << setprecision(2) << balance << endl;
        cout << "Account Status: " << (isActive ? "Active" : "Inactive") << endl;
        cout << "========================================\n";
    }

    void displayTransactionHistory() const {
        cout << "\n========== TRANSACTION HISTORY ==========\n";
        if (transactionHistory.empty()) {
            cout << "No transactions found.\n";
        } else {
            cout << left << setw(12) << "Type" 
                      << setw(10) << "Amount" 
                      << setw(25) << "Date/Time" 
                      << "Description" << endl;
            cout << string(70, '-') << endl;
            for (const auto& transaction : transactionHistory) {
                transaction.display();
            }
        }
        cout << "========================================\n";
    }
    
    string toString() const {
        stringstream ss;
        ss << accountNumber << "," << accountHolderName << "," << pin << "," 
           << fixed << setprecision(2) << balance << "," << (isActive ? "1" : "0");
        return ss.str();
    }

    
    static BankAccount fromString(const string& data) {
        stringstream ss(data);
        string accNum, name, pin, balanceStr, activeStr;
        
        getline(ss, accNum, ',');
        getline(ss, name, ',');
        getline(ss, pin, ',');
        getline(ss, balanceStr, ',');
        getline(ss, activeStr, ',');
        
        BankAccount account(accNum, name, pin, stod(balanceStr));
        account.isActive = (activeStr == "1");
        return account;
    }
};

class BankingSystem {
private:
    map<string, BankAccount> accounts;
    int nextAccountNumber;
    const string dataFile = "bank_data.txt";

   
    string generateAccountNumber() {
        return "ACC" + to_string(nextAccountNumber++);
    }

    
    void saveData() {
        ofstream file(dataFile);
        if (file.is_open()) {
            file << nextAccountNumber << endl;
            for (const auto& pair : accounts) {
                file << pair.second.toString() << endl;
            }
            file.close();
        }
    }

    
    void loadData() {
        ifstream file(dataFile);
        if (file.is_open()) {
            string line;
            if (getline(file, line)) {
                nextAccountNumber = stoi(line);
            } else {
                nextAccountNumber = 1000;
            }
            
            while (getline(file, line)) {
                if (!line.empty()) {
                    BankAccount account = BankAccount::fromString(line);
                    accounts[account.getAccountNumber()] = account;
                }
            }
            file.close();
        } else {
            nextAccountNumber = 1000;
        }
    }

    
    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    BankingSystem() {
        loadData();
    }

    ~BankingSystem() {
        saveData();
    }

    void createAccount() {
        string name, pin, confirmPin;
        double initialDeposit;

        cout << "\n========== CREATE NEW ACCOUNT ==========\n";
        
        cout << "Enter account holder name: ";
        cin.ignore();
        getline(cin, name);
        
        if (name.empty()) {
            cout << "Invalid name. Account creation failed.\n";
            return;
        }

        do {
            cout << "Enter 4-digit PIN: ";
            cin >> pin;
            
            if (pin.length() != 4 || !all_of(pin.begin(), pin.end(), ::isdigit)) {
                cout << "PIN must be exactly 4 digits. Please try again.\n";
                continue;
            }
            
            cout << "Confirm PIN: ";
            cin >> confirmPin;
            
            if (pin != confirmPin) {
                cout << "PINs do not match. Please try again.\n";
            }
        } 
		while (pin != confirmPin || pin.length() != 4);

        cout << "Enter initial deposit amount (minimum $10): $";
        cin >> initialDeposit;

        if (cin.fail() || initialDeposit < 10) {
            clearInputBuffer();
            cout << "Invalid deposit amount. Minimum deposit is $10.\n";
            return;
        }

        string accountNumber = generateAccountNumber();
        BankAccount newAccount(accountNumber, name, pin, initialDeposit);
        accounts[accountNumber] = newAccount;
        
        cout << "\n*** Account Created Successfully! ***\n";
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << name << endl;
        cout << "Initial Balance: $" << fixed << setprecision(2) << initialDeposit << endl;
        cout << "Please remember your account number and PIN.\n";
        
        saveData();
    }

    BankAccount* login() {
        string accountNumber, pin;
        
        cout << "\n========== LOGIN ==========\n";
        cout << "Enter account number: ";
        cin >> accountNumber;
        
        auto it = accounts.find(accountNumber);
        if (it == accounts.end()) {
            cout << "Account not found.\n";
            return nullptr;
        }
        
        cout << "Enter PIN: ";
        cin >> pin;
        
        if (!it->second.verifyPin(pin)) {
            cout << "Invalid PIN.\n";
            return nullptr;
        }
        
        if (!it->second.getIsActive()) {
            cout << "Account is inactive. Please contact bank support.\n";
            return nullptr;
        }
        
        cout << "Login successful! Welcome, " << it->second.getAccountHolderName() << "!\n";
        return &(it->second);
    }

    void transferMoney(BankAccount* fromAccount) {
        string toAccountNumber;
        double amount;
        
        cout << "\n========== TRANSFER MONEY ==========\n";
        cout << "Enter recipient account number: ";
        cin >> toAccountNumber;
        
        auto it = accounts.find(toAccountNumber);
        if (it == accounts.end()) {
            cout << "Recipient account not found.\n";
            return;
        }
        
        if (!it->second.getIsActive()) {
            cout << "Recipient account is inactive. Transfer cannot be completed.\n";
            return;
        }
        
        if (toAccountNumber == fromAccount->getAccountNumber()) {
            cout << "Cannot transfer to the same account.\n";
            return;
        }
        
        cout << "Recipient: " << it->second.getAccountHolderName() << endl;
        cout << "Enter transfer amount: $";
        cin >> amount;
        
        if (cin.fail()) {
            clearInputBuffer();
            cout << "Invalid amount entered.\n";
            return;
        }
        
        if (fromAccount->transferOut(amount, toAccountNumber)) {
            it->second.transferIn(amount, fromAccount->getAccountNumber());
            cout << "Transfer successful!\n";
            cout << "Transferred $" << fixed << setprecision(2) << amount 
                      << " to " << it->second.getAccountHolderName() << endl;
            cout << "Your new balance: $" << fromAccount->getBalance() << endl;
            saveData();
        }
    }

 
    void accountMenu(BankAccount* account) {
        int choice;
        double amount;
        
        do {
            cout << "\n========== ACCOUNT MENU ==========\n";
            cout << "Welcome, " << account->getAccountHolderName() << "!\n";
            cout << "Current Balance: $" << fixed << setprecision(2) << account->getBalance() << endl;
            cout << "\n1. View Account Information\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Transfer Money\n";
            cout << "5. View Transaction History\n";
            cout << "6. Logout\n";
            cout << "\nEnter your choice (1-6): ";
            
            cin >> choice;
            
            if (cin.fail()) {
                clearInputBuffer();
                cout << "Invalid input. Please enter a number between 1 and 6.\n";
                continue;
            }
            
            switch (choice) {
                case 1:
                    account->displayAccountInfo();
                    break;
                    
                case 2:
                    cout << "Enter deposit amount: $";
                    cin >> amount;
                    if (cin.fail()) {
                        clearInputBuffer();
                        cout << "Invalid amount entered.\n";
                    } 
					else {
                        if (account->deposit(amount)) {
                            saveData();
                        }
                    }
                    break;
                    
                case 3:
                    cout << "Enter withdrawal amount: $";
                    cin >> amount;
                    if (cin.fail()) {
                        clearInputBuffer();
                        cout << "Invalid amount entered.\n";
                    } 
					else {
                        if (account->withdraw(amount)) {
                            saveData();
                        }
                    }
                    break;
                    
                case 4:
                    transferMoney(account);
                    break;
                    
                case 5:
                    account->displayTransactionHistory();
                    break;
                    
                case 6:
                    cout << "Thank you for using our banking system. Goodbye!\n";
                    break;
                    
                default:
                    cout << "Invalid choice. Please try again.\n";
            }
        } 
		while (choice != 6);
    }

    void run() {
        int choice;
        
        cout << "Welcome to Online Banking System\n";
        cout << "================================\n";
        
        do {
            cout << "\n========== MAIN MENU ==========\n";
            cout << "1. Create New Account\n";
            cout << "2. Login to Existing Account\n";
            cout << "3. Exit\n";
            cout << "\nEnter your choice (1-3): ";
            
            cin >> choice;
            
            if (cin.fail()) {
                clearInputBuffer();
                cout << "Invalid input. Please enter a number between 1 and 3.\n";
                continue;
            }
            
            switch (choice) {
                case 1:
                    createAccount();
                    break;
                    
                case 2: {
                    BankAccount* account = login();
                    if (account != nullptr) {
                        accountMenu(account);
                    }
                    break;
                }
                
                case 3:
                    cout << "Thank you for using Online Banking System. Goodbye!\n";
                    break;
                    
                default:
                    cout << "Invalid choice. Please try again.\n";
            }
        } 
		while (choice != 3);
    }
};

int main() {
    BankingSystem bankSystem;
    bankSystem.run();
    return 0;
}