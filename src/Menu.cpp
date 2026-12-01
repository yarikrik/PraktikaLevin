#include "Menu.h"
#include <iostream>
#include <limits>

using namespace std;

void Menu::printMenu() const {
    cout << "\n===== СИСТЕМА ЗАПИСУ НА ТЕХОГЛЯД =====\n";
    cout << "--- Автомобілі ---\n";
    cout << "1. Додати автомобіль\n";
    cout << "2. Пошук автомобіля\n";
    cout << "3. Список автомобілів\n";
    cout << "--- Процес техогляду ---\n";
    cout << "4. Записати на техогляд\n";
    cout << "5. Прийняти автомобіль\n";
    cout << "6. Провести перевірку\n";
    cout << "7. Прийняти рішення (допуск / відмова)\n";
    cout << "8. Видати документ\n";
    cout << "9. Показати всі записи\n";
    cout << "0. Вихід\n";
}

int Menu::readInt(const string& prompt) const {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Помилка: введіть число: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

string Menu::readLine(const string& prompt) const {
    string value;
    do {
        cout << prompt;
        getline(cin, value);
    } while (value.empty());
    return value;
}

void Menu::notImplemented() const {
    cout << "Функція ще в розробці.\n";
}

void Menu::addCar() {
    cout << "\n--- Додавання автомобіля ---\n";
    string plate = Car::normalizePlate(readLine("Держномер: "));
    if (registry.findByPlate(plate)) {
        cout << "Помилка: автомобіль з номером " << plate << " вже є в реєстрі.\n";
        return;
    }

    string brand = readLine("Марка: ");
    string model = readLine("Модель: ");

    int year = readInt("Рік випуску: ");
    if (!Car::isValidYear(year)) {
        cout << "Помилка: некоректний рік випуску.\n";
        return;
    }

    string vin = readLine("VIN (17 символів): ");
    if (!Car::isValidVin(vin)) {
        cout << "Помилка: VIN має містити 17 латинських літер/цифр (без I, O, Q).\n";
        return;
    }

    string name = readLine("ПІБ власника: ");
    string phone = readLine("Телефон: ");
    string license = readLine("Номер посвідчення водія: ");

    registry.addCar(Car(plate, brand, model, year, vin, Owner(name, phone, license)));
    cout << "Автомобіль " << plate << " додано.\n";
}

void Menu::searchCar() {
    cout << "\n--- Пошук ---\n";
    cout << "1. За держномером\n2. За ПІБ власника\n";
    int mode = readInt("Ваш вибір: ");

    if (mode == 1) {
        Car* car = registry.findByPlate(readLine("Держномер: "));
        if (car) car->print();
        else cout << "Автомобіль не знайдено.\n";
    } else if (mode == 2) {
        auto found = registry.findByOwner(readLine("ПІБ або його частина: "));
        if (found.empty()) {
            cout << "Нічого не знайдено.\n";
        } else {
            for (const Car* car : found) car->print();
        }
    } else {
        cout << "Невірний пункт.\n";
    }
}

void Menu::run() {
    int choice;
    do {
        printMenu();
        choice = readInt("Ваш вибір: ");
        switch (choice) {
            case 1: addCar(); break;
            case 2: searchCar(); break;
            case 3: registry.printAll(); break;
            case 4: case 5: case 6: case 7: case 8: case 9:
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
