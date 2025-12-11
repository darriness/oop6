#include "../src/khight.h"
#include "../src/belka.h"
#include "../src/pegas.h"
#include <cassert>


void test_Knight_kills_Belka() {
    auto k = std::make_shared<Knight>(0, 0, "Arthur");
    auto s = std::make_shared<Belka>(0, 0, "Chip");
    
    // Белка принимает Рыцаря -> Рыцарь атакует Белку
    assert(s->accept(k) == true);
    std::cout << "Test 1 Passed: Knight kills Belka." << std::endl;
}

void test_Belka_kills_Pegas() {
    auto s = std::make_shared<Belka>(0, 0, "Dale");
    auto p = std::make_shared<Pegas>(0, 0, "Hercules");
    
    // Пегас принимает Белку -> Белка атакует Пегаса
    assert(p->accept(s) == true);
    std::cout << "Test 2 Passed: Belka kills Pegas." << std::endl;
}

void test_Pegas_is_peaceful() {
    auto p = std::make_shared<Pegas>(0, 0, "Peace");
    auto k = std::make_shared<Knight>(0, 0, "War");
    
    // Рыцарь принимает Пегаса -> Пегас атакует Рыцаря (и проигрывает/ничего не делает)
    assert(k->accept(p) == false);
    std::cout << "Test 3 Passed: Pegas kills no one." << std::endl;
}

void test_Knight_vs_Knight() {
    auto k1 = std::make_shared<Knight>(0, 0, "K1");
    auto k2 = std::make_shared<Knight>(0, 0, "K2");
    
    assert(k2->accept(k1) == false);
    std::cout << "Test 4 Passed: Knight does not kill Knight." << std::endl;
}

void test_Belka_vs_Knight_fail() {
    auto s = std::make_shared<Belka>(0, 0, "S1");
    auto k = std::make_shared<Knight>(0, 0, "K1");
    
    // Рыцарь принимает Белку -> Белка атакует Рыцаря (безуспешно)
    assert(k->accept(s) == false);
    std::cout << "Test 5 Passed: Belka cannot kill Knight." << std::endl;
}

int main() {
    test_Knight_kills_Belka();
    test_Belka_kills_Pegas();
    test_Pegas_is_peaceful();
    test_Knight_vs_Knight();
    test_Belka_vs_Knight_fail();
    
    std::cout << "All tests passed!" << std::endl;
    return 0;
}