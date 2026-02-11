#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
using namespace std;

// Account Class
class Account {
private:
    int accountNumber;
    string name;
    double balance;
    string phone;
    string address;
    
public:
    Account() : accountNumber(0), name(""), balance(0.0), phone(""), address("") {}
    
    Account(int accNo, string accName, double accBalance, string accPhone, string accAddress) {
        accountNumber = accNo;
        name = accName;
        balance = accBalance;
        phone = accPhone;
        address = accAddress;
    }
    
    // Getters
    int getAccountNumber() { return accountNumber; }
    string getName() { return name; }
    double getBalance() { return balance; }
    string getPhone() { return phone; }
    string getAddress() { return address; }
    
    // Operations
    void deposit(double amount) {
        balance += amount;
        cout << "✅ Amount $" << amount << " deposited successfully!\n";
        cout << "💰 New Balance: $" << balance << endl;
    }
    
    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "❌ Insufficient balance!\n";
            cout << "💰 Current Balance: $" << balance << endl;
            return false;
        }
        balance -= amount;
        cout << "✅ Amount $" << amount << " withdrawn successfully!\n";
        cout << "💰 New Balance: $" << balance << endl;
        return true;
    }
    
    void display() {
        cout << left << setw(15) << accountNumber 
             << setw(25) << name 
             << setw(15) << "$" + to_string(balance)
             << setw(15) << phone 
             << setw(30) << address << endl;
    }
    
    void saveToFile(ofstream &out) {
        out << accountNumber << "," << name << "," << balance << "," 
            << phone << "," << address << endl;
    }
};

// Transaction Class
class Transaction {
private:
    int transactionId;
    int accountNumber;
    string type;
    double amount;
    string date;
    
public:
    Transaction(int tid, int accNo, string ttype, double tamount) {
        transactionId = tid;
        accountNumber = accNo;
        type = ttype;
        amount = tamount;
        
        time_t now = time(0);
        date = ctime(&now);
        date = date.substr(0, date.length()-1);
    }
    
    void saveToFile(ofstream &out) {
        out << transactionId << "," << accountNumber << "," 
            << type << "," << amount << "," << date << endl;
    }
};

// Bank Management System
class BankSystem {
private:
    vector<Account> accounts;
    int nextAccountNo;
    int nextTransactionId;
    
public:
    BankSystem() {
        nextAccountNo = 1001;
        nextTransactionId = 1;
        loadFromFile();
    }
    
    // Create new account
    void createAccount() {
        string name, phone, address;
        double initialDeposit;
        
        cout << "\n🏦 === CREATE NEW ACCOUNT === 🏦\n";
        cout << "Enter Customer Name: ";
        cin.ignore();
        getline(cin, name);
        
        cout << "Enter Phone Number: ";
        getline(cin, phone);
        
        cout << "Enter Address: ";
        getline(cin, address);
        
        cout << "Enter Initial Deposit: $";
        cin >> initialDeposit;
        
        if (initialDeposit < 100) {
            cout << "❌ Minimum initial deposit is $100!\n";
            return;
        }
        
        Account newAccount(nextAccountNo, name, initialDeposit, phone, address);
        accounts.push_back(newAccount);
        
        cout << "\n✅ Account created successfully!\n";
        cout << "🏧 Your Account Number: " << nextAccountNo << endl;
        cout << "💰 Initial Balance: $" << initialDeposit << endl;
        
        // Record transaction
        recordTransaction(nextAccountNo, "Account Opening", initialDeposit);
        
        nextAccountNo++;
        saveToFile();
    }
    
    // Deposit money
    void depositMoney() {
        int accNo;
        double amount;
        
        cout << "\n💰 === DEPOSIT MONEY === 💰\n";
        cout << "Enter Account Number: ";
        cin >> accNo;
        
        Account* acc = findAccount(accNo);
        if (acc == NULL) {
            cout << "❌ Account not found!\n";
            return;
        }
        
        cout << "Account Holder: " << acc->getName() << endl;
        cout << "Current Balance: $" << acc->getBalance() << endl;
        cout << "Enter Amount to Deposit: $";
        cin >> amount;
        
        if (amount <= 0) {
            cout << "❌ Invalid amount!\n";
            return;
        }
        
        acc->deposit(amount);
        recordTransaction(accNo, "Deposit", amount);
        saveToFile();
    }
    
    // Withdraw money
    void withdrawMoney() {
        int accNo;
        double amount;
        
        cout << "\n💸 === WITHDRAW MONEY === 💸\n";
        cout << "Enter Account Number: ";
        cin >> accNo;
        
        Account* acc = findAccount(accNo);
        if (acc == NULL) {
            cout << "❌ Account not found!\n";
            return;
        }
        
        cout << "Account Holder: " << acc->getName() << endl;
        cout << "Current Balance: $" << acc->getBalance() << endl;
        cout << "Enter Amount to Withdraw: $";
        cin >> amount;
        
        if (amount <= 0) {
            cout << "❌ Invalid amount!\n";
            return;
        }
        
        if (acc->withdraw(amount)) {
            recordTransaction(accNo, "Withdrawal", amount);
            saveToFile();
        }
    }
    
