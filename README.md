# expense-tracker-cpp

A simple CLI-based Expense Tracker built in C++ with file handling.

## Features
- Add expenses with category, amount (INR), and short note
- View all recorded expenses and total amount spent
- Delete an expense by number (syncs with `expenses.txt`)
- Search expenses by category with case-insensitive matching and subtotal
- Automatic saving/loading using `expenses.txt`

## How to Run
Compile and run using any C++ compiler (like `g++`):

```bash
g++ main.cpp -o expense_tracker
./expense_tracker
```
