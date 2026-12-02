#include "Schedule.h"
#include <algorithm>
#include <iostream>

std::string Schedule::slotTime(int slot) {
    int hour = 9 + slot;
    return (hour < 10 ? "0" : "") + std::to_string(hour) + ":00";
}

BookingResult Schedule::book(const std::string& plate, const Date& date, int slot, int& newId) {
    if (date < Date::today()) return BookingResult::DateInPast;
    if (date.weekday() == 0) return BookingResult::Sunday;
    if (slot < 0 || slot >= SLOTS) return BookingResult::BadSlot;
    if (findActiveByPlate(plate)) return BookingResult::AlreadyBooked;

    auto it = days.find(date);
    if (it == days.end()) {
        std::array<int, SLOTS> empty{};
        it = days.emplace(date, empty).first;
    }
    if (it->second[slot] != 0) return BookingResult::SlotBusy;

    newId = nextId++;
    appointments.emplace_back(newId, plate, date, slot, hasRejection(plate));
    it->second[slot] = newId;
    return BookingResult::Ok;
}

bool Schedule::cancel(int id) {
    Appointment* a = findById(id);
    if (!a || !a->moveTo(Stage::Cancelled)) return false;  // скасувати можна лише до прибуття
    days[a->getDate()][a->getSlot()] = 0;   // звільняємо слот
    return true;
}

Appointment* Schedule::findById(int id) {
    for (auto& a : appointments)
        if (a.getId() == id) return &a;
    return nullptr;
}

Appointment* Schedule::findActiveByPlate(const std::string& plate) {
    for (auto& a : appointments)
        if (a.getPlate() == plate && a.isActive()) return &a;
    return nullptr;
}

void Schedule::printDay(const Date& date) const {
    std::cout << "Розклад на " << date.toString() << ":\n";
    if (date.weekday() == 0) {
        std::cout << "  Неділя - вихідний день.\n";
        return;
    }
    auto it = days.find(date);
    for (int i = 0; i < SLOTS; ++i) {
        int id = (it == days.end()) ? 0 : it->second[i];
        std::cout << "  " << i + 1 << ") " << slotTime(i) << "  ";
        if (id == 0) {
            std::cout << "вільно\n";
        } else {
            for (const auto& a : appointments)
                if (a.getId() == id) std::cout << "зайнято (" << a.getPlate() << ")\n";
        }
    }
}

void Schedule::printAll() const {
    if (appointments.empty()) {
        std::cout << "Записів немає.\n";
        return;
    }
    // Сортування копії списку за датою, потім за часом
    std::vector<Appointment> sorted = appointments;
    std::sort(sorted.begin(), sorted.end(), [](const Appointment& a, const Appointment& b) {
        if (!(a.getDate() == b.getDate())) return a.getDate() < b.getDate();
        return a.getSlot() < b.getSlot();
    });
    for (const auto& a : sorted) a.print();
}

std::string Schedule::resultMessage(BookingResult r) {
    switch (r) {
        case BookingResult::Ok:            return "Запис створено.";
        case BookingResult::DateInPast:    return "Помилка: не можна записатися на минулу дату.";
        case BookingResult::Sunday:        return "Помилка: у неділю станція не працює.";
        case BookingResult::BadSlot:       return "Помилка: такого часового слоту немає.";
        case BookingResult::SlotBusy:      return "Помилка: цей час уже зайнятий.";
        case BookingResult::AlreadyBooked: return "Помилка: цей автомобіль уже має активний запис.";
    }
    return "";
}

int Schedule::countVisits(const std::string& plate) const {
    int count = 0;
    for (const auto& a : appointments)
        if (a.getPlate() == plate && a.getStage() != Stage::Cancelled) ++count;
    return count;
}

bool Schedule::hasRejection(const std::string& plate) const {
    for (const auto& a : appointments)
        if (a.getPlate() == plate && a.getStage() == Stage::Rejected) return true;
    return false;
}

// Підрахунок записів за етапами (обробка колекції через std::map)
void Schedule::printStatistics() const {
    std::map<Stage, int> byStage;
    int repeats = 0;
    for (const auto& a : appointments) {
        byStage[a.getStage()]++;
        if (a.isRepeat()) ++repeats;
    }
    std::cout << "Всього записів: " << appointments.size() << "\n";
    for (const auto& pair : byStage)
        std::cout << "  " << Appointment::stageName(pair.first) << ": " << pair.second << "\n";
    std::cout << "  з них повторних оглядів: " << repeats << "\n";
}
