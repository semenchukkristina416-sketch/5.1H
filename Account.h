#pragma once
#include "Money.h"

class Account : public Money {
private:
    string surname;
    string accNumber;
    double interestRate;

public:
    Account();
    Account(string s, string n, double r, double startSum);
    Account(const string& str); 
    Account(const Account& other);

    void setSurname(string newS);
    string getSurname() const { return surname; }

    void withdraw(double amount);
    void deposit(double amount);
    void applyInterest();

    double convertToUSD(double rate) const;
    double convertToEUR(double rate) const;
    string getSumInWords() const;

    Account& operator=(const Account& other);
    operator string() const;

    friend ostream& operator<<(ostream& os, const Account& a);
    friend istream& operator>>(istream& is, Account& a);
};

class AccountPrivate : private Money {
private:
    string surname;
public:
    AccountPrivate(string s, double startSum);
    void addMoney(double amount);
    string getBalanceInfo() const;
};
