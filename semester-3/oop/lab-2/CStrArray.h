#pragma once
#include "CStr.h"
#include <iostream>

class CStrArray{
    public:
        CStrArray();
        CStrArray(int initialCapacity);
        CStrArray(const CStrArray& other);
        ~CStrArray();
        void sortByContent();
        void sortByLength();
        bool isSortedByContent() const;
        CStrArray& operator=(CStrArray other);
        CStrArray& operator+=(CStr& str);
        CStr* operator[](int index) const;
        friend std::ostream& operator<<(std::ostream& os, const CStrArray& arr);
    private:
        CStr** ptr;
        int capacity;
        int size;
};