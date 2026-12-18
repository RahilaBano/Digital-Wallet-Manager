#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <fstream>

using namespace std;

// Account structure
struct Account
{
    int accountID;
    string name;
    string phone;
    string pin;
    double balance;
};

// Transaction Node
struct Transaction
{
    int transactionID;
    string type;
    int accountID;
    int relatedAccountID;
    double amount;

    Transaction* next;
};

// Pending Payment Queue Node
struct Payment
{
    int paymentID;
    int accountID;
    string billType;
    double amount;

    Payment* next;
};

// Undo Stack Node (LIFO)
struct UndoNode
{
    string type;          // "Deposit", "Withdrawal", "Transfer"
    int accountID;        // Main account (or sender for transfer)
    int relatedAccountID; // Receiver for transfer (0 otherwise)
    double amount;

    UndoNode* next;
};

// ==================== FILE HANDLING FUNCTIONS ====================

// Save all accounts to ../data/accounts.txt
void saveAccounts(const vector<Account>& accounts)
{
    ofstream outFile("../data/accounts.txt");

    if (!outFile)
    {
        cout << "Error: Could not open ../data/accounts.txt for saving!\n";
        return;
    }

    for (int i = 0; i < accounts.size(); i++)
    {
        outFile << accounts[i].accountID << endl;
        outFile << accounts[i].name << endl;
        outFile << accounts[i].phone << endl;
        outFile << accounts[i].pin << endl;
        outFile << accounts[i].balance << endl;
    }

    outFile.close();
}

// Load all accounts from ../data/accounts.txt
void loadAccounts(vector<Account>& accounts, int& nextAccountID)
{
    ifstream inFile("../data/accounts.txt");

    if (!inFile)
    {
        return; // File doesn't exist yet or is empty; start fresh
    }

    Account acc;
    while (inFile >> acc.accountID)
    {
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(inFile, acc.name);
        getline(inFile, acc.phone);
        getline(inFile, acc.pin);
        inFile >> acc.balance;

        accounts.push_back(acc);

        // Keep nextAccountID ahead of the highest loaded ID
        if (acc.accountID >= nextAccountID)
        {
            nextAccountID = acc.accountID + 1;
        }
    }

    inFile.close();
}

// Save all transactions (Linked List) to ../data/transactions.txt
void saveTransactions(Transaction* head)
{
    ofstream outFile("../data/transactions.txt");

    if (!outFile)
    {
        cout << "Error: Could not open ../data/transactions.txt for saving!\n";
        return;
    }

    Transaction* temp = head;
    while (temp != NULL)
    {
        outFile << temp->transactionID << endl;
        outFile << temp->type << endl;
        outFile << temp->accountID << endl;
        outFile << temp->relatedAccountID << endl;
        outFile << temp->amount << endl;

        temp = temp->next;
    }

    outFile.close();
}

// Load all transactions (Linked List) from ../data/transactions.txt
void loadTransactions(Transaction*& head, int& nextTransactionID)
{
    ifstream inFile("../data/transactions.txt");

    if (!inFile)
    {
        return;
    }

    int id, accID, relAccID;
    string type;
    double amount;

    while (inFile >> id)
    {
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(inFile, type);
        inFile >> accID >> relAccID >> amount;

        Transaction* newTransaction = new Transaction;
        newTransaction->transactionID = id;
        newTransaction->type = type;
        newTransaction->accountID = accID;
        newTransaction->relatedAccountID = relAccID;
        newTransaction->amount = amount;
        newTransaction->next = NULL;

        if (head == NULL)
        {
            head = newTransaction;
        }
        else
        {
            Transaction* temp = head;
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            temp->next = newTransaction;
        }

        if (id >= nextTransactionID)
        {
            nextTransactionID = id + 1;
        }
    }

    inFile.close();
}

// Save all pending payments (Queue) to ../data/pending_payments.txt
void savePendingPayments(Payment* front)
{
    ofstream outFile("../data/pending_payments.txt");

    if (!outFile)
    {
        cout << "Error: Could not open ../data/pending_payments.txt for saving!\n";
        return;
    }

    Payment* temp = front;
    while (temp != NULL)
    {
        outFile << temp->paymentID << endl;
        outFile << temp->accountID << endl;
        outFile << temp->billType << endl;
        outFile << temp->amount << endl;

        temp = temp->next;
    }

    outFile.close();
}

