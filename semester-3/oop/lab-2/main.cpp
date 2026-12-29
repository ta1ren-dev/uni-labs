#include <iostream>
#include "CStr.h"
#include "CStrArray.h"

int main() {
    std::cout << "=== ТЕСТИРОВАНИЕ CStr ===" << std::endl;

    // 1. Конструкторы
    CStr cDefault; // Случайная строка (1-20 символов)
    CStr cLength(10); // Случайная строка длиной 10
    CStr cChar("Apple"); // Из C-строки
    
    std::cout << "Default: " << cDefault << " (len: " << cDefault.getLength() << ")" << std::endl;
    std::cout << "Length(10): " << cLength << " (len: " << cLength.getLength() << ")" << std::endl;
    std::cout << "Char(\"Apple\"): " << cChar << " (len: " << cChar.getLength() << ")" << std::endl;

    // 2. Конструктор копирования
    CStr cCopy(cChar);
    std::cout << "Copy: " << cCopy << std::endl;

    // 3. Операторы присваивания
    CStr cAssign1;
    std::cout << "Assign (CStr): " << cChar << std::endl;
    cAssign1 = cChar; // Присваивание объекта
    std::cout << "Assign (CStr): " << cAssign1 << std::endl;
    std::cout << "Assign (CStr): " << cChar << std::endl;

    CStr cAssign2;
    cAssign2 = "Banana"; // Присваивание C-строки
    std::cout << "Assign (char*): " << cAssign2 << std::endl;

    // 4. Операторы сравнения
    std::cout << "cChar > cAssign2: " << (cChar > cAssign2) << std::endl; // Apple > Banana? 0 (false)
    std::cout << "cChar < cAssign2: " << (cChar < cAssign2) << std::endl; // Apple < Banana? 1 (true)
    std::cout << "cChar > \"Zebra\": " << (cChar > "Zebra") << std::endl; // 0 (false)
    std::cout << "cChar < \"Zebra\": " << (cChar < "Zebra") << std::endl; // 1 (true)

    // 5. Конкатенация (+ и +=)
    CStr cConcat = cChar + " Pie";
    std::cout << "Concat (+): " << cConcat << std::endl;
    
    cChar += " Sauce";
    std::cout << "Concat (+=): " << cChar << std::endl;

    // 6. Индексация
    std::cout << "Index [0] before: " << cChar[0] << std::endl;
    cChar[0] = 'X'; // Неконстантный оператор []
    std::cout << "Index [0] after: " << cChar << std::endl;
    
    const CStr cConst("ConstStr");
    std::cout << "Const Index [0]: " << cConst[0] << std::endl; // Константный оператор []

    // 7. Ввод (проверка >>)
    CStr cInput;
    std::cout << "Enter a word for cInput (>> test): ";
    std::cin >> cInput;
    std::cout << "You entered: " << cInput << std::endl;


    std::cout << "\n=== ТЕСТИРОВАНИЕ CStrArray ===" << std::endl;

    // 1. Конструкторы
    CStrArray arr(2); // Capacity = 2
    std::cout << "Created array with capacity 2" << std::endl;

    // Создадим еще пару строк для массива
    CStr s1("Zebra");
    CStr s2("Ant");
    CStr s3("Monkey");

    // 2. Оператор += (и проверка расширения capacity)
    std::cout << "Adding elements..." << std::endl;
    arr += s1;
    arr += s2;
    arr += s3; // Здесь должен сработать ресайз (capacity станет 4)
    arr += cChar; 

    std::cout << "Array output: " << arr << std::endl;

    // 3. Индексация
    std::cout << "Array [0] string: " << arr[0]->getString() << std::endl;
    std::cout << "Array [99] string: " << (arr[99] == nullptr ? "nullptr" : "NOT NULL") << std::endl;

    // 4. Копирование массива (Правило трех)
    CStrArray arrCopy = arr;
    std::cout << "Copied array: " << arrCopy << std::endl;

    // 5. Проверка упорядоченности до сортировки
    std::cout << "Is sorted by content (before)?: " << arr.isSortedByContent() << std::endl;

    // 6. Сортировка по содержанию
    arr.sortByContent();
    std::cout << "Sorted by content: " << arr << std::endl;
    std::cout << "Is sorted by content (after)?: " << arr.isSortedByContent() << std::endl;

    // 7. Сортировка по длине
    arr.sortByLength();
    std::cout << "Sorted by length: " << arr << std::endl;

    // 8. Оператор присваивания массива
    CStrArray arrAssign(5);
    arrAssign = arr;
    std::cout << "Assigned array: " << arrAssign << std::endl;

    std::cout << "\n=== END OF TESTS ===" << std::endl;
    return 0;
}