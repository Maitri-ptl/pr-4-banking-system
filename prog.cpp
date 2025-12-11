#include <iostream>

using namespace std;

class BankAccount
{
protected:
    string accountNumber;
    string accountHolderName;
    double balance;

public:
    BankAccount(string accNo, string name, double bal)
    {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
    }

    void deposit(double amount)
    {
        balance += amount;
        cout << "Amount Deposited." << endl;
    }

    virtual void withdraw(double amount)
    {
        if (amount <= balance)
        {
            balance -= amount;
            cout << "Amount Withdrawn." << endl;
        }
        else
        {
            cout << "Insufficient Balance!" << endl;
        }
    }

    double getBalance()
    {
        return balance;
    }

    virtual void getAccountInfo()
    {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Holder Name: " << accountHolderName << endl;
        cout << "Balance: " << balance << endl;
    }

    virtual double calculateInterest()
    {
        return 0;
    }
};

class SavingsAccount : public BankAccount
{
    double interestRate;

public:
    SavingsAccount(string accNo, string name, double bal, double rate) : BankAccount(accNo, name, bal)
    {
        interestRate = rate;
    }

    double calculateInterest() override
    {
        return balance * interestRate / 100;
    }
};

class CheckingAccount : public BankAccount
{
    double overdraftLimit;

public:
    CheckingAccount(string accNo, string name, double bal, double limit) : BankAccount(accNo, name, bal)
    {
        overdraftLimit = limit;
    }

    void withdraw(double amount) override
    {
        if (amount <= balance + overdraftLimit)
        {
            balance -= amount;
            cout << "Amount Withdrawn (Overdraft Applied if Needed)." << endl;
        }
        else
        {
            cout << "Overdraft Limit Exceeded!" << endl;
        }
    }

    double calculateInterest() override
    {
        return 0;
    }
};

class FixedDepositAccount : public BankAccount
{
    int term;

public:
    FixedDepositAccount(string accNo, string name, double bal, int t) : BankAccount(accNo, name, bal)
    {
        term = t;
    }

    double calculateInterest() override
    {
        double rate = 7;
        return (balance * rate * term) / (12 * 100);
    }
};

int main()
{
    string accNo, name;
    double balance;

    cout << "Enter Account Number: ";
    cin >> accNo;

    cout << "Enter Account Holder Name: ";
    cin >> name;

    cout << "Enter Opening Balance: ";
    cin >> balance;

    cout << endl
         << "Select Account Type:" << endl;
    cout << "1. Savings Account" << endl;
    cout << "2. Checking Account" << endl;
    cout << "3. Fixed Deposit Account" << endl;
    cout << "Enter Choice: ";

    int choice;
    cin >> choice;

    BankAccount *account = nullptr;

    switch (choice)
    {
    case 1:
    {
        double rate;
        cout << "Enter Interest Rate (%): ";
        cin >> rate;
        account = new SavingsAccount(accNo, name, balance, rate);
        break;
    }
    case 2:
    {
        double limit;
        cout << "Enter Overdraft Limit: ";
        cin >> limit;
        account = new CheckingAccount(accNo, name, balance, limit);
        break;
    }
    case 3:
    {
        int term;
        cout << "Enter Term (in months): ";
        cin >> term;
        account = new FixedDepositAccount(accNo, name, balance, term);
        break;
    }
    default:
        cout << "Invalid Account Type!" << endl;
        return 0;
    }

    int option;
    double amount;

    do
    {
        cout << endl << "..... MENU ....." << endl;
        cout << "1. Deposit" << endl;
        cout << "2. Withdraw" << endl;
        cout << "3. Show Account Info" << endl;
        cout << "4. Calculate Interest" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter option: ";
        cin >> option;

        switch (option)
        {
        case 1:
            cout << "Enter amount to deposit: ";
            cin >> amount;
            account->deposit(amount);
            break;

        case 2:
            cout << "Enter amount to withdraw: ";
            cin >> amount;
            account->withdraw(amount);
            break;

        case 3:
            cout << endl << "... Account Info ..." << endl;
            account->getAccountInfo();
            break;

        case 4:
            cout << "Interest: " << account->calculateInterest() << endl;
            break;

        case 5:
            cout << "Thank you!" << endl;
            break;

        default:
            cout << "Invalid Option!" << endl;
        }

    } while (option != 5);

    return 0;
}
