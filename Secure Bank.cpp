#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX = 100;           // maximum number of accounts

struct Account {
    string username;
    int pin;
    double balance;
};

Account accounts[MAX];
int total = 0;                 // how many accounts exist right now

// ---------- FILE HANDLING ----------
void loadAccounts() {
    ifstream file("accounts.txt");
    total = 0;
    while (total < MAX && file >> accounts[total].username
                               >> accounts[total].pin
                               >> accounts[total].balance) {
        total++;
    }
    file.close();
}

void saveAccounts() {
    ofstream file("accounts.txt");
    for (int i = 0; i < total; i++) {
        file << accounts[i].username << " "
             << accounts[i].pin << " "
             << accounts[i].balance << endl;
    }
    file.close();
}


// returns index of the username, or -1 if not found
int findUser(string name) {
    for (int i = 0; i < total; i++) {
        if (accounts[i].username == name)
            return i;
    }
    return -1; //linear search
}

// ---------- FEATURES ----------
void createAccount() {
    if (total >= MAX) {
        cout << "Bank is full. Cannot create more accounts.\n";
        return;
    }

    string name;
    int pin;

    cout << "Enter a username (no spaces): ";
    cin >> name;

    if (findUser(name) != -1) {
        cout << "Username already exists. Try another.\n";
        return;
    }

    cout << "Set a 4-digit PIN: ";
    cin >> pin;

    if (pin < 1000 || pin > 9999) {
        cout << "PIN must be exactly 4 digits.\n";
        return;
    }

    accounts[total].username = name;
    accounts[total].pin = pin;
    accounts[total].balance = 0;
    total++;

    saveAccounts();
    cout << "Account created successfully!\n";
}

// returns index of logged-in user, or -1 if login failed
int login() {
    string name;
    int pin;

    cout << "Username: ";
    cin >> name;
    cout << "PIN: ";
    cin >> pin;

    int index = findUser(name);

    if (index == -1 || accounts[index].pin != pin) {
        cout << "Invalid Credentials.\n";
        return -1;
    }

    cout << "Login successful. Welcome, " << name << "!\n";
    return index;
}

void checkBalance(int i) {
    cout << "Your balance: " << accounts[i].balance << endl;
}

void deposit(int i) {
    double amount;
    cout << "Enter amount to deposit: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount.\n";
        return;
    }

    accounts[i].balance += amount;
    saveAccounts();
    cout << "Deposit successful. New balance: " << accounts[i].balance << endl;
}

void withdraw(int i) {
    double amount;
    cout << "Enter amount to withdraw: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount.\n";
    }
    else if (amount > accounts[i].balance) {
        cout << "Insufficient balance.\n";
    }
    else {
        accounts[i].balance -= amount;
        saveAccounts();
        cout << "Withdrawal successful. New balance: " << accounts[i].balance << endl;
    }
}

// OPTIONAL FEATURE: send money to another account
void sendMoney(int i) {
    string receiverName;
    double amount;

    cout << "Enter receiver's username: ";
    cin >> receiverName;

    int r = findUser(receiverName);

    if (r == -1) {
        cout << "Account not found.\n";
        return;
    }
    if (r == i) {
        cout << "You cannot send money to yourself.\n";
        return;
    }

    cout << "Enter amount to send: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount.\n";
    }
    else if (amount > accounts[i].balance) {
        cout << "Insufficient balance.\n";
    }
    else {
        accounts[i].balance -= amount;
        accounts[r].balance += amount;
        saveAccounts();
        cout << "Sent Rs. " << amount << " to " << receiverName << " successfully.\n";
    }
}

// ---------- MENUS ----------
void userMenu(int i) {
    int choice;
    do {
        cout << "\n--- " << accounts[i].username << "'s Wallet ---\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Send Money\n";      // remove this line if you skip transfer
        cout << "5. Logout\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: checkBalance(i); break;
            case 2: deposit(i);      break;
            case 3: withdraw(i);     break;
            case 4: sendMoney(i);    break;
            case 5: cout << "Logged out.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 5);
}

int main() {
    loadAccounts();

    int choice;
    do {
        cout << "\n===== SECURE BANK =====\n";
        cout << "1. Create Account\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2: {
                int index = login();
                if (index != -1)
                    userMenu(index);
                break;
            }
            case 3:
                cout << "Thank you for using Secure Bank. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 3);

    return 0;
}
