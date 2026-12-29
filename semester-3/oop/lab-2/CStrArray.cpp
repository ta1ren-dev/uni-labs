#include "CStrArray.h"

CStrArray::CStrArray(){
    ptr = nullptr;
    capacity = 0;
    size = 0;
}

CStrArray::CStrArray(int initialCapacity){
    ptr = nullptr;
    if (initialCapacity > 0) capacity = initialCapacity; else capacity = 0;
    size = 0;
    if (capacity > 0){
        ptr = new CStr*[capacity];
    for(int i=0; i<capacity; i++){
        ptr[i] = nullptr;
        }
    }
}

CStrArray::CStrArray(const CStrArray& other){
    ptr = nullptr;
    capacity = other.capacity;
    size = other.size;
    if (capacity > 0){
        ptr = new CStr*[capacity];
    for(int i=0; i<capacity; i++){
        ptr[i] = other.ptr[i];
        }
    }
}

CStrArray::~CStrArray(){
    delete[] ptr;
}

CStrArray& CStrArray::operator=(CStrArray other){
    CStr** tempPtr = this->ptr;
    this->ptr = other.ptr;
    other.ptr = tempPtr;
    
    int tempCap = this->capacity;
    this->capacity = other.capacity;
    other.capacity = tempCap;
    
    int tempSize = this->size;
    this->size = other.size;
    other.size = tempSize;
    
    return *this;
}

CStrArray& CStrArray::operator+=(CStr& str){
    if(size == capacity){
        int newCap;
        if (capacity == 0) newCap = 1;
        else newCap = capacity*2;
        CStr** newPtr = new CStr*[newCap];
        for(int i=0; i<newCap; i++){
            if(i < capacity) newPtr[i] = ptr[i];
            else newPtr[i] = nullptr;
        }
        delete[] ptr;
        ptr = newPtr;
        capacity = newCap;
    }
    ptr[size] = &str;
    size++;
    return *this;
}

CStr* CStrArray::operator[](int index) const{
    if(index >= 0 && index < size) return ptr[index];
    return nullptr;
}

void CStrArray::sortByContent(){
    for(int i=0; i<size-1; i++){
        for(int j=0; j<size-i-1; j++){
            if(*(ptr[j]) > *(ptr[j+1])){
                CStr* temp = ptr[j];
                ptr[j] = ptr[j+1];
                ptr[j+1] = temp;
            }
        }
    }
}

void CStrArray::sortByLength(){
    for(int i=0; i<size-1; i++){
        for(int j=0; j<size-i-1; j++){
            if(ptr[j]->getLength() > ptr[j+1]->getLength()){
                CStr* temp = ptr[j];
                ptr[j] = ptr[j+1];
                ptr[j+1] = temp;
            }
        }
    }
}

bool CStrArray::isSortedByContent() const{
    for(int i=0; i<size-1; i++){
        if(*(ptr[i]) > *(ptr[i+1])) return false;
    }
    return true;
}

std::ostream& operator<<(std::ostream& os, const CStrArray& arr){
    os << "[";
    for(int i=0; i<arr.size; i++){
        os << *(arr.ptr[i]);
        if(i < arr.size-1) os << ", ";
    }
    os << "]";
    return os;
}