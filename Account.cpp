#include "Account.h"
#include <sstream>
#include <cmath>

Account::Account() : Money(), surname("Невідомо"), accNumber("000"), interestRate(0) {}

Account::Account(string s, string n, double r, double startSum)
    : Money(startSum), surname(s), accNumber(n), interestRate(r) {
}

Account::Account(const string& str) : Money() {
    stringstream ss(str);
    string s, n;
    double r, startSum;

    if (ss >> s >> n >> r >> startSum) {
        surname = s;
        accNumber = n;
        interestRate = r;
        fromDouble(startSum);
    }
    else {
        throw invalid_argument("Помилка: Невірний формат рядка для ініціалізації Account!");
    }
}

Account::Account(const Account& other) : Money(other) { *this = other; }

Account& Account::operator=(const Account& other) {
    if (this != &other) {
        Money::operator=(other);
        surname = other.surname;
        accNumber = other.accNumber;
        interestRate = other.interestRate;
    }
    return *this;
}

void Account::setSurname(string newS) {
    if (newS.empty()) throw invalid_argument("Помилка: Прізвище не може бути порожнім!");
    surname = newS;
}

void Account::withdraw(double amount) {
    if (amount < 0) throw invalid_argument("Помилка: Сума зняття не може бути від'ємною!");
    double current = toDouble();
    if (amount > current) {
        throw logic_error("Помилка: Недостатньо коштів на рахунку!");
    }
    fromDouble(current - amount);
}

void Account::deposit(double amount) {
    if (amount < 0) throw invalid_argument("Помилка: Сума поповнення не може бути від'ємною!");
    fromDouble(toDouble() + amount);
}

void Account::applyInterest() {
    double current = toDouble();
    fromDouble(current + (current * interestRate / 100.0));
}

double Account::convertToUSD(double rate) const {
    if (rate <= 0) throw invalid_argument("Помилка: Курс валют має бути більше нуля!");
    return toDouble() / rate;
}

double Account::convertToEUR(double rate) const {
    if (rate <= 0) throw invalid_argument("Помилка: Курс валют має бути більше нуля!");
    return toDouble() / rate;
}

string Account::getSumInWords() const {
    double s = toDouble();
    long grivnas = static_cast<long>(s);
    int kopeks = round((s - grivnas) * 100);
    return to_string(grivnas) + " грн. " + to_string(kopeks) + " коп.";
}

Account::operator string() const {
    stringstream ss;
    ss << "Власник: " << surname << " | Рахунок: " << accNumber
        << " | Відсоток: " << interestRate << "% | Баланс: " << Money::operator string() << " грн.";
    return ss.str();
}

ostream& operator<<(ostream& os, const Account& a) { return os << (string)a; }

istream& operator>>(istream& is, Account& a) {
    double startSum;
    cout << "Прізвище: "; is >> a.surname;
    cout << "Рахунок: "; is >> a.accNumber;
    cout << "Відсоток: "; is >> a.interestRate;
    cout << "Початкова сума: "; is >> startSum;
    a.fromDouble(startSum);
    return is;
}

AccountPrivate::AccountPrivate(string s, double startSum) : Money(startSum), surname(s) {}

void AccountPrivate::addMoney(double amount) {
    fromDouble(toDouble() + amount);
}

string AccountPrivate::getBalanceInfo() const {
    return "Власник: " + surname + " | Закритий баланс: " + Money::operator string();
}
