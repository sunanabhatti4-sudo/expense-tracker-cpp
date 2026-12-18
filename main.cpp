#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

struct Expense {
    string category;
    double amount;
    string note;
};

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(tolower(c));
    });
    return s;
}

void saveExpenses(const vector<Expense>& expenses) {
    ofstream file("expenses.txt");
    for (const auto& e : expenses) {
        file << e.category << "|" << e.amount << "|" << e.note << "\n";
    }
    file.close();
}

void loadExpenses(vector<Expense>& expenses) {
    ifstream file("expenses.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) continue;

        Expense e;
        e.category = line.substr(0, p1);
        e.amount = stod(line.substr(p1 + 1, p2 - p1 - 1));
        e.note = line.substr(p2 + 1);
        expenses.push_back(e);
    }
    file.close();
}

void addExpense(vector<Expense>& expenses) {
    Expense e;
    cout << "Category (e.g., Food, Travel, Books): ";
    cin >> e.category;
    cout << "Amount (INR): ";
    cin >> e.amount;
    cin.ignore();
    cout << "Short note: ";
    getline(cin, e.note);

    expenses.push_back(e);
    saveExpenses(expenses);
    cout << "Expense saved!\n";
}

void viewExpenses(const vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }

    double total = 0;
    cout << "\n--- Your Expenses ---\n";
    for (size_t i = 0; i < expenses.size(); ++i) {
        cout << i + 1 << ". [" << expenses[i].category << "] Rs. "
             << fixed << setprecision(2) << expenses[i].amount
             << " - " << expenses[i].note << "\n";
        total += expenses[i].amount;
    }
    cout << "---------------------\n";
    cout << "Total Spent: Rs. " << fixed << setprecision(2) << total << "\n";
}

void deleteExpense(vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "No expenses to delete.\n";
        return;
    }

    viewExpenses(expenses);
    size_t index;
    cout << "Enter expense number to delete (0 to cancel): ";
    cin >> index;

    if (index == 0) {
        cout << "Delete cancelled.\n";
        return;
    }
    if (index > expenses.size()) {
        cout << "Invalid expense number.\n";
        return;
    }

    expenses.erase(expenses.begin() + static_cast<long>(index - 1));
    saveExpenses(expenses);
    cout << "Expense deleted and file updated!\n";
}

void searchByCategory(const vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }

    string query;
    cout << "Enter category to search: ";
    cin >> query;
    string target = toLower(query);

    double subtotal = 0;
    int count = 0;
    cout << "\n--- Matching Expenses ---\n";
    for (size_t i = 0; i < expenses.size(); ++i) {
        if (toLower(expenses[i].category) == target) {
            cout << i + 1 << ". [" << expenses[i].category << "] Rs. "
                 << fixed << setprecision(2) << expenses[i].amount
                 << " - " << expenses[i].note << "\n";
            subtotal += expenses[i].amount;
            count++;
        }
    }

    if (count == 0) {
        cout << "No expenses found for category '" << query << "'.\n";
    } else {
        cout << "-------------------------\n";
        cout << "Subtotal (" << query << "): Rs. "
             << fixed << setprecision(2) << subtotal << "\n";
    }
}

int main() {
    vector<Expense> expenses;
    loadExpenses(expenses);

    int choice;
    do {
        cout << "\n=== Expense Tracker ===\n";
        cout << "1. Add Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Delete Expense\n";
        cout << "4. Search by Category\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        if (choice == 1) {
            addExpense(expenses);
        } else if (choice == 2) {
            viewExpenses(expenses);
        } else if (choice == 3) {
            deleteExpense(expenses);
        } else if (choice == 4) {
            searchByCategory(expenses);
        } else if (choice == 5) {
            cout << "Goodbye!\n";
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);

    return 0;
}
