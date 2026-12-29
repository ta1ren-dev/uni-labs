#pragma once
#include <iostream>

class CStr {
    public:
        CStr();
        CStr(int length);
        CStr(const char* str);
        CStr(const CStr& other);
        ~CStr();
        int getLength() const;
        const char* getString() const;
        CStr& operator=(CStr other);
        CStr& operator=(const char* str);
        bool operator>(const CStr& other) const;
        bool operator<(const CStr& other) const;
        bool operator>(const char* other) const;
        bool operator<(const char* other) const;
        CStr& operator+=(const CStr& other);
        CStr& operator+=(const char* str);
        CStr operator+(const CStr& other) const;
        CStr operator+(const char* str);
        char& operator[](int index);
        const char& operator[](int index) const;
        friend std::ostream& operator<<(std::ostream& os, const CStr& str);
        friend std::istream& operator>>(std::istream& is, CStr& str);   
    private:
        static char* generateString(int length);
        static void seedCheck();
        char* string;
        
};