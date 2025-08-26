#pragma once

#include <iostream>
#include <algorithm>
#include <stdexcept>

#include "Item.h"

template <typename T>
class Inventory {
private:
    T* pItems_;
    int capacity_;
    int size_;

public:
    Inventory(int capacity = 10) {
        capacity_ = (capacity > 0) ? capacity : 1;
        pItems_ = new T[capacity_];
        size_ = 0;
    }

    ~Inventory() {
        delete[] pItems_;
        pItems_ = nullptr;
    }

    Inventory(const Inventory<T>& other) {
        capacity_ = other.capacity_;
        size_ = other.size_;
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) {
            pItems_[i] = other.pItems_[i];
        }
        std::cout << "인벤토리 복사 완료 (복사 생성자 호출)" << std::endl;
    }

    Inventory<T>& operator=(const Inventory<T>& other) {
        if (this == &other) {
            return *this;
        }

        delete[] pItems_;

        capacity_ = other.capacity_;
        size_ = other.size_;
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) {
            pItems_[i] = other.pItems_[i];
        }
        std::cout << "인벤토리 대입 완료 (대입 연산자 호출)" << std::endl;
        return *this;
    }

    void Assign(const Inventory<T>& other) {
        *this = other;
    }

    void AddItem(const T& item) {
        if (size_ >= capacity_) {
            std::cout << "인벤토리가 꽉 차서 확장합니다. (현재 용량: " << capacity_ << ")" << std::endl;
            Resize(capacity_ * 2);
        }
        pItems_[size_] = item;
        size_++;
    }

    void RemoveLastItem() {
        if (size_ > 0) {
            size_--;
        }
        else {
            std::cout << "인벤토리가 비어있습니다." << std::endl;
        }
    }

    void Resize(int newCapacity) {
        if (newCapacity <= 0) {
            std::cout << "용량은 1 이상이어야 합니다." << std::endl;
            return;
        }

        if (newCapacity == capacity_) return;

        T* pNewItems = new T[newCapacity];
        int itemsToCopy = (size_ < newCapacity) ? size_ : newCapacity;

        for (int i = 0; i < itemsToCopy; ++i) {
            pNewItems[i] = pItems_[i];
        }

        delete[] pItems_;
        pItems_ = pNewItems;
        capacity_ = newCapacity;
        size_ = itemsToCopy;
        std::cout << "인벤토리 크기가 " << newCapacity << "으로 변경되었습니다." << std::endl;
    }

    void SortItems() {
        if (size_ > 1) {
            std::sort(pItems_, pItems_ + size_);
            std::cout << "아이템을 가격순으로 정렬했습니다." << std::endl;
        }
    }

    int GetSize() const { return size_; }
    int GetCapacity() const { return capacity_; }

    void PrintAllItems() const {
        std::cout << "--- 인벤토리 아이템 목록 (용량: " << GetCapacity() << ", 현재: " << GetSize() << ") ---" << std::endl;
        if (size_ == 0) {
            std::cout << "(비어있음)" << std::endl;
        }
        else {
            for (int i = 0; i < size_; ++i) {
                std::cout << i << ": " << pItems_[i] << std::endl;
            }
        }
        std::cout << "----------------------------------------" << std::endl;
    }
};
