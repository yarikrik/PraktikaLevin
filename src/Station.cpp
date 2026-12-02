#include "Station.h"
#include <iostream>
#include <memory>
#include <vector>
#include "CheckItem.h"

Station::Station(Schedule& schedule, CarRegistry& registry)
    : schedule(schedule), registry(registry) {}

bool Station::arrive(const std::string& plate, bool hasRegistration,
                     const std::string& licenseNumber, std::string& error) {
    Car* car = registry.findByPlate(plate);
    if (!car) {
        error = "автомобіль не зареєстрований у системі.";
        return false;
    }
    Appointment* a = schedule.findActiveByPlate(car->getPlate());
    if (!a) {
        error = "у автомобіля немає запису на техогляд.";
        return false;
    }
    if (a->getStage() != Stage::Booked) {
        error = "автомобіль уже на етапі \"" + Appointment::stageName(a->getStage()) + "\".";
        return false;
    }
    if (!(a->getDate() == Date::today())) {
        error = "запис на іншу дату (" + a->getDate().toString() + ").";
        return false;
    }
    if (!hasRegistration) {
        error = "без свідоцтва про реєстрацію ТЗ прийом неможливий.";
        return false;
    }
    if (licenseNumber != car->getOwner().getLicense()) {
        error = "посвідчення водія не збігається з даними власника.";
        return false;
    }

    a->moveTo(Stage::Arrived);
    arrivals.push(a->getId());
    return true;
}

Appointment* Station::acceptNext(std::string& error) {
    if (arrivals.empty()) {
        error = "черга порожня.";
        return nullptr;
    }
    int id = arrivals.front();
    arrivals.pop();
    Appointment* a = schedule.findById(id);
    if (!a || !a->moveTo(Stage::Accepted)) {
        error = "запис №" + std::to_string(id) + " не може бути прийнятий.";
        return nullptr;
    }
    return a;
}

void Station::printQueue() const {
    if (arrivals.empty()) {
        std::cout << "Черга порожня.\n";
        return;
    }
    std::queue<int> copy = arrivals;
    int pos = 1;
    std::cout << "Черга на прийом:\n";
    while (!copy.empty()) {
        std::cout << "  " << pos++ << ". ";
        schedule.findById(copy.front())->print();
        copy.pop();
    }
}

Appointment* Station::runChecks(const std::string& plate, std::string& error) {
    Car* car = registry.findByPlate(plate);
    Appointment* a = car ? schedule.findActiveByPlate(car->getPlate()) : nullptr;
    if (!a) {
        error = "активний запис для цього автомобіля не знайдено.";
        return nullptr;
    }
    if (a->getStage() != Stage::Accepted) {
        error = "перевірку можна провести лише після прийому на лінію (зараз: "
                + Appointment::stageName(a->getStage()) + ").";
        return nullptr;
    }

    // Набір пунктів перевірки: вказівники на базовий клас, виклик через віртуальний метод
    std::vector<std::unique_ptr<CheckItem>> items;
    items.push_back(std::make_unique<BrakeCheck>());
    items.push_back(std::make_unique<SteeringCheck>());
    items.push_back(std::make_unique<LightsCheck>());
    items.push_back(std::make_unique<TiresCheck>());
    items.push_back(std::make_unique<EmissionCheck>(car->getYear()));
    items.push_back(std::make_unique<BodyCheck>());

    a->getDefects().clear();
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << "\nПункт " << i + 1 << "/" << items.size() << ": "
                  << items[i]->getName() << "\n";
        items[i]->perform(a->getDefects());
    }

    a->moveTo(Stage::Checked);
    return a;
}

Appointment* Station::decide(const std::string& plate, bool& approved, std::string& error) {
    Car* car = registry.findByPlate(plate);
    Appointment* a = car ? schedule.findActiveByPlate(car->getPlate()) : nullptr;
    if (!a) {
        error = "активний запис для цього автомобіля не знайдено.";
        return nullptr;
    }
    if (a->getStage() != Stage::Checked) {
        error = "рішення приймається лише після перевірки (зараз: "
                + Appointment::stageName(a->getStage()) + ").";
        return nullptr;
    }

    // Сортування несправностей від найкритичніших до незначних
    a->getDefects().sort([](const Defect& x, const Defect& y) {
        return x.getSeverity() > y.getSeverity();
    });

    // Допуск, якщо немає значних і критичних несправностей
    approved = a->getDefects().empty()
               || a->getDefects().front().getSeverity() == Severity::Minor;

    a->moveTo(approved ? Stage::Approved : Stage::Rejected);
    return a;
}