// Load all pending payments (Queue) from ../data/pending_payments.txt
void loadPendingPayments(Payment*& front, Payment*& rear, int& nextPaymentID)
{
    ifstream inFile("../data/pending_payments.txt");

    if (!inFile)
    {
        return;
    }

    int payID, accID;
    string billType;
    double amount;

    while (inFile >> payID >> accID)
    {
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(inFile, billType);
        inFile >> amount;

        Payment* newPayment = new Payment;
        newPayment->paymentID = payID;
        newPayment->accountID = accID;
        newPayment->billType = billType;
        newPayment->amount = amount;
        newPayment->next = NULL;

        if (front == NULL)
        {
            front = newPayment;
            rear = newPayment;
        }
        else
        {
            rear->next = newPayment;
            rear = newPayment;
        }

        if (payID >= nextPaymentID)
        {
            nextPaymentID = payID + 1;
        }
    }

    inFile.close();
}

// Append a processed bill payment to ../data/completed_payments.txt
void saveCompletedPayment(const Payment* p)
{
    ofstream outFile("../data/completed_payments.txt", ios::app);

    if (!outFile)
    {
        cout << "Error: Could not open ../data/completed_payments.txt!\n";
        return;
    }

    outFile << p->paymentID << endl;
    outFile << p->accountID << endl;
    outFile << p->billType << endl;
    outFile << p->amount << endl;

    outFile.close();
}

// Read and display all completed payments from ../data/completed_payments.txt
void displayCompletedPayments()
{
    ifstream inFile("../data/completed_payments.txt");

    cout << "\n========== COMPLETED PAYMENTS ==========\n";

    if (!inFile)
    {
        cout << "No completed payments found!\n";
        return;
    }

    int payID, accID;
    string billType;
    double amount;
    bool hasRecords = false;

    while (inFile >> payID >> accID)
    {
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(inFile, billType);
        inFile >> amount;

        hasRecords = true;
        cout << "\nPayment ID: " << payID;
        cout << "\nAccount ID: " << accID;
        cout << "\nBill Type: " << billType;
        cout << "\nAmount Paid: Rs. " << amount;
        cout << "\n----------------------------------\n";
    }

    if (!hasRecords)
    {
        cout << "No completed payments found!\n";
    }

    inFile.close();
}

// ==================== ACCOUNT FUNCTIONS ====================

// Function to create an account
void createAccount(vector<Account>& accounts, int& nextAccountID)
{
    Account newAccount;

    newAccount.accountID = nextAccountID;
    newAccount.balance = 0.0;

    cout << "\n========== CREATE ACCOUNT ==========\n";

    cout << "Enter account holder name: ";
    getline(cin, newAccount.name);

    cout << "Enter phone number: ";
    getline(cin, newAccount.phone);

    cout << "Set a 4-digit PIN: ";
    getline(cin, newAccount.pin);

    accounts.push_back(newAccount);

    cout << "\nAccount created successfully!\n";
    cout << "Your Account ID: " << newAccount.accountID << endl;

    nextAccountID++;
}

// Function to display all accounts
void displayAccounts(const vector<Account>& accounts)
{
    cout << "\n========== ALL ACCOUNTS ==========\n";

    if (accounts.empty())
    {
        cout << "No accounts found!\n";
        return;
    }

    for (int i = 0; i < accounts.size(); i++)
    {
        cout << "\nAccount ID: " << accounts[i].accountID;
        cout << "\nName: " << accounts[i].name;
        cout << "\nPhone: " << accounts[i].phone;
        cout << "\nBalance: Rs. " << accounts[i].balance;
        cout << "\n----------------------------------\n";
    }
}

