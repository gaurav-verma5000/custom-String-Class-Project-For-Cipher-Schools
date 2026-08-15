#ifndef MYSTRING_H
#define MYSTRING_H

#include <iostream>
#include <cstddef>
#include <stdexcept>

class MyString {
private:
    char* data;
    size_t length;

public:
    MyString();
    MyString(const char* str);
    MyString(const MyString& other);
    ~MyString();

    MyString& operator=(const MyString& other);

    MyString operator+(const MyString& other) const;
    bool operator==(const MyString& other) const;
    bool operator!=(const MyString& other) const;

    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    friend std::ostream& operator<<(std::ostream& out, const MyString& str);
    friend std::istream& operator>>(std::istream& in, MyString& str);

    size_t size() const;
    bool empty() const;
    void clear();
    const char* c_str() const;
};

#endif
