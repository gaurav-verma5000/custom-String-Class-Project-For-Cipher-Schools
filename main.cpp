// ============================================================
// main.cpp
// Custom String Class — Demonstration & Test Suite
// ============================================================
// This file exercises every feature of the MyString class
// and prints clearly labeled output so each capability is
// easy to follow during a project demonstration / viva.
// ============================================================

#include <iostream>
#include <stdexcept>
#include "MyString.h"

using std::cout;
using std::cin;
using std::endl;

// Helper — prints a section header
void printHeader(const char* title) {
    cout << "\n--------------------------------------------" << endl;
    cout << "  " << title << endl;
    cout << "--------------------------------------------" << endl;
}

int main() {

    cout << "========================================" << endl;
    cout << "       CUSTOM STRING CLASS PROJECT      " << endl;
    cout << "  Dynamic Memory & Operator Overloading " << endl;
    cout << "========================================" << endl;

    // ----------------------------------------------------------
    //  TEST 1 — Default Constructor
    // ----------------------------------------------------------
    printHeader("TEST 1: Default Constructor");

    MyString emptyStr;
    cout << "Empty string: \"" << emptyStr << "\"" << endl;
    cout << "Size:          " << emptyStr.size()  << endl;
    cout << "Is empty?      " << (emptyStr.empty() ? "Yes" : "No") << endl;

    // ----------------------------------------------------------
    //  TEST 2 — Parameterised Constructor (C-string)
    // ----------------------------------------------------------
    printHeader("TEST 2: Parameterised Constructor");

    MyString s1("Gaurav");
    MyString s2("Verma");

    cout << "String 1: " << s1 << "  (size = " << s1.size() << ")" << endl;
    cout << "String 2: " << s2 << "  (size = " << s2.size() << ")" << endl;

    // ----------------------------------------------------------
    //  TEST 3 — Concatenation ( + operator )
    // ----------------------------------------------------------
    printHeader("TEST 3: Concatenation (+)");

    MyString space(" ");
    MyString fullName = s1 + space + s2;

    cout << "s1 + \" \" + s2 = " << fullName << endl;

    // Also test: empty + non-empty
    MyString emptyConcat = emptyStr + s1;
    cout << "\"\" + s1     = " << emptyConcat << endl;

    // ----------------------------------------------------------
    //  TEST 4 — Equality ( == and != operators )
    // ----------------------------------------------------------
    printHeader("TEST 4: Equality (== , !=)");

    MyString hello1("Hello");
    MyString hello2("Hello");
    MyString world("World");

    cout << "\"Hello\" == \"Hello\" ? " << (hello1 == hello2 ? "Yes" : "No") << endl;
    cout << "\"Hello\" == \"World\" ? " << (hello1 == world  ? "Yes" : "No") << endl;
    cout << "\"Hello\" != \"World\" ? " << (hello1 != world  ? "Yes" : "No") << endl;

    // ----------------------------------------------------------
    //  TEST 5 — Indexing ( [] operator )
    // ----------------------------------------------------------
    printHeader("TEST 5: Indexing ([])");

    MyString name("Gaurav");

    cout << "name    = " << name     << endl;
    cout << "name[0] = " << name[0]  << endl;
    cout << "name[3] = " << name[3]  << endl;
    cout << "name[5] = " << name[5]  << endl;

    // ----------------------------------------------------------
    //  TEST 6 — Modification through []
    // ----------------------------------------------------------
    printHeader("TEST 6: Modification via []");

    cout << "Before: " << name << endl;

    name[0] = 'X';

    cout << "After name[0] = 'X':  " << name << endl;

    // ----------------------------------------------------------
    //  TEST 7 — Copy Constructor (Deep Copy)
    // ----------------------------------------------------------
    printHeader("TEST 7: Copy Constructor (Deep Copy)");

    MyString original("Gaurav");
    MyString copied(original);   // copy constructor is called

    cout << "Original: " << original << endl;
    cout << "Copied:   " << copied   << endl;

    // Prove they have DIFFERENT memory addresses
    cout << "\nMemory addresses (should differ):" << endl;
    cout << "  original.c_str() @ " << static_cast<const void*>(original.c_str()) << endl;
    cout << "  copied.c_str()   @ " << static_cast<const void*>(copied.c_str())   << endl;

    // Modify one — the other must NOT change
    copied[0] = 'Z';
    cout << "\nAfter modifying copied[0] = 'Z':" << endl;
    cout << "  Original: " << original << "  (unchanged)" << endl;
    cout << "  Copied:   " << copied   << "  (modified)"  << endl;

    // ----------------------------------------------------------
    //  TEST 8 — Assignment Operator (Deep Copy)
    // ----------------------------------------------------------
    printHeader("TEST 8: Assignment Operator (Deep Copy)");

    MyString a("Alpha");
    MyString b("Beta");

    cout << "Before assignment:" << endl;
    cout << "  a = " << a << endl;
    cout << "  b = " << b << endl;

    b = a;   // assignment operator is called

    cout << "\nAfter  b = a:" << endl;
    cout << "  a = " << a << endl;
    cout << "  b = " << b << endl;

    // Prove independent memory
    a[0] = 'Z';
    cout << "\nAfter modifying a[0] = 'Z':" << endl;
    cout << "  a = " << a << "  (modified)"  << endl;
    cout << "  b = " << b << "  (unchanged)" << endl;

    // ----------------------------------------------------------
    //  TEST 9 — Self-Assignment Safety
    // ----------------------------------------------------------
    printHeader("TEST 9: Self-Assignment (a = a)");

    MyString selfTest("SelfTest");
    cout << "Before: " << selfTest << endl;

    selfTest = selfTest;   // must not crash or corrupt

    cout << "After:  " << selfTest << "  (no crash — self-assignment safe)" << endl;

    // ----------------------------------------------------------
    //  TEST 10 — Chained Assignment  (a = b = c)
    // ----------------------------------------------------------
    printHeader("TEST 10: Chained Assignment (a = b = c)");

    MyString x, y, z("Chain");
    x = y = z;

    cout << "x = " << x << endl;
    cout << "y = " << y << endl;
    cout << "z = " << z << endl;

    // ----------------------------------------------------------
    //  TEST 11 — Exception Handling (out-of-range index)
    // ----------------------------------------------------------
    printHeader("TEST 11: Exception Handling (Invalid Index)");

    try {
        MyString test("Hello");
        cout << "Attempting test[100]..." << endl;
        char c = test[100];   // should throw
        cout << c << endl;    // should never reach here
    }
    catch (const std::out_of_range& e) {
        cout << "Caught exception: " << e.what() << endl;
    }

    // ----------------------------------------------------------
    //  TEST 12 — clear() and empty()
    // ----------------------------------------------------------
    printHeader("TEST 12: clear() and empty()");

    MyString toClear("ClearMe");
    cout << "Before clear: \"" << toClear << "\"  size=" << toClear.size()
         << "  empty=" << (toClear.empty() ? "Yes" : "No") << endl;

    toClear.clear();

    cout << "After  clear: \"" << toClear << "\"  size=" << toClear.size()
         << "  empty=" << (toClear.empty() ? "Yes" : "No") << endl;

    // ----------------------------------------------------------
    //  TEST 13 — c_str() accessor
    // ----------------------------------------------------------
    printHeader("TEST 13: c_str() Accessor");

    MyString cstrTest("CppProject");
    cout << "c_str() output: " << cstrTest.c_str() << endl;

    // ----------------------------------------------------------
    //  TEST 14 — Single-character string
    // ----------------------------------------------------------
    printHeader("TEST 14: Single-Character String");

    MyString singleChar("A");
    cout << "String: " << singleChar << "  size=" << singleChar.size() << endl;

    // ----------------------------------------------------------
    //  TEST 15 — Scope-based Destructor Test
    // ----------------------------------------------------------
    printHeader("TEST 15: Destructor (Scope Test)");

    cout << "Creating temporary MyString inside a block..." << endl;
    {
        MyString temp("Temporary");
        cout << "  Inside block: " << temp << endl;
    }   // temp is destroyed here — destructor runs
    cout << "  Block ended — destructor has released memory." << endl;

    // ----------------------------------------------------------
    //  TEST 16 — Stream Extraction ( >> operator )
    // ----------------------------------------------------------
    printHeader("TEST 16: Stream Extraction (>>)");

    MyString userInput;
    cout << "Enter a word: ";
    cin >> userInput;
    cout << "You entered:  " << userInput << "  (size = " << userInput.size() << ")" << endl;

    // ----------------------------------------------------------
    //  SUMMARY
    // ----------------------------------------------------------
    cout << "\n========================================" << endl;
    cout << "       ALL TESTS COMPLETED             " << endl;
    cout << "========================================" << endl;
    system("pause"); // Screen ko rokne ke liye
    return 0;
}
