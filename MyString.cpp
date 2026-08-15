#include "MyString.h"
#include <cstring>
#include <stdexcept>

MyString::MyString() {
    length = 0;
    data = new char[1];
    data[0] = '\0';
}

MyString::MyString(const char* str) {
    if (str == nullptr) {
        length = 0;
        data = new char[1];
        data[0] = '\0';
    } else {
        length = std::strlen(str);
        data = new char[length + 1];
        std::strcpy(data, str);
    }
}

MyString::MyString(const MyString& other) {
    length = other.length;
    data = new char[length + 1];
    std::strcpy(data, other.data);
}

MyString::~MyString() {
    delete[] data;
}

MyString& MyString::operator=(const MyString& other) {
    if (this == &other) {
        return *this;
    }
    delete[] data;
    length = other.length;
    data = new char[length + 1];
    std::strcpy(data, other.data);
    return *this;
}

MyString MyString::operator+(const MyString& other) const {
    MyString result;
    delete[] result.data;
    result.length = length + other.length;
    result.data = new char[result.length + 1];
    std::strcpy(result.data, data);
    std::strcat(result.data, other.data);
    return result;
}

bool MyString::operator==(const MyString& other) const {
    if (length != other.length) {
        return false;
    }
    return std::strcmp(data, other.data) == 0;
}

bool MyString::operator!=(const MyString& other) const {
    return !(*this == other);
}

char& MyString::operator[](size_t index) {
    if (index >= length) {
        throw std::out_of_range("MyString::operator[] — Index out of range");
    }
    return data[index];
}

const char& MyString::operator[](size_t index) const {
    if (index >= length) {
        throw std::out_of_range("MyString::operator[] — Index out of range");
    }
    return data[index];
}

std::ostream& operator<<(std::ostream& out, const MyString& str) {
    out << str.data;
    return out;
}

std::istream& operator>>(std::istream& in, MyString& str) {
    const size_t BUFFER_SIZE = 1024;
    char buffer[BUFFER_SIZE];
    in >> buffer;
    delete[] str.data;
    str.length = std::strlen(buffer);
    str.data = new char[str.length + 1];
    std::strcpy(str.data, buffer);
    return in;
}

size_t MyString::size() const {
    return length;
}

bool MyString::empty() const {
    return (length == 0);
}

void MyString::clear() {
    delete[] data;
    length = 0;
    data = new char[1];
    data[0] = '\0';
}

const char* MyString::c_str() const {
    return data;
}