// Function to sort and display accounts using Bubble Sort
void sortAndDisplayAccounts(const vector<Account>& accounts)
{
    cout << "\n========== SORT ACCOUNTS ==========\n";

    if (accounts.empty())
    {
        cout << "No accounts found!\n";
        return;
    }

    int sortChoice;
    cout << "1. Sort by Balance (Highest to Lowest)\n";
    cout << "2. Sort by Name (A to Z)\n";
    cout << "\nEnter your choice: ";
    cin >> sortChoice;

    if (sortChoice != 1 && sortChoice != 2)
    {
        cout << "\nInvalid choice!\n";
        return;
    }

    // Work on a copy so the original order stays intact
    vector<Account> sorted = accounts;
    int n = sorted.size();

    // Bubble Sort
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            bool shouldSwap = false;

            if (sortChoice == 1 && sorted[j].balance < sorted[j + 1].balance)
            {
                shouldSwap = true; // Descending balance
            }
            else if (sortChoice == 2 && sorted[j].name > sorted[j + 1].name)
            {
                shouldSwap = true; // Alphabetical A-Z
            }

            if (shouldSwap)
            {
                Account temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    cout << "\n========== SORTED ACCOUNTS ==========\n";
    for (int i = 0; i < n; i++)
    {
        cout << "\nAccount ID: " << sorted[i].accountID;
        cout << "\nName: " << sorted[i].name;
        cout << "\nPhone: " << sorted[i].phone;
        cout << "\nBalance: Rs. " << sorted[i].balance;
        cout << "\n----------------------------------\n";
    }
}

// ==================== TRANSACTION LINKED LIST ====================

// Function to add a transaction to the linked list
void addTransaction(Transaction*& head, int& nextTransactionID,
                    string type, int accountID,
                    int relatedAccountID, double amount)
{
    Transaction* newTransaction = new Transaction;

    newTransaction->transactionID = nextTransactionID;
    newTransaction->type = type;
    newTransaction->accountID = accountID;
    newTransaction->relatedAccountID = relatedAccountID;
    newTransaction->amount = amount;
    newTransaction->next = NULL;

    if (head == NULL)
    {
        head = newTransaction;
    }
    else
    {
        Transaction* temp = head;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newTransaction;
    }

    nextTransactionID++;
}

// Function to display transaction history
void displayTransactionHistory(Transaction* head)
{
    cout << "\n========== TRANSACTION HISTORY ==========\n";

    if (head == NULL)
    {
        cout << "No transactions found!\n";
        return;
    }

    Transaction* temp = head;

    while (temp != NULL)
    {
        cout << "\nTransaction ID: " << temp->transactionID;
        cout << "\nType: " << temp->type;
        cout << "\nAccount ID: " << temp->accountID;

        if (temp->relatedAccountID != 0)
        {
            cout << "\nRelated Account ID: " << temp->relatedAccountID;
        }

        cout << "\nAmount: Rs. " << temp->amount;
        cout << "\n----------------------------------\n";

        temp = temp->next;
    }
}

// ==================== PAYMENT QUEUE (FIFO) ====================

// Function to add a pending payment to the queue (Enqueue)
void addPendingPayment(Payment*& front, Payment*& rear,
                       int& nextPaymentID,
                       const vector<Account>& accounts)
{
    int accountID;
    string billType;
    double amount;
    bool found = false;

    cout << "\n========== ADD PENDING PAYMENT ==========\n";

    cout << "Enter Account ID: ";
    cin >> accountID;

    // Verify that the account exists
    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountID == accountID)
        {
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount not found!\n";
        return;
    }

    // Clear input buffer before reading bill type with spaces
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter bill type (e.g., Electricity, Gas, Water): ";
    getline(cin, billType);

    cout << "Enter payment amount: Rs. ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "\nInvalid amount! Payment must be greater than zero.\n";
        return;
    }

    // Create a new payment node
    Payment* newPayment = new Payment;
    newPayment->paymentID = nextPaymentID;
    newPayment->accountID = accountID;
    newPayment->billType = billType;
    newPayment->amount = amount;
    newPayment->next = NULL;

    // Insert at the rear of the queue
    if (front == NULL)
    {
        front = newPayment;
        rear = newPayment;
    }
    else
    {
        rear->next = newPayment;
        rear = newPayment;
    }

    cout << "\nPending payment added successfully!\n";
    cout << "Payment ID: " << nextPaymentID << endl;

    nextPaymentID++;
}

// Function to display all pending payments in the queue
void displayPendingPayments(Payment* front)
{
    cout << "\n========== PENDING PAYMENTS ==========\n";

    if (front == NULL)
    {
        cout << "No pending payments found!\n";
        return;
    }

    Payment* temp = front;

    while (temp != NULL)
    {
        cout << "\nPayment ID: " << temp->paymentID;
        cout << "\nAccount ID: " << temp->accountID;
        cout << "\nBill Type: " << temp->billType;
        cout << "\nAmount: Rs. " << temp->amount;
        cout << "\n----------------------------------\n";

        temp = temp->next;
    }
}

