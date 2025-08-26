#pragma once

#include <iostream>
#include <string>

class Item {
private:
    std::string name_;
    int price_;

public:
    Item(const std::string& name = "None", int price = 0) : name_(name), price_(price) {}

    void PrintInfo() const {
        std::cout << "[이름: " << name_ << ", 가격: " << price_ << "G]" << std::endl;
    }

    int GetPrice() const {
        return price_;
    }

    friend std::ostream& operator<<(std::ostream& os, const Item& item) {
        os << "[이름: " << item.name_ << ", 가격: " << item.price_ << "G]";
        return os;
    }

    bool operator<(const Item& other) const {
        return price_ < other.price_;
    }
};
