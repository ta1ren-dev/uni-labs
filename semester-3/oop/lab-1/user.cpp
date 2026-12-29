#include "user.h"

User::User() : name("Пользователь"){}

User::User(const std::string& name) : name(name) {}

User::~User() {}

void User::setName(const std::string& name){
    this->name = name;
}

std::string User::getName() const{
    return name;
}

void User::moveCircleBy(Circle& c, float dx, float dy) const{
    c.moveBy(dx, dy);
}

void User::moveCircleTo(Circle& c, float dx, float dy) const{
    c.moveTo(dx, dy);
}

