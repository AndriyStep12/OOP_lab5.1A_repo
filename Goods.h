#pragma once
#include <iostream>
#include <string>
#include <exception>
#include <stdexcept>

using namespace std;

class QuantityException {
private:
    string message;
public:
    QuantityException(string msg) : message(msg) {}
    string what() const { return message; }
};

class PriceException : public invalid_argument {
public:
    PriceException(const string& msg) : invalid_argument(msg) {}
};

class Goods {
private:
    double first;
    int second;

public:
    Goods();
    Goods(double f, int s) throw(PriceException, QuantityException*);
    Goods(const Goods& other);

    void setFirst(double f) throw(PriceException);
    void setSecond(int s) throw(QuantityException*);
    double getFirst() const;
    int getSecond() const;

    void Init(double f, int s) throw(PriceException, QuantityException*);
    void Read() throw(PriceException, QuantityException*);
    void Display() const;
    double cost() const;

    Goods& operator=(const Goods& other);
    operator std::string() const;

    Goods& operator++() throw(PriceException);
    Goods operator++(int) throw(QuantityException*);
    Goods& operator--() throw(PriceException);
    Goods operator--(int) throw(QuantityException*);

    friend std::istream& operator>>(std::istream& in, Goods& obj) throw(PriceException, QuantityException*, std::bad_exception);
    friend std::ostream& operator<<(std::ostream& out, const Goods& obj);
};

Goods makeGoods(double f, int s) throw(std::bad_exception, PriceException, QuantityException*);