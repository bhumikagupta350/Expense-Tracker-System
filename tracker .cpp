#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <map>
using namespace std;

struct Transaction {
    string type;
    string category;
    float amount;
};

void addTransaction(vector<Transaction>& t) {
    Transaction temp;
    
    cout << "Enter type (Income/Expense): ";
    cin >> temp.type;

    cout << "Enter category: ";
    cin >> temp.category;

    cout << "Enter amount: ";
    cin >> temp.amount;

    t.push_back(temp);

    cout << "Transaction Added!\n";
}


void viewTransactions(vector<Transaction>& t) {
    if(t.empty()) {
        cout << "No transactions found!\n";
        return;
    }

    cout << "\n========== TRANSACTION LIST ==========\n";

    cout << left << setw(5) << "No"
         << setw(12) << "Type"
         << setw(15) << "Category"
         << setw(10) << "Amount" << endl;

    cout << "--------------------------------------\n";

    for(int i = 0; i < t.size(); i++) {
        cout << left << setw(5) << i+1
             << setw(12) << t[i].type
             << setw(15) << t[i].category
             << setw(10) << t[i].amount << endl;
    }
}

float calculateBalance(vector<Transaction>& t) {
    float balance = 0;

    for(auto &x : t) {
        if(x.type == "Income")
            balance += x.amount;
        else
            balance -= x.amount;
    }

    return balance;
}

void saveToFile(vector<Transaction>& t) {
    ofstream file("data.txt");

    for(auto &x : t) {
        file << x.type << " "
             << x.category << " "
             << x.amount << endl;
    }

    file.close();
}

void loadFromFile(vector<Transaction>& t) {
    ifstream file("data.txt");

    Transaction temp;

    while(file >> temp.type >> temp.category >> temp.amount) {
        t.push_back(temp);
    }

    file.close();
}

float totalIncome(vector<Transaction>& t) {
    float sum = 0;
    for(auto &x : t) {
        if(x.type == "Income")
            sum += x.amount;
    }
    return sum;
}

float totalExpense(vector<Transaction>& t) {
    float sum = 0;
    for(auto &x : t) {
        if(x.type == "Expense")
            sum += x.amount;
    }
    return sum;
}

void topCategory(vector<Transaction>& t) {
    map<string, float> m;

    for(auto &x : t) {
        if(x.type == "Expense") {
            m[x.category] += x.amount;
        }
    }

    string topCat;
    float maxAmt = 0;

    for(auto &p : m) {
        if(p.second > maxAmt) {
            maxAmt = p.second;
            topCat = p.first;
        }
    }

    if(maxAmt == 0)
        cout << "No expenses yet!\n";
    else
        cout << "Top Spending Category: " << topCat 
             << " (" << maxAmt << ")\n";
}

int main() {
    vector<Transaction> t;
    loadFromFile(t);
    int choice;

do {
    cout << "\n==== Expense Tracker ====\n";
    cout << "1. Add Transaction\n";
    cout << "2. View Transactions\n";
    cout << "3. Show Balance\n";
    cout << "4. Show Analysis\n";
    cout << "5. Exit\n";
    cout << "Enter choice: ";
    cin >> choice;

    switch(choice) {
        case 1:
            addTransaction(t);
            saveToFile(t);
            break;
        case 2:
            viewTransactions(t);
            break;
        case 3:
            cout << "Balance: " << calculateBalance(t) << endl;
            break;
        case 4:
            cout << "\n--- Analysis ---\n";
            cout << "Total Income: " << totalIncome(t) << endl;
            cout << "Total Expense: " << totalExpense(t) << endl;
            topCategory(t);
            break;
        case 5:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }

    } while(choice != 5);

    return 0;
}