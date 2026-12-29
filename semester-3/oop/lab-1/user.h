#pragma once
#include "circle.h"
#include <string>
class User{
    public:
        User();
        User(const std::string& name);
        ~User();
        void setName(const std::string& name);
        std::string getName() const;
        void moveCircleBy(Circle& c, float dx, float dy) const;
        void moveCircleTo(Circle& c, float dx, float dy) const;
    private:
        std::string name;
};