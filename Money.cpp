#include "Money.h"
#include <cmath>
#include <iomanip>
#include <sstream>

Money::Money() { fromDouble(0); }

Money::Money(double sum) { fromDouble(sum); }

Money::Money(const string& str) {
    try {
        double sum = stod(str);
        fromDouble(sum);
    }
    catch (const invalid_argument&) {
        throw invalid_argument("Помилка: Неможливо перетворити рядок у число (Money).");
    }
    catch (const out_of_range&) {
        throw out_of_range("Помилка: Число занадто велике (Money).");
    }
}

Money::Money(const Money& other) { *this = other; }

void Money::fromDouble(double sum) {
    if (sum < 0) sum = 0;
    long totalCents = round(sum * 100);

    b500 = totalCents / 50000; totalCents %= 50000;
    b200 = totalCents / 20000; totalCents %= 20000;
    b100 = totalCents / 10000; totalCents %= 10000;
    b50 = totalCents / 5000;  totalCents %= 5000;
    b20 = totalCents / 2000;  totalCents %= 2000;
    b10 = totalCents / 1000;  totalCents %= 1000;
    b5 = totalCents / 500;   totalCents %= 500;
    b2 = totalCents / 200;   totalCents %= 200;
    b1 = totalCents / 100;   totalCents %= 100;
    c50 = totalCents / 50;    totalCents %= 50;
    c25 = totalCents / 25;    totalCents %= 25;
    c10 = totalCents / 10;    totalCents %= 10;
    c5 = totalCents / 5;     totalCents %= 5;
    c2 = totalCents / 2;     totalCents %= 2;
    c1 = totalCents;
}

double Money::toDouble() const {
    return b500 * 500 + b200 * 200 + b100 * 100 + b50 * 50 + b20 * 20 + b10 * 10 + b5 * 5 + b2 * 2 + b1 * 1 +
        c50 * 0.5 + c25 * 0.25 + c10 * 0.1 + c5 * 0.05 + c2 * 0.02 + c1 * 0.01;
}

Money& Money::operator=(const Money& other) {
    if (this != &other) fromDouble(other.toDouble());
    return *this;
}

Money Money::operator+(const Money& other) const { return Money(toDouble() + other.toDouble()); }
Money Money::operator-(const Money& other) const { return Money(toDouble() - other.toDouble()); }

Money Money::operator/(double factor) const {
    if (factor == 0) throw invalid_argument("Помилка: Ділення на нуль!");
    return Money(toDouble() / factor);
}
double Money::operator/(const Money& other) const {
    if (other.toDouble() == 0) throw invalid_argument("Помилка: Ділення на суму, що дорівнює нулю!");
    return toDouble() / other.toDouble();
}

Money Money::operator*(double factor) const { return Money(toDouble() * factor); }

bool Money::operator==(const Money& other) const { return toDouble() == other.toDouble(); }
bool Money::operator!=(const Money& other) const { return !(*this == other); }
bool Money::operator>(const Money& other) const { return toDouble() > other.toDouble(); }
bool Money::operator<(const Money& other) const { return toDouble() < other.toDouble(); }

Money& Money::operator++() { fromDouble(toDouble() + 0.01); return *this; }
Money Money::operator++(int) { Money temp = *this; ++(*this); return temp; }
Money& Money::operator--() { fromDouble(toDouble() - 0.01); return *this; }
Money Money::operator--(int) { Money temp = *this; --(*this); return temp; }

Money::operator string() const {
    stringstream ss;
    ss << fixed << setprecision(2) << toDouble();
    string s = ss.str();
    size_t dotPos = s.find('.');
    if (dotPos != string::npos) s[dotPos] = ',';
    return s;
}

ostream& operator<<(ostream& os, const Money& m) { return os << (string)m; }
istream& operator>>(istream& is, Money& m) {
    double sum;
    cout << "Введіть суму: ";
    is >> sum;
    m.fromDouble(sum);
    return is;
}