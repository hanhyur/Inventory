#include <iostream>
#include "Inventory.h"

void TestInventory() {
    std::cout << "\n--- 기본 인벤토리 테스트 시작 ---\n";
    Inventory<Item> myInventory(3);
    myInventory.PrintAllItems();

    std::cout << "\n--- 아이템 추가 ---\n";
    myInventory.AddItem(Item("HP 포션", 50));
    myInventory.AddItem(Item("롱소드", 200));
    myInventory.AddItem(Item("가죽 갑옷", 150));
    myInventory.PrintAllItems();

    std::cout << "\n--- 꽉 찬 인벤토리에 아이템 추가 (자동 확장) ---\n";
    myInventory.AddItem(Item("마나 포션", 70));
    myInventory.PrintAllItems();

    std::cout << "\n--- 마지막 아이템 제거 ---\n";
    myInventory.RemoveLastItem();
    myInventory.PrintAllItems();

    std::cout << "\n--- 아이템 정렬 (가격 오름차순) ---\n";
    myInventory.SortItems();
    myInventory.PrintAllItems();

    std::cout << "\n--- 인벤토리 리사이즈 ---\n";
    myInventory.Resize(10);
    myInventory.PrintAllItems();
    myInventory.Resize(2);
    myInventory.PrintAllItems();

    std::cout << "\n--- 빈 인벤토리에서 아이템 제거 시도 ---\n";
    myInventory.RemoveLastItem();
    myInventory.RemoveLastItem();
    myInventory.RemoveLastItem();
    myInventory.PrintAllItems();
}

void TestCopyAndAssign() {
    std::cout << "\n--- 복사 및 대입 테스트 시작 ---\n";
    Inventory<Item> originalInventory(2);
    originalInventory.AddItem(Item("불의 검", 1000));
    originalInventory.AddItem(Item("물의 방패", 800));
    std::cout << "\n[원본 인벤토리]\n";
    originalInventory.PrintAllItems();

    std::cout << "\n--- 복사 생성자 테스트 ---\n";
    Inventory<Item> copiedInventory = originalInventory;
    std::cout << "\n[복사된 인벤토리]\n";
    copiedInventory.PrintAllItems();

    std::cout << "\n... 원본 인벤토리에 아이템 추가 ...\n";
    originalInventory.AddItem(Item("바람의 활", 1200));
    std::cout << "\n[원본 인벤토리]\n";
    originalInventory.PrintAllItems();
    std::cout << "\n[복사된 인벤토리 (변경 없음)]\n";
    copiedInventory.PrintAllItems();

    std::cout << "\n--- 대입 연산자(Assign 함수) 테스트 ---\n";
    Inventory<Item> assignedInventory(1);
    assignedInventory.Assign(originalInventory);
    std::cout << "\n[대입된 인벤토리]\n";
    assignedInventory.PrintAllItems();
}

int main() {
    std::locale::global(std::locale("ko_KR.UTF-8"));

    TestInventory();
    TestCopyAndAssign();

    return 0;
}