// Function to process the next pending payment (Dequeue)
void processNextPayment(Payment*& front, Payment*& rear,
                        vector<Account>& accounts,
                        Transaction*& transactionHead,
                        int& nextTransactionID)
{
    cout << "\n========== PROCESS NEXT PAYMENT ==========\n";

    if (front == NULL)
    {
        cout << "No pending payments to process!\n";
        return;
    }

    int accountIndex = -1;

    // Find the account associated with the front payment
    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountID == front->accountID)
        {
            accountIndex = i;
            break;
        }
    }

    if (accountIndex == -1)
    {
        cout << "Account ID " << front->accountID << " not found!\n";
        return;
    }

    cout << "Next Payment ID: " << front->paymentID << endl;
    cout << "Account Holder: " << accounts[accountIndex].name << endl;
    cout << "Bill Type: " << front->billType << endl;
    cout << "Amount Due: Rs. " << front->amount << endl;
    cout << "Available Balance: Rs. " << accounts[accountIndex].balance << endl;

    // Check balance before processing
    if (accounts[accountIndex].balance < front->amount)
    {
        cout << "\nInsufficient balance! Payment remains in queue.\n";
        return;
    }

    // Deduct balance and record in transaction history
    accounts[accountIndex].balance -= front->amount;

    addTransaction(transactionHead, nextTransactionID,
                   "Bill Payment (" + front->billType + ")",
                   front->accountID, 0, front->amount);

    // Save to completed_payments.txt before dequeuing
    saveCompletedPayment(front);

    cout << "\nPayment processed successfully!\n";
    cout << "Remaining Balance: Rs. " << accounts[accountIndex].balance << endl;

    // Dequeue the processed node
    Payment* temp = front;
    front = front->next;

    // If the queue is now empty, reset rear
    if (front == NULL)
    {
        rear = NULL;
    }

    delete temp;
}

