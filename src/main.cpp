#include "DynamicArray.h"

#include <iostream>
#include <string>
#include <stdexcept>
#include <new>

//вместо print везде работает operator
int main() {
    std::cout << "Числовой тип\n";
    DynamicArray<int> a(5);
    for (int i = 0; i < a.getSize(); ++i) {
        a.set(i, i * 3);
    }
    std::cout << "a = " << a << "\n";

    // диапазон −100..100
    try {
        a.set(1, 200);
    } catch (const std::invalid_argument& e) {
        std::cout << "Поймано: " << e.what() << "\n";
    }

    // выход за границы
    try {
        a.get(10);
    } catch (const std::out_of_range& e) {
        std::cout << "Поймано: " << e.what() << "\n";
    }

    // копирование
    DynamicArray<int> b = a;
    b.set(0, 42);
    std::cout << "b = " << b << "\n";
    std::cout << "a = " << a << " (не изменился)\n";

    // addElement
    a.addElement(7);
    a.addElement(99);
    std::cout << "a после addElement = " << a << "\n";

    //add,subtract
    DynamicArray<int> x(4);
    DynamicArray<int> y(2);
    for (int i = 0; i < x.getSize(); ++i) x.set(i, i + 1);
    y.set(0, 10); y.set(1, 20);
    std::cout << "x = " << x << "\n";
    std::cout << "y = " << y << "\n";
    x.add(y);
    std::cout << "x.add(y) = " << x << "\n";
    x.subtract(y);
    std::cout << "x.subtract(y) = " << x << "\n";

    //Задание 3.Расстояние
    DynamicArray<int> p(2), q(2);
    p.set(0, 0); p.set(1, 0);
    q.set(0, 3); q.set(1, 4);
    std::cout << "dist(p, q) = " << distance(p, q) << " (ожидается 5)\n";

    //Разные размеры массивов
    DynamicArray<int> r(3);
    try {
        distance(p, r);
    } catch (const std::invalid_argument& e) {
        std::cout << "Поймано: " << e.what() << "\n";
    }

    std::cout << "\nНечисловой тип\n";
    DynamicArray<std::string> s(3);
    s.set(0, "hello");
    s.set(1, "world");
    s.set(2, "!");
    std::cout << "s = " << s << "\n";

    // Диапазон не проверяется
    s.set(0, "any string works");
    std::cout << "s после set = " << s << "\n";

    //distance для string 
    DynamicArray<std::string> s2(3);
    try {
        distance(s, s2);
    } catch (const std::bad_typeid& e) {
        std::cout << "Поймано " << e.what() << "\n";
    }


    //4 Часть ЛР

    //operator проверяет диапазон через прокси
    try {
        a[2] = 200;   
    } catch (const std::invalid_argument& e) {
        std::cout << "Поймано operator[] (диапазон): " << e.what() << "\n";
    }

    std::cout << "\n Часть 4 \n";

    // Задание 1
    std::cout << "a[2] = " << a[2] << "\n";   
    a[2] = 100;                                
    std::cout << "a после a[2] = 100: " << a << "\n";
    try {
        a[10] = 5;                             
    } catch (const std::out_of_range& e) {
        std::cout << "Поймано operator[]: " << e.what() << "\n";
    }

    // Задание 2
    DynamicArray<int> a2 = a;
    std::cout << "a == a2: " << (a == a2) << "\n";   
    std::cout << "a != a2: " << (a != a2) << "\n";   
    a2[0] = 99;
    std::cout << "a == a2 после изменения: " << (a == a2) << "\n";  
    std::cout << "a != a2 после изменения: " << (a != a2) << "\n";   

    // Задание 3
    DynamicArray<int> c(4);
    DynamicArray<int> d(2);
    for (int i = 0; i < c.getSize(); ++i) c.set(i, i + 1);
    d.set(0, 10); d.set(1, 20);
    std::cout << "c = " << c << "\n";
    std::cout << "d = " << d << "\n";
    c += d;
    std::cout << "c += d: " << c << "\n";   
    c -= d;
    std::cout << "c -= d: " << c << "\n";  
    c += 5;
    std::cout << "c += 5: " << c << "\n";   
    c -= 5;
    std::cout << "c -= 5: " << c << "\n";   

    // Задание 4
    std::cout << "for (auto& x : c) x *= 2: ";
    for (auto& x : c) {
        x *= 2;   
    }
    std::cout << c << "\n";   // [2, 4, 6, 8]

    std::cout << "for (const auto& x : c): ";
    const DynamicArray<int>& constC = c;
    for (const auto& x : constC) {
        std::cout << x << " ";   // только чтение
    }
    std::cout << "\n";

    return 0;
}