
#include <iostream>
using namespace std;

int main()
{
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
        cout << "9. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Create Account selected.\n";
                break;

            case 2:
                cout << "Login selected.\n";
                break;

            case 3:
                cout << "Check Balance selected.\n";
                break;

            case 4:
                cout << "Deposit Money selected.\n";
                break;

            case 5:
                cout << "Withdraw Money selected.\n";
                break;

            case 6:
                cout << "Transfer Money selected.\n";
                break;

            case 7:
                cout << "Payment Management selected.\n";
                break;

            case 8:
                cout << "Transaction History selected.\n";
                break;

            case 9:
                cout << "Thank you for using Digital Wallet Manager!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 9);

    return 0;
}

