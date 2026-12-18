# Digital Wallet Manager

A console-based **Digital Wallet Manager** built in **C++** to demonstrate core **Data Structures and Algorithms** concepts alongside persistent file handling.

## Features

- **Account Management:** Create accounts with a unique ID and 4-digit PIN, display all accounts, and search by Account ID.
- **PIN-Based Login:** Authenticate into a personal account dashboard to view balance, deposit, or withdraw funds.
- **Financial Operations:** Deposit, withdraw (with insufficient-balance protection), and transfer money between accounts.
- **Pending Payment Management (Queue):** Add utility bills/payments, view the queue in order, and process the next payment when funds are available.
- **Transaction History (Linked List):** Automatically records every successful deposit, withdrawal, transfer, and bill payment.
- **Undo Last Transaction (Stack):** Safely rolls back the most recent deposit, withdrawal, or transfer without allowing negative balances.
- **Data Persistence:** Automatically loads data on startup and saves accounts, transactions, and pending payments on exit using text files.

## Data Structures Used

| Data Structure | Purpose in Project |
| :--- | :--- |
| **`vector<Account>`** | Stores account records dynamically for listing, lookup, and balance updates. |
| **Singly Linked List** | Stores `Transaction` history nodes sequentially in memory. |
| **Queue (FIFO)** | Manages `Payment` bills so the first bill added is the first one processed. |
| **Stack (LIFO)** | Manages `UndoNode` records so the most recent transaction is reversed first. |

## Project Structure

```text
Digital-Wallet-Manager/
├── data/
│   ├── accounts.txt           # Saved accounts and PINs
│   ├── completed_payments.txt # Reserved for completed bill payments
│   ├── pending_payments.txt   # Saved pending payment queue (FIFO)
│   └── transactions.txt       # Saved transaction history (Linked List)
├── src/
│   └── main.cpp               # Complete C++ source code
└── README.md