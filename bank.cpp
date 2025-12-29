#include <iostream>
using namespace std;
class Account
{
private:
    int accountNumber, balance, wamount, damount; // w for withdrew and d for deposite

public:
    Account(int accountNumber, int balance)
    {
        this->accountNumber = accountNumber;
        this->balance = balance;
    }
    void setAccountnumber(int accountNumber)
    {
        this->accountNumber = accountNumber;
    }
    void setbalance(int balance)
    {
        this->balance = balance;
    }
    int getaccountNumber()
    {
        return accountNumber;
    }
    int getBalance()
    {
        return balance;
    }
    void deposit()
    {
        cout << "Enter the amount you want to deposite in account : " << endl;
        cin >> damount;
        cout << "The new balance before deposite : " << balance << endl;
        balance = balance + damount;
        cout << "The new balance after deposite : " << balance << endl;
    }
    void withdraw()
    {
        if (balance == 0 || balance >= wamount)
        {
            cout << "Your balance is 0 or your balnce is lower than withdrew amount" << endl;
            cout << "Plz check you balance" << endl;
        }
        else
        {

            cout << "Enter the amount you want to withdrew from account : " << endl;
            cin >> wamount;
            cout << "The new balance before withdrew : " << balance << endl;
            balance = balance - wamount;
            cout << "The new balance after withdrew : " << balance << endl;
        }
    }
    virtual int calculateInterest() = 0;
    virtual void displayAccount()
    {
        cout << "Account number : " << accountNumber << endl;
        cout << "Balance : " << balance << endl;
    }
};
class SavingAccount : public Account
{
private:
    int time = 1, intrestRate = 4;

public:
    SavingAccount(int accountNumber, int balance) : Account(accountNumber, balance) {}
    int calculateInterest()
    {
        return (getBalance() * intrestRate * time) / 100;
    }
    void displayAccount()
    {
        Account::displayAccount();
        cout << "Intrest : " << calculateInterest() << endl;
    }
};
class CurrentAccount : public Account
{
private:
    int time = 1, intrestRate = 2;

public:
    CurrentAccount(int accountNumber, int balance) : Account(accountNumber, balance) {}
    int calculateInterest()
    {
        return (getBalance() * intrestRate * time) / 100;
    }
    void displayAccount()
    {
        Account::displayAccount();
        cout << "Intrest value  : " << calculateInterest() << endl;
    }
};
class FixedDepositAccount : public Account
{
private:
    int time = 1, intrestRate = 6;

public:
    FixedDepositAccount(int accountNumber, int balance) : Account(accountNumber, balance) {}
    int calculateInterest()
    {

        return (getBalance() * intrestRate * time) / 100;
    }
    void displayAccount()
    {
        Account::displayAccount();
        cout << "Intrest : " << calculateInterest() << endl;
    }
};

int main()
{
    int accountNumber, balance, accountchoice; // w for withdrew and d for deposite

    cout << "Enter account number : " << endl;
    cin >> accountNumber;
    cout << "Enter balance : " << endl;
    cin >> balance;

    SavingAccount saving(accountNumber, balance);
    CurrentAccount current(accountNumber, balance);
    FixedDepositAccount fix(accountNumber, balance);
    Account *arr[3];
    arr[0] = &saving;
    arr[1] = &current;
    arr[2] = &fix;

    arr[0]->calculateInterest();
    arr[1]->calculateInterest();
    arr[2]->calculateInterest();
    cout << "What is you account type :" << endl
         << "1. Saving account" << endl
         << "2. Current account" << endl
         << "3. Fix deposite account " << endl;
    cin >> accountchoice;
    if (accountchoice == 1)
    {
        arr[0]->displayAccount();
    }
    if (accountchoice == 2)
    {
        arr[1]->displayAccount();
    }
    if (accountchoice == 3)
    {
        arr[2]->displayAccount();
    }

    return 0;
}