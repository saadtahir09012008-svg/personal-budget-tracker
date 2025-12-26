#include <iostream>
#include <fstream>
#include <cstdlib>   
using namespace std;
string transactions[100][4];

int transactionCount = 0;
double totalIncome = 0;
double totalExpense = 0;

//===============functions==============================
void clearScreen();
void loadFromFile();
void saveToFile();
void showMainMenu();
void addIncome();
void addExpense();
void viewBalance();
void showAllTransactions();
void searchTransaction();
void deleteTransaction();

//===================== CLEAR SCREEN ===================
void clearScreen() {
    system("cls");  
}

//=====================load file ==================
void loadFromFile() {
    ifstream file("transactions.txt");
    if (!file) return;

    transactionCount = 0;
    totalIncome = 0;
    totalExpense = 0;

    while (file >> transactions[transactionCount][0]
                >> transactions[transactionCount][1]
                >> transactions[transactionCount][2]
                >> transactions[transactionCount][3]) {

        double amount = stod(transactions[transactionCount][3]);

        if (transactions[transactionCount][1] == "Income")
            totalIncome += amount;
        else
            totalExpense += amount;

        transactionCount++;
    }
    file.close();
}

void saveToFile() {
    ofstream file("transactions.txt");
    for (int i = 0; i < transactionCount; i++) {
        file << transactions[i][0] << " "
             << transactions[i][1] << " "
             << transactions[i][2] << " "
             << transactions[i][3] << endl;
    }
    file.close();
}

//===================== MENU ===========================
void showMainMenu() {
    cout << "====================================\n";
    cout << "        PERSONAL BUDGET MANAGER      \n";
    cout << "====================================\n";
    cout << "1. Add Income\n";
    cout << "2. Add Expense\n";
    cout << "3. View Balance\n";
    cout << "4. Show All Transactions\n";
    cout << "5. Search Transaction\n";
    cout << "6. Delete Transaction\n";
    cout << "7. Exit\n";
    cout << "Enter choice: ";
}

//===================== ADD INCOME =====================
void addIncome() {
    string amount;

    transactions[transactionCount][0] = to_string(transactionCount + 1);
    transactions[transactionCount][1] = "Income";

    cout << "Enter income source: ";
    cin >> transactions[transactionCount][2];

    cout << "Enter amount: ";
    cin >> amount;
    transactions[transactionCount][3] = amount;

    totalIncome += stod(amount);
    transactionCount++;

    saveToFile();
    cout << "\nIncome added successfully!\n";
}

//===================== ADD EXPENSE ====================
void addExpense() {
    string amount;

    transactions[transactionCount][0] = to_string(transactionCount + 1);
    transactions[transactionCount][1] = "Expense";

    cout << "Enter expense category: ";
    cin >> transactions[transactionCount][2];

    cout << "Enter amount: ";
    cin >> amount;
    transactions[transactionCount][3] = amount;

    totalExpense += stod(amount);
    transactionCount++;

    saveToFile();
    cout << "\nExpense added successfully!\n";
}

//===================== VIEW BALANCE ===================
void viewBalance() {
    cout << "\nTotal Income  : " << totalIncome;
    cout << "\nTotal Expense : " << totalExpense;
    cout << "\nBalance       : " << (totalIncome - totalExpense) << endl;
}

//===================== SHOW RECORDS ===================
void showAllTransactions() {
    if (transactionCount == 0) {
        cout << "\nNo transactions available.\n";
        return;
    }

    cout << "\nID\tType\tCategory\tAmount\n";
    cout << "--------------------------------------------\n";

    for (int i = 0; i < transactionCount; i++) {
        cout << transactions[i][0] << "\t"
             << transactions[i][1] << "\t"
             << transactions[i][2] << "\t\t"
             << transactions[i][3] << endl;
    }
}

//===================== SEARCH =========================
void searchTransaction() {
    string key;
    cout << "Enter category to search: ";
    cin >> key;

    bool found = false;
    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i][2] == key) {
            cout << transactions[i][0] << "\t"
                 << transactions[i][1] << "\t"
                 << transactions[i][2] << "\t"
                 << transactions[i][3] << endl;
            found = true;
        }
    }

    if (!found)
        cout << "\nNo transaction found.\n";
}

//===================== DELETE =========================
void deleteTransaction() {
    string id;
    cout << "Enter transaction ID to delete: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i][0] == id) {

            double amount = stod(transactions[i][3]);

            if (transactions[i][1] == "Income")
                totalIncome -= amount;
            else
                totalExpense -= amount;

            for (int j = i; j < transactionCount - 1; j++) {
                for (int k = 0; k < 4; k++)
                    transactions[j][k] = transactions[j + 1][k];
            }

            transactionCount--;

            // Reassign IDs
            for (int i = 0; i < transactionCount; i++)
                transactions[i][0] = to_string(i + 1);

            found = true;
            break;
        }
    }

    if (found) {
        saveToFile();
        cout << "\nTransaction deleted successfully.\n";
    } else {
        cout << "\nTransaction ID not found.\n";
    }
}

//===================== MAIN ===========================
int main() {
    loadFromFile();
    int choice;

    do {
        clearScreen();
        showMainMenu();
        cin >> choice;
        clearScreen();

        switch (choice) {
            case 1: addIncome(); break;
            case 2: addExpense(); break;
            case 3: viewBalance(); break;
            case 4: showAllTransactions(); break;
            case 5: searchTransaction(); break;
            case 6: deleteTransaction(); break;
            case 7: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice!\n";
        }

        if (choice != 7) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }

    } while (choice != 7);

    return 0;
}
