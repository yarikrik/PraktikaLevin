#ifndef CAR_REGISTRY_H
#define CAR_REGISTRY_H

#include <map>
#include <string>
#include <vector>
#include "Car.h"

// Реєстр автомобілів. Зберігання в std::map (ключ - держномер),
// що дає пошук за номером за O(log n).
class CarRegistry {
public:
    bool addCar(const Car& car);                        // false, якщо номер вже є
    Car* findByPlate(const std::string& plate);         // nullptr, якщо не знайдено
    std::vector<const Car*> findByOwner(const std::string& namePart) const;
    void printAll() const;
    size_t size() const { return cars.size(); }

private:
    std::map<std::string, Car> cars;
};

#endif
