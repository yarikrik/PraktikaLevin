#include "Menu.h"
#include <iostream>
#include <limits>

using namespace std;

void Menu::printMenu() const {
    cout << "\n===== СИСТЕМА ЗАПИСУ НА ТЕХОГЛЯД =====\n";
    cout << "1. Додати автомобіль\n";
    cout << "2. Записати на техогляд\n";
    cout << "3. Прийняти автомобіль\n";
    cout << "4. Провести перевірку\n";
    cout << "5. Прийняти рішення (допуск / відмова)\n";
    cout << "6. Видати документ\n";
    cout << "7. Показати всі записи\n";
    cout << "0. Вихід\n";
    cout << "Ваш вибір: ";
}

int Menu::readChoice() const {
    int choice;
    while (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Помилка: введіть число: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

void Menu::notImplemented() const {
    cout << "Функція ще в розробці.\n";
}

void Menu::run() {
    int choice;
    do {
        printMenu();
        choice = readChoice();
        switch (choice) {
            case 1: case 2: case 3: case 4:
            case 5: case 6: case 7:
                notImplemented();
                break;
            case 0:
                cout << "Завершення роботи.\n";
                break;
            default:
                cout << "Невірний пункт меню.\n";
        }
    } while (choice != 0);
}