// Sub-menu for Payment Management (Queue operations)
void paymentManagementMenu(Payment*& front, Payment*& rear,
                           int& nextPaymentID,
                           vector<Account>& accounts,
                           Transaction*& transactionHead,
                           int& nextTransactionID)
{
    int subChoice;

    do
    {
        cout << "\n---------- PAYMENT MANAGEMENT ----------\n";
        cout << "1. Add Pending Payment\n";
        cout << "2. Display Pending Payments\n";
        cout << "3. Process Next Payment\n";
        cout << "4. Display Completed Payments\n";
        cout << "5. Back to Main Menu\n";
        cout << "\nEnter your choice: ";
        cin >> subChoice;

        switch (subChoice)
        {
            case 1:
                addPendingPayment(front, rear, nextPaymentID, accounts);
                break;

            case 2:
                displayPendingPayments(front);
                break;

            case 3:
                processNextPayment(front, rear, accounts,
                                   transactionHead, nextTransactionID);
                break;

            case 4:
                displayCompletedPayments();
                break;

            case 5:
                cout << "Returning to main menu...\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (subChoice != 5);
}

// ==================== UNDO STACK (LIFO) ====================

// Function to push a completed action onto the undo stack
void pushUndo(UndoNode*& top, string type, int accountID,
              int relatedAccountID, double amount)
{
    UndoNode* newNode = new UndoNode;
    newNode->type = type;
    newNode->accountID = accountID;
    newNode->relatedAccountID = relatedAccountID;
    newNode->amount = amount;
    newNode->next = top;
    top = newNode;
}

// Function to undo the last transaction (Pop from stack)
void undoLastTransaction(UndoNode*& top, vector<Account>& accounts)
{
    cout << "\n========== UNDO LAST TRANSACTION ==========\n";

    if (top == NULL)
    {
        cout << "Nothing to undo!\n";
        return;
    }

    UndoNode* temp = top;

    if (temp->type == "Deposit")
    {
        for (int i = 0; i < accounts.size(); i++)
        {
            if (accounts[i].accountID == temp->accountID)
            {
                if (accounts[i].balance < temp->amount)
                {
                    cout << "Cannot undo deposit: insufficient balance.\n";
                    return;
                }
                accounts[i].balance -= temp->amount;
                cout << "Undid Deposit of Rs. " << temp->amount
                     << " from Account " << temp->accountID << ".\n";
                cout << "Updated Balance: Rs. " << accounts[i].balance << endl;
                break;
            }
        }
    }
    else if (temp->type == "Withdrawal")
    {
        for (int i = 0; i < accounts.size(); i++)
        {
            if (accounts[i].accountID == temp->accountID)
            {
                accounts[i].balance += temp->amount;
                cout << "Undid Withdrawal of Rs. " << temp->amount
                     << " for Account " << temp->accountID << ".\n";
                cout << "Updated Balance: Rs. " << accounts[i].balance << endl;
                break;
            }
        }
    }
    else if (temp->type == "Transfer")
    {
        int senderIndex = -1, receiverIndex = -1;
        for (int i = 0; i < accounts.size(); i++)
        {
            if (accounts[i].accountID == temp->accountID) senderIndex = i;
            if (accounts[i].accountID == temp->relatedAccountID) receiverIndex = i;
        }

        if (senderIndex != -1 && receiverIndex != -1)
        {
            if (accounts[receiverIndex].balance < temp->amount)
            {
                cout << "Cannot undo transfer: receiver has insufficient balance.\n";
                return;
            }
            accounts[senderIndex].balance += temp->amount;
            accounts[receiverIndex].balance -= temp->amount;
            cout << "Undid Transfer of Rs. " << temp->amount
                 << " from " << temp->accountID
                 << " to " << temp->relatedAccountID << ".\n";
            cout << "Sender Balance: Rs. " << accounts[senderIndex].balance << endl;
            cout << "Receiver Balance: Rs. " << accounts[receiverIndex].balance << endl;
        }
    }

    // Pop the node and free memory
    top = top->next;
    delete temp;
}

// ==================== SEARCH & BALANCE ====================

// Function to search for an account by ID
void searchAccount(const vector<Account>& accounts)
{
    int searchID;
    bool found = false;

    cout << "\n========== SEARCH ACCOUNT ==========\n";

    cout << "Enter Account ID: ";
    cin >> searchID;

    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountID == searchID)
        {
            cout << "\nAccount Found!\n";
            cout << "Account ID: " << accounts[i].accountID << endl;
            cout << "Name: " << accounts[i].name << endl;
            cout << "Phone: " << accounts[i].phone << endl;
            cout << "Balance: Rs. " << accounts[i].balance << endl;

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount not found!\n";
    }
}

// Function to check account balance
void checkBalance(const vector<Account>& accounts)
{
    int accountID;
    bool found = false;

    cout << "\n========== CHECK BALANCE ==========\n";

    cout << "Enter Account ID: ";
    cin >> accountID;

    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountID == accountID)
        {
            found = true;

            cout << "\nAccount Found!\n";
            cout << "Account Holder: " << accounts[i].name << endl;
            cout << "Account ID: " << accounts[i].accountID << endl;
            cout << "Available Balance: Rs. " << accounts[i].balance << endl;

            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount not found!\n";
    }
}

