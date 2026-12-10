#include <cstddef>
#include <iostream>
#include <limits>
#include "Stack.h"
namespace
{
    int testNumber = 0;
    int failedTests = 0;
    void check(bool condition, const char* description)
    {
        ++testNumber;
        std::cout << "Тест " << testNumber << ": ";
        if (condition)
        {
            std::cout << "пройден";
        } else
        {
            std::cout << "не пройден";
            ++failedTests;
        }
        std::cout << " (" << description << ")" << std::endl;
    }
    bool readInt(const char* prompt, int& outValue)
    {
        std::cout << prompt;
        if (std::cin >> outValue)
        {
            return true;
        }
        if (std::cin.eof())
        {
            return false;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка: нужно ввести целое число." << std::endl;
        outValue = -1;
        return true;
    }
    void printArray(const int* array, std::size_t size)
    {
        std::cout << "Массив (" << size << " эл.): ";
        for (std::size_t i = 0; i < size; ++i) {
            std::cout << array[i] << ' ';
        }
        std::cout << std::endl;
    }
    void runStackTests()
    {
        std::cout << "\n=== Автотесты: Stack ===" << std::endl;
        testNumber = 0;
        failedTests = 0;
        std::size_t objectsBefore = Stack::getObjectCount();
        {
            Stack::Value value = 0;
            Stack empty;
            check(empty.isEmpty() && empty.size() == 0, "новый стек пуст");
            check(!empty.pop(value), "pop из пустого стека возвращает false");
            check(!empty.peek(value), "peek пустого стека возвращает false");
            check(!empty, "operator! для пустого стека");
            std::size_t arraySize = 0;
            Stack::Value* zero = empty.toArray(arraySize);
            check(arraySize == 1 && zero[0] == 0, "toArray пустого стека: один нуль");
            delete[] zero;
            Stack one;
            one.push(7);
            check(one.size() == 1 && one.peek(value) && value == 7, "один элемент");
            Stack stack;
            for (int i = 1; i <= 100; ++i)
            {
                stack.push(i);
            }
            check(stack.size() == 100 && stack.peek(value) && value == 100, "100 элементов");
            bool orderOk = true;
            for (int i = 100; i >= 1; --i)
            {
                if (!stack.pop(value) || value != i)
                {
                    orderOk = false;
                }
            }
            check(orderOk && stack.isEmpty(), "порядок LIFO");
            stack.push(1);
            stack.push(2);
            stack.push(3);
            Stack::Value* array = stack.toArray(arraySize);
            check(arraySize == 3 && array[0] == 3 && array[1] == 2 && array[2] == 1,"toArray: от вершины вниз");
            check(stack.size() == 3, "toArray не меняет стек");
            delete[] array;
            Stack copy(stack);
            copy.pop(value);
            check(stack.size() == 3 && copy.size() == 2, "глубокое копирование");
            Stack assigned;
            assigned.push(99);
            assigned = stack;
            check(assigned == stack, "operator= и operator==");
            assigned = assigned;
            check(assigned == stack && assigned.size() == 3, "самоприсваивание");
            assigned.pop(value);
            check(assigned != stack, "operator!= (разные размеры)");
            Stack plus;
            plus += 10;
            plus += 20;
            check(plus.size() == 2 && plus.peek(value) && value == 20, "operator+=");
            check(!plus == false, "operator! для непустого стека");
            std::cout << "Вывод через operator<<: " << stack << std::endl;
            stack.clear();
            check(stack.isEmpty() && stack.size() == 0, "clear");
        }
        check(Stack::getObjectCount() == objectsBefore, "счётчик объектов вернулся к исходному значению");
        std::cout << "Итого: тестов " << testNumber << ", не пройдено " << failedTests << std::endl;
    }
    void runStackMenu()
    {
        Stack stack;
        int choice = -1;
        while (choice != 0)
        {
            std::cout << "\n--- Меню стека ---\n"
                      << "1. Добавить элемент (push)\n"
                      << "2. Извлечь элемент (pop)\n"
                      << "3. Посмотреть вершину (peek)\n"
                      << "4. Проверить пустоту\n"
                      << "5. Количество элементов\n"
                      << "6. Вывести элементы\n"
                      << "7. Перевести в массив\n"
                      << "8. Очистить стек\n"
                      << "9. Демонстрация перегруженных операций\n"
                      << "0. Назад" << std::endl;
            if (!readInt("Выберите пункт: ", choice))
            {
                return;
            }
            Stack::Value value = 0;
            switch (choice)
            {
                case 1:
                    if (readInt("Введите целое число: ", value))
                    {
                        stack.push(value);
                        std::cout << "Добавлено: " << value << std::endl;
                    }
                    break;
                case 2:
                    if (stack.pop(value))
                    {
                        std::cout << "Извлечено значение: " << value << std::endl;
                    } else
                    {
                        std::cout << "Ошибка: стек пуст." << std::endl;
                    }
                    break;
                case 3:
                    if (stack.peek(value))
                    {
                        std::cout << "Вершина стека: " << value << std::endl;
                    } else
                    {
                        std::cout << "Ошибка: стек пуст." << std::endl;
                    }
                    break;
                case 4:
                    std::cout << (stack.isEmpty() ? "Стек пуст." : "Стек не пуст.") << std::endl;
                    break;
                case 5:
                    std::cout << "Количество элементов: " << stack.size() << std::endl;
                    break;
                case 6:
                    std::cout << "Стек: " << stack << std::endl;
                    break;
                case 7:
                {
                    std::size_t arraySize = 0;
                    Stack::Value* array = stack.toArray(arraySize);
                    printArray(array, arraySize);
                    delete[] array;
                    break;
                }
                case 8:
                    stack.clear();
                    std::cout << "Стек очищен." << std::endl;
                    break;
                case 9:
                {
                    Stack copy = stack;
                    std::cout << "Копия стека (конструктор копирования): " << copy << std::endl;
                    copy += 100;
                    std::cout << "После copy += 100: " << copy << std::endl;
                    std::cout << "Исходный стек: " << stack << std::endl;
                    std::cout << "copy == stack: " << (copy == stack ? "да" : "нет") << std::endl;
                    std::cout << "copy != stack: " << (copy != stack ? "да" : "нет") << std::endl;
                    copy = stack;
                    std::cout << "После copy = stack равны: " << (copy == stack ? "да" : "нет") << std::endl;
                    std::cout << "!stack (стек пуст): " << (!stack ? "да" : "нет") << std::endl;
                    std::cout << "Существует объектов Stack: " << Stack::getObjectCount() << std::endl;
                    break;
                }
                case 0:
                    break;
                default:
                    std::cout << "Ошибка: нет такого пункта меню." << std::endl;
            }
        }
    }
}
int main()
{
    int choice = -1;
    while (choice != 0)
    {
        std::cout << "\n===== Главное меню (Stack) =====\n"
                  << "1. Ручной режим\n"
                  << "2. Автоматические тесты\n"
                  << "0. Выход" << std::endl;
        if (!readInt("Выберите пункт: ", choice))
        {
            break;
        }
        switch (choice)
        {
            case 1:
                runStackMenu();
                break;
            case 2:
                runStackTests();
                break;
            case 0:
                std::cout << "Завершение работы." << std::endl;
                break;
            default:
                std::cout << "Ошибка: нет такого пункта меню." << std::endl;
        }
    }
    return 0;
}