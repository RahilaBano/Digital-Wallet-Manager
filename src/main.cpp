#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

// Account structure
struct Account
{
    int accountID;
    string name;
    string phone;
    double balance;
};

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
// Function to deposit money
void depositMoney(vector<Account>& accounts)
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

            accounts[i].balance += amount;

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
void withdrawMoney(vector<Account>& accounts)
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
            cout << "Current Balance: Rs. "
                 << accounts[i].balance << endl;

            cout << "Enter withdrawal amount: Rs. ";
            cin >> amount;

            if (amount <= 0)
            {
                cout << "\nInvalid amount! "
                     << "Enter an amount greater than zero.\n";
                return;
            }

            if (amount > accounts[i].balance)
            {
                cout << "\nInsufficient balance!\n";
                return;
            }

            accounts[i].balance -= amount;

            cout << "\nWithdrawal successful!\n";
            cout << "Remaining Balance: Rs. "
                 << accounts[i].balance << endl;

            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount not found!\n";
    }
}

 // Function to transfer money between accounts
void transferMoney(vector<Account>& accounts)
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

    cout << "Sender Balance: Rs. "
         << accounts[senderIndex].balance << endl;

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

    cout << "\nTransfer successful!\n";

    cout << "Sender's Remaining Balance: Rs. "
         << accounts[senderIndex].balance << endl;

    cout << "Receiver's New Balance: Rs. "
         << accounts[receiverIndex].balance << endl;
}





int main()
{
    vector<Account> accounts;

    int nextAccountID = 1001;
    int choice;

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
        cout << "11. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                createAccount(accounts, nextAccountID);
                break;

            case 2:
                cout << "Login feature coming soon.\n";
                break;

            case 3:
                cout << "Check Balance feature coming soon.\n";
                break;

            case 4:
               depositMoney(accounts);
               break;

             case 5:
               withdrawMoney(accounts);
               break;
             case 6:
    transferMoney(accounts);
    break;

            case 7:
                cout << "Payment Management coming soon.\n";
                break;

            case 8:
                cout << "Transaction History coming soon.\n";
                break;

            case 9:
    displayAccounts(accounts);
    break;

 case 10:
    searchAccount(accounts);
    break;

case 11:
    cout << "Thank you for using Digital Wallet Manager!\n";
    break;

default:
    cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 11);

    return 0;
}

