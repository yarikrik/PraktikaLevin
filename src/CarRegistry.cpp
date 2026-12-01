#include "CarRegistry.h"
#include <iostream>

bool CarRegistry::addCar(const Car& car) {
    if (cars.count(car.getPlate())) return false;
    cars[car.getPlate()] = car;
    return true;
}

Car* CarRegistry::findByPlate(const std::string& plate) {
    auto it = cars.find(Car::normalizePlate(plate));
    if (it == cars.end()) return nullptr;
    return &it->second;
}

// Лінійний пошук за частиною ПІБ власника
std::vector<const Car*> CarRegistry::findByOwner(const std::string& namePart) const {
    std::vector<const Car*> result;
    for (const auto& pair : cars) {
        if (pair.second.getOwner().getFullName().find(namePart) != std::string::npos)
            result.push_back(&pair.second);
    }
    return result;
}

void CarRegistry::printAll() const {
    if (cars.empty()) {
        std::cout << "Реєстр порожній.\n";
        return;
    }
    std::cout << "Автомобілів у реєстрі: " << cars.size() << "\n";
    for (const auto& pair : cars) {
        pair.second.print();
    }
}
