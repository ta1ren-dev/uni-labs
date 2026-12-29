#include "CStr.h"
#include <cstring>
#include <cstdlib>
#include <ctime>


CStr::CStr(){
    seedCheck();
    string = generateString(1 + rand()%20);
}
CStr::CStr(int length){
    string = generateString(length);
}
CStr::CStr(const char* str){
    string = new char[strlen(str) + 1];
    strcpy(string, str);
}
CStr::CStr(const CStr& other) : CStr(other.getString()){}
CStr::~CStr(){
    delete[] string;
}
int CStr::getLength() const{return std::strlen(string);}
const char* CStr::getString() const{return string;}
CStr& CStr::operator=(CStr other){
    char* temp = this->string;
    this->string = other.string;
    other.string = temp;
    return *this;
}
CStr& CStr::operator=(const char* str){
    if (string != nullptr) delete[] string;
    string = new char[strlen(str) + 1];
    strcpy(string, str);
    return *this;
}
bool CStr::operator>(const CStr& other) const{return std::strcmp(string, other.string) > 0;}
bool CStr::operator<(const CStr& other) const{return std::strcmp(string, other.string) < 0;}
bool CStr::operator>(const char* other) const{return std::strcmp(string, other) > 0;}
bool CStr::operator<(const char* other) const{return std::strcmp(string, other) < 0;}
CStr& CStr::operator+=(const CStr& other){
    char* temp = new char[this->getLength()+other.getLength()+1];
    strcat(strcpy(temp, this->string), other.string);
    if (this->string != nullptr) delete[] this->string;
    this->string = temp;
    return *this;
}
CStr& CStr::operator+=(const char* str){
    char* temp = new char[this->getLength()+strlen(str)+1];
    strcat(strcpy(temp, this->string), str);
    if (this->string != nullptr) delete[] this->string;
    this->string = temp;
    return *this;
}
CStr CStr::operator+(const CStr& other) const{
    CStr result(*this);
    result += other;
    return result;
}
CStr CStr::operator+(const char* str){
    CStr result(*this);
    result += str;
    return result;
}
char& CStr::operator[](int index){return string[index];}
const char& CStr::operator[](int index) const{return string[index];}
std::ostream& operator<<(std::ostream& os, const CStr& str){
    os << str.getString();
    return os;
}
std::istream& operator>>(std::istream& is, CStr& str){
    char buff[1024];
    is >> buff;
    str = buff;
    return is;
}
char* CStr::generateString(int length){
    if (length < 1) length = 1;
    seedCheck();
    char* string = new char[length + 1];
    for (int i=0;i<length;i++){
        *(string+i) = 'a' + rand() % 26;
    }
    *(string + length) = '\0';
    return string;
}
void CStr::seedCheck(){
    static bool isSeeded = false;
    if (!isSeeded){
        srand(time(0));
        isSeeded = true;
    }
}