    // Check balance
    void checkBalance() {
        int accNo;
        
        cout << "\n📊 === CHECK BALANCE === 📊\n";
        cout << "Enter Account Number: ";
        cin >> accNo;
        
        Account* acc = findAccount(accNo);
        if (acc == NULL) {
            cout << "❌ Account not found!\n";
            return;
        }
        
        cout << "\n✅ Account Found!\n";
        cout << "═══════════════════════════════\n";
        cout << "Account Number: " << acc->getAccountNumber() << endl;
        cout << "Account Holder: " << acc->getName() << endl;
        cout << "Current Balance: $" << acc->getBalance() << endl;
        cout << "Phone: " << acc->getPhone() << endl;
        cout << "Address: " << acc->getAddress() << endl;
        cout << "═══════════════════════════════\n";
    }
    
    // Display all accounts
    void displayAllAccounts() {
        if (accounts.empty()) {
            cout << "\n📭 No accounts in the system.\n";
            return;
        }
        
        cout << "\n🏦 === ALL BANK ACCOUNTS === 🏦\n";
        cout << left << setw(15) << "Account No" 
             << setw(25) << "Customer Name" 
             << setw(15) << "Balance" 
             << setw(15) << "Phone" 
             << setw(30) << "Address" << endl;
        cout << string(100, '═') << endl;
        
        for (auto &acc : accounts) {
            acc.display();
        }
    }
    
    // Close account
    void closeAccount() {
        int accNo;
        
        cout << "\n❌ === CLOSE ACCOUNT === ❌\n";
        cout << "Enter Account Number: ";
        cin >> accNo;
        
        for (auto it = accounts.begin(); it != accounts.end(); ++it) {
            if (it->getAccountNumber() == accNo) {
                cout << "Account Holder: " << it->getName() << endl;
                cout << "Final Balance: $" << it->getBalance() << endl;
                
                char confirm;
                cout << "Are you sure you want to close this account? (y/n): ";
                cin >> confirm;
                
                if (confirm == 'y' || confirm == 'Y') {
                    recordTransaction(accNo, "Account Closed", it->getBalance());
                    accounts.erase(it);
                    cout << "✅ Account closed successfully!\n";
                    saveToFile();
                }
                return;
            }
        }
        cout << "❌ Account not found!\n";
    }
    
    // Find account helper
    Account* findAccount(int accNo) {
        for (auto &acc : accounts) {
            if (acc.getAccountNumber() == accNo) {
                return &acc;
            }
        }
        return NULL;
    }
    
    // Record transaction
    void recordTransaction(int accNo, string type, double amount) {
        ofstream transFile("transactions.txt", ios::app);
        Transaction t(nextTransactionId++, accNo, type, amount);
        t.saveToFile(transFile);
        transFile.close();
    }
    
    // Save to file
    void saveToFile() {
        ofstream outFile("accounts.txt");
        for (auto &acc : accounts) {
            acc.saveToFile(outFile);
        }
        outFile.close();
    }
    
    // Load from file
    void loadFromFile() {
        ifstream inFile("accounts.txt");
        if (!inFile) return;
        
        string line;
        while (getline(inFile, line)) {
            size_t pos = 0;
            vector<string> tokens;
            
            while ((pos = line.find(',')) != string::npos) {
                tokens.push_back(line.substr(0, pos));
                line.erase(0, pos + 1);
            }
            tokens.push_back(line);
            
            if (tokens.size() == 5) {
                int accNo = stoi(tokens[0]);
                string name = tokens[1];
                double balance = stod(tokens[2]);
                string phone = tokens[3];
                string address = tokens[4];
                
                Account acc(accNo, name, balance, phone, address);
                accounts.push_back(acc);
                
                if (accNo >= nextAccountNo) {
                    nextAccountNo = accNo + 1;
                }
            }
        }
        inFile.close();
    }
    
    // Main menu
    void menu() {
        int choice;
        do {
            cout << "\n🏦 BANK MANAGEMENT SYSTEM 🏦\n";
            cout << string(50, '=') << endl;
            cout << "1. 🆕 Create New Account\n";
            cout << "2. 💰 Deposit Money\n";
            cout << "3. 💸 Withdraw Money\n";
            cout << "4. 📊 Check Balance\n";
            cout << "5. 📋 Display All Accounts\n";
            cout << "6. ❌ Close Account\n";
            cout << "7. 🚪 Exit\n";
            cout << string(50, '=') << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1: createAccount(); break;
                case 2: depositMoney(); break;
                case 3: withdrawMoney(); break;
                case 4: checkBalance(); break;
                case 5: displayAllAccounts(); break;
                case 6: closeAccount(); break;
                case 7: 
                    cout << "\n👋 Thank you for using Bank Management System!\n";
                    cout << "🏦 Have a great day!\n";
                    break;
                default: cout << "\n❌ Invalid choice! Try again.\n";
            }
        } while (choice != 7);
    }
};

// Main function
int main() {
    BankSystem bank;
    cout << "\n🏦 WELCOME TO BANK MANAGEMENT SYSTEM 🏦\n";
    bank.menu();
    return 0;
}
