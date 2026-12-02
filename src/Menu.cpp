#include "Menu.h"
#include <iostream>
#include <limits>

using namespace std;

Menu::Menu() : station(schedule, registry) {}

void Menu::printMenu() const {
    cout << "\n===== СИСТЕМА ЗАПИСУ НА ТЕХОГЛЯД =====\n";
    cout << "--- Автомобілі ---\n";
    cout << "1. Додати автомобіль\n";
    cout << "2. Пошук автомобіля\n";
    cout << "3. Список автомобілів\n";
    cout << "--- Запис ---\n";
    cout << "4. Розклад на дату\n";
    cout << "5. Записати на техогляд\n";
    cout << "6. Скасувати запис\n";
    cout << "7. Усі записи\n";
    cout << "8. Картка запису (історія етапів)\n";
    cout << "--- Процес техогляду ---\n";
    cout << "9. Прибуття авто на станцію\n";
    cout << "10. Прийняти наступне авто з черги\n";
    cout << "11. Черга на прийом\n";
    cout << "12. Провести перевірку\n";
    cout << "13. Прийняти рішення (допуск / відмова)\n";
    cout << "14. Видати документ\n";
    cout << "15. Статистика\n";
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

bool Menu::readYesNo(const string& prompt) const {
    while (true) {
        string ans = readLine(prompt + " (1 - так, 0 - ні): ");
        if (ans == "1") return true;
        if (ans == "0") return false;
        cout << "Введіть 1 або 0.\n";
    }
}

bool Menu::readDate(const string& prompt, Date& date) const {
    if (!Date::parse(readLine(prompt), date)) {
        cout << "Помилка: введіть коректну дату у форматі ДД.ММ.РРРР.\n";
        return false;
    }
    return true;
}

void Menu::showDay() {
    Date date;
    if (readDate("Дата (ДД.ММ.РРРР): ", date)) schedule.printDay(date);
}

void Menu::bookInspection() {
    cout << "\n--- Запис на техогляд ---\n";
    string plate = Car::normalizePlate(readLine("Держномер: "));
    if (!registry.findByPlate(plate)) {
        cout << "Помилка: автомобіль не зареєстрований. Спочатку додайте його (пункт 1).\n";
        return;
    }
    if (Appointment* existing = schedule.findActiveByPlate(plate)) {
        cout << "Помилка: автомобіль уже записаний.\n";
        existing->print();
        return;
    }

    Date date;
    if (!readDate("Дата (ДД.ММ.РРРР): ", date)) return;
    if (date < Date::today()) {
        cout << Schedule::resultMessage(BookingResult::DateInPast) << "\n";
        return;
    }
    schedule.printDay(date);
    if (date.weekday() == 0) return;

    int slot = readInt("Номер слоту (1-8): ") - 1;
    int id = 0;
    BookingResult r = schedule.book(plate, date, slot, id);
    cout << Schedule::resultMessage(r) << "\n";
    if (r == BookingResult::Ok) schedule.findById(id)->print();
}

void Menu::cancelBooking() {
    int id = readInt("Номер запису: ");
    if (schedule.cancel(id)) cout << "Запис №" << id << " скасовано, час звільнено.\n";
    else cout << "Помилка: запис не знайдено або його вже не можна скасувати.\n";
}

void Menu::showAppointment() {
    Appointment* a = schedule.findById(readInt("Номер запису: "));
    if (!a) {
        cout << "Запис не знайдено.\n";
        return;
    }
    a->print();
    a->printHistory();
    a->printDefects();
}

void Menu::inspectCar() {
    cout << "\n--- Перевірка за пунктами ---\n";
    string error;
    Appointment* a = station.runChecks(readLine("Держномер: "), error);
    if (!a) {
        cout << "Помилка: " << error << "\n";
        return;
    }
    cout << "\nПеревірку завершено.\n";
    a->printDefects();
}

void Menu::arriveCar() {
    cout << "\n--- Прибуття на станцію ---\n";
    string plate = readLine("Держномер: ");
    bool hasReg = readYesNo("Свідоцтво про реєстрацію ТЗ надано?");
    string license = readLine("Номер посвідчення водія: ");

    string error;
    if (station.arrive(plate, hasReg, license, error)) {
        cout << "Документи перевірено. Автомобіль поставлено в чергу (місце "
             << station.queueSize() << ").\n";
    } else {
        cout << "Відмова в прийомі: " << error << "\n";
    }
}

void Menu::acceptCar() {
    string error;
    Appointment* a = station.acceptNext(error);
    if (a) {
        cout << "На лінію прийнято:\n";
        a->print();
        Car* car = registry.findByPlate(a->getPlate());
        if (car) car->print();
    } else {
        cout << "Помилка: " << error << "\n";
    }
}

void Menu::makeDecision() {
    cout << "\n--- Рішення за результатами перевірки ---\n";
    bool approved = false;
    string error;
    Appointment* a = station.decide(readLine("Держномер: "), approved, error);
    if (!a) {
        cout << "Помилка: " << error << "\n";
        return;
    }
    a->printDefects();
    cout << "Візит №" << schedule.countVisits(a->getPlate())
         << (a->isRepeat() ? " (повторний огляд)" : "") << "\n";

    if (approved) {
        cout << "\nРІШЕННЯ: ДОПУЩЕНО до експлуатації.\n";
        if (!a->getDefects().empty())
            cout << "Незначні несправності рекомендовано усунути.\n";
    } else {
        const Defect& worst = a->getDefects().front();
        cout << "\nРІШЕННЯ: ВІДМОВА.\n"
             << "Причина: " << worst.getCheckName() << " - " << worst.getDescription()
             << " (" << Defect::severityName(worst.getSeverity()) << ").\n"
             << "Після усунення несправностей можна записатися на повторний огляд.\n";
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
            case 4: showDay(); break;
            case 5: bookInspection(); break;
            case 6: cancelBooking(); break;
            case 7: schedule.printAll(); break;
            case 8: showAppointment(); break;
            case 9: arriveCar(); break;
            case 10: acceptCar(); break;
            case 11: station.printQueue(); break;
            case 12: inspectCar(); break;
            case 13: makeDecision(); break;
            case 15: schedule.printStatistics(); break;
            case 14:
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
