#include<iostream>
#include <fstream>

#include<string>
#include <vector>

using namespace std;

class Account{
public:
    int id;
     string name;
    string pin;
    double balance;

    Account(int i, string n, string p, double b){
        id = i;
          name =n;
        pin = p;
         balance = b;
    }


    void checkBalance() {
        cout << "\nCurrent Balance: " << balance<< endl; //  for balance
    }

void deposit(double amount){
    balance += amount;
        cout << "Deposit successful! New balance: " << balance << endl;// deposit
    }

    void withdraw(double amount){//functino fr withdraw
        if (amount >balance) {
            cout << "Insufficient balance!" << endl;
        } else {
            balance -= amount;
            cout << "Withdrawal successful! New balance: " << balance << endl;
        }
    }

 void changePin(string newPin){
    pin = newPin;
        cout << "PIN changed successfully!" << endl;
    }
};

vector<Account> loadAccounts(string filename) {
    vector<Account> accounts;
    ifstream infile(filename);
    int id;
    string name, pin;
    double balance;
    while (infile >> id >> name >> pin >> balance) {
        accounts.push_back(Account(id, name, pin, balance));
    }
    infile.close();
    return accounts;
}

void saveAccounts(string filename, vector<Account>& accounts) {
    ofstream outfile(filename);
    for (auto& acc : accounts) {
        outfile << acc.id << " " << acc.name << " " << acc.pin << " " << acc.balance << endl;
    }
    outfile.close();
}

int main() {
    vector<Account> accounts = loadAccounts("atm.txt");

    string inputName, inputPin;
    cout << "Enter Account Name: ";
       cin >> inputName;
    cout << "Enter PIN: ";
        cin >> inputPin;


  int index =-1;
    for (int i = 0; i < accounts.size(); i++) {
        if (accounts[i].name == inputName && accounts[i].pin == inputPin) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Login failed! Invalid name or PIN." <<endl;
        return 0;
    }

    cout << "\nLogin successful! Welcome, " << accounts[index].name << endl;

    int choice;
    do {
        cout << "\nATM Menu:\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Change PIN\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            accounts[index].checkBalance();
            break;
        case 2: {
            double amt;
          cout << "Enter amount to deposit: ";
            cin >>amt;
            accounts[index].deposit(amt);
            break;
        }
        case 3: {
            double amt;
            cout << "Enter amount to withdraw: ";
            cin >> amt;
            accounts[index].withdraw(amt);
            break;
        }
        case 4: {
            string newPin;
            cout << "Enter new PIN: ";
            cin >> newPin;
            accounts[index].changePin(newPin);
            break;
        }
        case 5:
            cout << "Thank you for using the ATM!" << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
        }

        //save updates
        saveAccounts("atm.txt", accounts);

    } while (choice != 5);

    return 0;
}