// Function to login to an account using Account ID and PIN
void loginAccount(vector<Account>& accounts,
                  Transaction*& transactionHead,
                  int& nextTransactionID,
                  UndoNode*& undoTop)
{
    int accountID;
    string enteredPIN;
    int accountIndex = -1;

    cout << "\n========== LOGIN ==========\n";
    cout << "Enter Account ID: ";
    cin >> accountID;

    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountID == accountID)
        {
            accountIndex = i;
            break;
        }
    }

    if (accountIndex == -1)
    {
        cout << "\nAccount not found!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter PIN: ";
    getline(cin, enteredPIN);

    if (enteredPIN != accounts[accountIndex].pin)
    {
        cout << "\nIncorrect PIN! Access denied.\n";
        return;
    }

    cout << "\nLogin successful! Welcome, "
         << accounts[accountIndex].name << "!\n";

    int subChoice;
    do
    {
        cout << "\n---------- MY ACCOUNT ("
             << accounts[accountIndex].accountID << ") ----------\n";
        cout << "1. View Balance\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Logout\n";
        cout << "\nEnter your choice: ";
        cin >> subChoice;

        switch (subChoice)
        {
            case 1:
                cout << "\nAvailable Balance: Rs. "
                     << accounts[accountIndex].balance << endl;
                break;

            case 2:
            {
                double amount;
                cout << "Enter deposit amount: Rs. ";
                cin >> amount;
                if (amount <= 0)
                {
                    cout << "\nInvalid amount!\n";
                }
                else
                {
                    accounts[accountIndex].balance += amount;
                    addTransaction(transactionHead, nextTransactionID,
                                   "Deposit", accountID, 0, amount);
                    pushUndo(undoTop, "Deposit", accountID, 0, amount);
                    cout << "\nDeposit successful! New Balance: Rs. "
                         << accounts[accountIndex].balance << endl;
                }
                break;
            }

            case 3:
            {
                double amount;
                cout << "Enter withdrawal amount: Rs. ";
                cin >> amount;
                if (amount <= 0)
                {
                    cout << "\nInvalid amount!\n";
                }
                else if (amount > accounts[accountIndex].balance)
                {
                    cout << "\nInsufficient balance!\n";
                }
                else
                {
                    accounts[accountIndex].balance -= amount;
                    addTransaction(transactionHead, nextTransactionID,
                                   "Withdrawal", accountID, 0, amount);
                    pushUndo(undoTop, "Withdrawal", accountID, 0, amount);
                    cout << "\nWithdrawal successful! Remaining Balance: Rs. "
                         << accounts[accountIndex].balance << endl;
                }
                break;
            }

            case 4:
                cout << "\nLogged out successfully.\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (subChoice != 4);
}

// ==================== FINANCIAL OPERATIONS ====================

// Function to deposit money
void depositMoney(vector<Account>& accounts,
                  Transaction*& transactionHead,
                  int& nextTransactionID,
                  UndoNode*& undoTop)
{
    int accountID;
    double amount;
    bool found = false;

    cout << "\n========== DEPOSIT MONEY ==========\n";

    cout << "Enter Account ID: ";
    cin >> accountID;

    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountID == accountID)
        {
            found = true;

            cout << "Account Holder: " << accounts[i].name << endl;
            cout << "Current Balance: Rs. " << accounts[i].balance << endl;

            cout << "Enter deposit amount: Rs. ";
            cin >> amount;

            if (amount <= 0)
            {
                cout << "\nInvalid amount! Deposit must be greater than zero.\n";
                return;
            }

            // Update account balance
            accounts[i].balance += amount;

            // Record transaction
            addTransaction(transactionHead, nextTransactionID,
                           "Deposit", accountID, 0, amount);

            // Push to undo stack
            pushUndo(undoTop, "Deposit", accountID, 0, amount);

            cout << "\nDeposit successful!\n";
            cout << "New Balance: Rs. " << accounts[i].balance << endl;

            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount not found!\n";
    }
}

// Function to withdraw money
void withdrawMoney(vector<Account>& accounts,
                   Transaction*& transactionHead,
                   int& nextTransactionID,
                   UndoNode*& undoTop)
{
    int accountID;
    double amount;
    bool found = false;

    cout << "\n========== WITHDRAW MONEY ==========\n";

    cout << "Enter Account ID: ";
    cin >> accountID;

    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountID == accountID)
        {
            found = true;

            cout << "Account Holder: " << accounts[i].name << endl;
            cout << "Current Balance: Rs. " << accounts[i].balance << endl;

            cout << "Enter withdrawal amount: Rs. ";
            cin >> amount;

            if (amount <= 0)
            {
                cout << "\nInvalid amount! Enter an amount greater than zero.\n";
                return;
            }

            if (amount > accounts[i].balance)
            {
                cout << "\nInsufficient balance!\n";
                return;
            }

            // Deduct amount from account balance
            accounts[i].balance -= amount;

            // Record transaction
            addTransaction(transactionHead, nextTransactionID,
                           "Withdrawal", accountID, 0, amount);

            // Push to undo stack
            pushUndo(undoTop, "Withdrawal", accountID, 0, amount);

            cout << "\nWithdrawal successful!\n";
            cout << "Remaining Balance: Rs. " << accounts[i].balance << endl;

            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount not found!\n";
    }
}

