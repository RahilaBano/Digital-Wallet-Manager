# Digital Wallet Manager

A console-based **Digital Wallet Manager** built in **C++** to demonstrate core **Data Structures and Algorithms** concepts alongside persistent file handling.

## Features

- **Account Management:** Create accounts with a unique ID and 4-digit PIN, display all accounts, and search by Account ID.
- **PIN-Based Login:** Authenticate into a personal account dashboard to view balance, deposit, or withdraw funds.
- **Financial Operations:** Deposit, withdraw (with insufficient-balance protection), and transfer money between accounts.
- **Pending Payment Management (Queue):** Add utility bills/payments, view the queue in FIFO order, and process the next payment when funds are available.
- **Completed Payments Log:** Permanently appends every processed bill payment to a log file (`completed_payments.txt`) and lets you view them anytime.
- **Transaction History (Linked List):** Automatically records every successful deposit, withdrawal, transfer, and bill payment.
- **Undo Last Transaction (Stack):** Safely rolls back the most recent deposit, withdrawal, or transfer without allowing negative balances.
- **Sort Accounts (Bubble Sort):** Sort and display a copy of all accounts by **Balance** (highest to lowest) or **Name** (A–Z) without altering the original Account ID order.
- **Data Persistence:** Automatically loads data on startup and saves accounts, transactions, and pending payments on exit using text files.

## Data Structures & Algorithms Used

| Structure / Algorithm | Purpose in Project | Complexity |
| :--- | :--- | :--- |
| **`vector<Account>`** | Stores account records dynamically for listing, lookup, and balance updates. | $O(n)$ search |
| **Singly Linked List** | Stores `Transaction` history nodes sequentially in memory. | $O(n)$ append/display |
| **Queue (FIFO)** | Manages `Payment` bills so the first bill added is the first one processed. | $O(1)$ enqueue/dequeue |
| **Stack (LIFO)** | Manages `UndoNode` records so the most recent transaction is reversed first. | $O(1)$ push/pop |
| **Bubble Sort** | Sorts a temporary copy of accounts by balance or name. | $O(n^2)$ worst case |

## Project Structure

```text
Digital-Wallet-Manager/
├── data/
│   ├── accounts.txt           # Saved accounts and PINs
│   ├── completed_payments.txt # Permanent log of completed bill payments (append mode)
│   ├── pending_payments.txt   # Saved pending payment queue (FIFO)
│   └── transactions.txt       # Saved transaction history (Linked List)
├── src/
│   └── main.cpp               # Complete C++ source code
└── README.md