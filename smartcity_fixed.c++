#include <iostream>
#include <string>
using namespace std;

// read a number from the user (and handle wrong input like letters)
double readNumber()
{
    double x;
    while (!(cin >> x))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Wrong input, enter a number: ";
    }
    return x;
}

class Account
{
private:
    int id;
    string name;
    int pin;
    double balance;

public:
    Account()
    {
        id = 0;
        name = "";
        pin = 0;
        balance = 0;
    }

    Account(int i, string n, int p, double b)
    {
        id = i;
        name = n;
        pin = p;
        balance = b;
    }

    int getId()
    {
        return id;
    }

    string getName()
    {
        return name;
    }

    double getBalance()
    {
        return balance;
    }

    bool checkPin(int p)
    {
        return p == pin;
    }

    void deposit(double amount)
    {
        balance = balance + amount;
    }

    bool withdraw(double amount)
    {
        if (amount > balance)
            return false;
        balance = balance - amount;
        return true;
    }

    void changePin(int newPin)
    {
        pin = newPin;
    }
};

class ATM
{
private:
    Account accounts[3];
    int count;

public:
    ATM()
    {
        accounts[0] = Account(1001, "Ahmed", 1234, 5000);
        accounts[1] = Account(1002, "Sara", 4321, 12000);
        accounts[2] = Account(1003, "Omar", 1111, 800);
        count = 3;
    }

    // returns the place of the account in the array, or -1 if not found
    int findAccount(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (accounts[i].getId() == id)
                return i;
        }
        return -1;
    }

    // ask for the pin, user has 3 tries
    bool login(Account &acc)
    {
        for (int tries = 1; tries <= 3; tries++)
        {
            cout << "Enter PIN: ";
            int p = (int)readNumber();
            if (acc.checkPin(p))
                return true;
            cout << "Wrong PIN. Tries left: " << 3 - tries << endl;
        }
        return false;
    }

    void showMenu()
    {
        cout << "\n----- ATM Menu -----" << endl;
        cout << "1. Check balance" << endl;
        cout << "2. Deposit" << endl;
        cout << "3. Withdraw" << endl;
        cout << "4. Change PIN" << endl;
        cout << "5. Exit" << endl;
        cout << "Choose: ";
    }

    void doDeposit(Account &acc)
    {
        cout << "Enter amount to deposit: ";
        double amount = readNumber();
        if (amount <= 0)
        {
            cout << "Amount must be more than 0." << endl;
            return;
        }
        acc.deposit(amount);
        cout << "Done. New balance: " << acc.getBalance() << endl;
    }

    void doWithdraw(Account &acc)
    {
        cout << "Enter amount to withdraw (multiples of 50): ";
        double amount = readNumber();
        if (amount <= 0)
        {
            cout << "Amount must be more than 0." << endl;
            return;
        }
        if ((int)amount % 50 != 0)
        {
            cout << "Amount must be a multiple of 50." << endl;
            return;
        }
        if (acc.withdraw(amount))
            cout << "Take your cash. New balance: " << acc.getBalance() << endl;
        else
            cout << "Not enough balance." << endl;
    }

    void doChangePin(Account &acc)
    {
        cout << "Enter old PIN: ";
        int oldPin = (int)readNumber();
        if (!acc.checkPin(oldPin))
        {
            cout << "Wrong PIN." << endl;
            return;
        }
        cout << "Enter new PIN (4 digits): ";
        int newPin = (int)readNumber();
        if (newPin < 1000 || newPin > 9999)
        {
            cout << "PIN must be 4 digits." << endl;
            return;
        }
        acc.changePin(newPin);
        cout << "PIN changed." << endl;
    }

    void userMenu(Account &acc)
    {
        int choice = 0;
        while (choice != 5)
        {
            showMenu();
            choice = (int)readNumber();

            if (choice == 1)
                cout << "Your balance: " << acc.getBalance() << endl;
            else if (choice == 2)
                doDeposit(acc);
            else if (choice == 3)
                doWithdraw(acc);
            else if (choice == 4)
                doChangePin(acc);
            else if (choice == 5)
                cout << "Goodbye " << acc.getName() << "!" << endl;
            else
                cout << "Invalid choice, try again." << endl;
        }
    }

    void start()
    {
        while (true)
        {
            cout << "\n===== Welcome to the ATM =====" << endl;
            cout << "Enter account number (0 to turn off): ";
            int id = (int)readNumber();

            if (id == 0)
            {
                cout << "ATM is off." << endl;
                break;
            }

            int index = findAccount(id);
            if (index == -1)
            {
                cout << "Account not found." << endl;
                continue;
            }

            if (login(accounts[index]))
            {
                cout << "Welcome " << accounts[index].getName() << endl;
                userMenu(accounts[index]);
            }
            else
            {
                cout << "Too many wrong tries. Card is blocked." << endl;
            }
        }
    }
};

int main()
{
    ATM atm;
    atm.start();
    return 0;
}