// Function to transfer money between accounts
void transferMoney(vector<Account>& accounts,
                   Transaction*& transactionHead,
                   int& nextTransactionID,
                   UndoNode*& undoTop)
{
    int senderID, receiverID;
    int senderIndex = -1;
    int receiverIndex = -1;
    double amount;

    cout << "\n========== TRANSFER MONEY ==========\n";

    cout << "Enter Sender Account ID: ";
    cin >> senderID;

    cout << "Enter Receiver Account ID: ";
    cin >> receiverID;

    // Find both accounts
    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountID == senderID)
        {
            senderIndex = i;
        }

        if (accounts[i].accountID == receiverID)
        {
            receiverIndex = i;
        }
    }

    // Check whether sender exists
    if (senderIndex == -1)
    {
        cout << "\nSender account not found!\n";
        return;
    }

    // Check whether receiver exists
    if (receiverIndex == -1)
    {
        cout << "\nReceiver account not found!\n";
        return;
    }

    // Prevent transferring to the same account
    if (senderIndex == receiverIndex)
    {
        cout << "\nCannot transfer money to the same account!\n";
        return;
    }

    cout << "\nSender: " << accounts[senderIndex].name << endl;
    cout << "Receiver: " << accounts[receiverIndex].name << endl;
    cout << "Sender Balance: Rs. " << accounts[senderIndex].balance << endl;

    cout << "\nEnter transfer amount: Rs. ";
    cin >> amount;

    // Validate amount
    if (amount <= 0)
    {
        cout << "\nInvalid amount! Enter an amount greater than zero.\n";
        return;
    }

    // Check sufficient balance
    if (amount > accounts[senderIndex].balance)
    {
        cout << "\nInsufficient balance!\n";
        return;
    }

    // Perform transfer
    accounts[senderIndex].balance -= amount;
    accounts[receiverIndex].balance += amount;

    addTransaction(transactionHead, nextTransactionID,
                   "Transfer", senderID, receiverID, amount);

    // Push to undo stack
    pushUndo(undoTop, "Transfer", senderID, receiverID, amount);

    cout << "\nTransfer successful!\n";
    cout << "Sender's Remaining Balance: Rs. " << accounts[senderIndex].balance << endl;
    cout << "Receiver's New Balance: Rs. " << accounts[receiverIndex].balance << endl;
}

// ==================== MAIN FUNCTION ====================

int main()
{
    vector<Account> accounts;

    Transaction* transactionHead = NULL;
    Payment* front = NULL;
    Payment* rear = NULL;
    UndoNode* undoTop = NULL;

    int nextPaymentID = 1;
    int nextAccountID = 1001;
    int nextTransactionID = 1;
    int choice;

    // Load saved data on startup
    loadAccounts(accounts, nextAccountID);
    loadTransactions(transactionHead, nextTransactionID);
    loadPendingPayments(front, rear, nextPaymentID);

    do
    {
        cout << "\n====================================\n";
        cout << "       DIGITAL WALLET MANAGER\n";
        cout << "====================================\n";

        cout << "1. Create Account\n";
        cout << "2. Login\n";
        cout << "3. Check Balance\n";
        cout << "4. Deposit Money\n";
        cout << "5. Withdraw Money\n";
        cout << "6. Transfer Money\n";
        cout << "7. Payment Management\n";
        cout << "8. Transaction History\n";
        cout << "9. Display All Accounts\n";
        cout << "10. Search Account by ID\n";
        cout << "11. Undo Last Transaction\n";
        cout << "12. Sort Accounts\n";
        cout << "13. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                createAccount(accounts, nextAccountID);
                break;

            case 2:
                loginAccount(accounts, transactionHead, nextTransactionID, undoTop);
                break;

            case 3:
                checkBalance(accounts);
                break;

            case 4:
                depositMoney(accounts, transactionHead, nextTransactionID, undoTop);
                break;

            case 5:
                withdrawMoney(accounts, transactionHead, nextTransactionID, undoTop);
                break;

            case 6:
                transferMoney(accounts, transactionHead, nextTransactionID, undoTop);
                break;

            case 7:
                paymentManagementMenu(front, rear, nextPaymentID,
                                      accounts, transactionHead,
                                      nextTransactionID);
                break;

            case 8:
                displayTransactionHistory(transactionHead);
                break;

            case 9:
                displayAccounts(accounts);
                break;

            case 10:
                searchAccount(accounts);
                break;

            case 11:
                undoLastTransaction(undoTop, accounts);
                break;

            case 12:
                sortAndDisplayAccounts(accounts);
                break;

            case 13:
                saveAccounts(accounts);
                saveTransactions(transactionHead);
                savePendingPayments(front);
                cout << "Data saved. Thank you for using Digital Wallet Manager!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 13);

    return 0;
}