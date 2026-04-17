#include <iostream>
#include "Goods.h"

using namespace std;


int main() {
    cout << "--- Lab Work 5.1 | Variant 25 ---" << endl;

    cout << "\n[Test 1] Attempting to set negative price (Pass by Reference):" << endl;
    try {
        Goods g1;
        g1.setFirst(-50.5);
    }
    catch (const PriceException& e) {
        cerr << "Caught PriceException by reference: " << e.what() << endl;
    }

    cout << "\n[Test 2] Attempting to set zero quantity (Pass by Pointer):" << endl;
    try {
        Goods g2(100.0, 5);
        g2.setSecond(0);
    }
    catch (QuantityException* e) {
        cerr << "Caught QuantityException by pointer: " << e->what() << endl;
        delete e;
    }

    cout << "\n[Test 3] Demonstrating bad_exception via makeGoods (Pass by Value):" << endl;
    try {
        Goods g3 = makeGoods(0, 0);
    }
    catch (bad_exception e) {
        cerr << "Caught standard bad_exception by value: " << e.what() << endl;
    }

    cout << "\n[Test 4] Decrement operator throwing an exception:" << endl;
    try {
        Goods g4(1.5, 2);
        cout << "Initial state: " << g4 << endl;
        --g4;
        cout << "After first --obj: " << g4 << endl;
        --g4;
    }
    catch (const exception& e) {
        cerr << "Caught via base exception: " << e.what() << endl;
    }

    cout << "\nProgram successfully finished." << endl;
    return 0;
}