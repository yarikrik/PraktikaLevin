#include "Appointment.h"
#include "Schedule.h"
#include <iostream>

Appointment::Appointment(int id, const std::string& plate, const Date& date, int slot,
                         bool repeat)
    : id(id), plate(plate), date(date), slot(slot), repeat(repeat) {
    history.push(stageName(stage));
}

bool Appointment::isActive() const {
    return stage != Stage::Cancelled && stage != Stage::Rejected && stage != Stage::Issued;
}

// Таблиця дозволених переходів між етапами
bool Appointment::canMoveTo(Stage next) const {
    switch (stage) {
        case Stage::Booked:   return next == Stage::Arrived || next == Stage::Cancelled;
        case Stage::Arrived:  return next == Stage::Accepted;
        case Stage::Accepted: return next == Stage::Checked;
        case Stage::Checked:  return next == Stage::Approved || next == Stage::Rejected;
        case Stage::Approved: return next == Stage::Issued;
        default:              return false;   // завершені стани
    }
}

bool Appointment::moveTo(Stage next) {
    if (!canMoveTo(next)) return false;
    stage = next;
    history.push(stageName(stage));
    return true;
}

std::string Appointment::stageName(Stage s) {
    switch (s) {
        case Stage::Booked:    return "Записано";
        case Stage::Arrived:   return "У черзі";
        case Stage::Accepted:  return "Прийнято";
        case Stage::Checked:   return "Перевірено";
        case Stage::Approved:  return "Допущено";
        case Stage::Rejected:  return "Відмовлено";
        case Stage::Issued:    return "Документ видано";
        case Stage::Cancelled: return "Скасовано";
    }
    return "";
}

void Appointment::print() const {
    std::cout << "Запис №" << id << ": " << plate << ", "
              << date.toString() << " о " << Schedule::slotTime(slot)
              << (repeat ? " (повторний)" : "")
              << "  [" << stageName(stage) << "]\n";
}

void Appointment::printHistory() const {
    std::stack<std::string> copy = history;
    std::cout << "Історія етапів (від останнього):\n";
    while (!copy.empty()) {
        std::cout << "  <- " << copy.top() << "\n";
        copy.pop();
    }
}

void Appointment::printDefects() const {
    if (stage == Stage::Booked || stage == Stage::Arrived || stage == Stage::Accepted ||
        stage == Stage::Cancelled) {
        std::cout << "Перевірку ще не проведено.\n";
        return;
    }
    if (defects.empty()) {
        std::cout << "Несправностей не виявлено.\n";
        return;
    }
    std::cout << "Виявлені несправності (" << defects.size() << "):\n";
    for (const auto& d : defects) d.print();
}
