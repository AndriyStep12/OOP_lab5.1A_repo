#include "Goods.h"
#include <sstream>

using namespace std;

Goods::Goods() : first(1.0), second(1) {}

Goods::Goods(double f, int s) throw(PriceException, QuantityException*) {
    Init(f, s);
}

Goods::Goods(const Goods& other) : first(other.first), second(other.second) {}

void Goods::setFirst(double f) throw(PriceException) {
    if (f <= 0) {
        throw PriceException("Error: Price (first) must be greater than 0!");
    }
    first = f;
}

void Goods::setSecond(int s) throw(QuantityException*) {
    if (s <= 0) {
        throw new QuantityException("Error: Quantity (second) must be greater than 0!");
    }
    second = s;
}

double Goods::getFirst() const { return first; }
int Goods::getSecond() const { return second; }

void Goods::Init(double f, int s) throw(PriceException, QuantityException*) {
    setFirst(f);
    setSecond(s);
}

void Goods::Read() throw(PriceException, QuantityException*) {
    double f;
    int s;
    cout << "Enter goods price: ";
    cin >> f;
    cout << "Enter goods quantity: ";
    cin >> s;
    Init(f, s);
}

void Goods::Display() const {
    cout << "Goods -> Price: " << first << ", Quantity: " << second << endl;
}

double Goods::cost() const {
    return first * second;
}

Goods& Goods::operator=(const Goods& other) {
    if (this != &other) {
        first = other.first;
        second = other.second;
    }
    return *this;
}

Goods::operator string() const {
    stringstream ss;
    ss << "Price: " << first << ", Quantity: " << second << ", Cost: " << cost();
    return ss.str();
}

Goods& Goods::operator++() throw(PriceException) {
    setFirst(first + 1.0);
    return *this;
}

Goods Goods::operator++(int) throw(QuantityException*) {
    Goods temp = *this;
    setSecond(second + 1);
    return temp;
}

Goods& Goods::operator--() throw(PriceException) {
    setFirst(first - 1.0);
    return *this;
}

Goods Goods::operator--(int) throw(QuantityException*) {
    Goods temp = *this;
    setSecond(second - 1);
    return temp;
}

istream& operator>>(istream& in, Goods& obj) throw(PriceException, QuantityException*, bad_exception) {
    double f;
    int s;
    in >> f >> s;
    if (f == -999) {
        throw bad_exception();
    }
    obj.Init(f, s);
    return in;
}

ostream& operator<<(ostream& out, const Goods& obj) {
    out << string(obj);
    return out;
}

Goods makeGoods(double f, int s) throw(bad_exception, PriceException, QuantityException*) {
    if (f == 0 && s == 0) {
        throw bad_exception();
    }
    return Goods(f, s);
}