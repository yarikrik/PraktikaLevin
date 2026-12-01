#ifndef CAR_H
#define CAR_H

#include <string>
#include "Owner.h"

// Автомобіль, що проходить техогляд
class Car {
public:
    Car() = default;
    Car(const std::string& plate, const std::string& brand,
        const std::string& model, int year, const std::string& vin,
        const Owner& owner);

    const std::string& getPlate() const { return plate; }
    const std::string& getBrand() const { return brand; }
    const std::string& getModel() const { return model; }
    int getYear() const { return year; }
    const std::string& getVin() const { return vin; }
    const Owner& getOwner() const { return owner; }

    void print() const;

    // Перевірки коректності даних
    static bool isValidYear(int year);
    static bool isValidVin(const std::string& vin);
    static std::string normalizePlate(const std::string& plate);

private:
    std::string plate;  // держномер, напр. BH1234AA
    std::string brand;
    std::string model;
    int year = 0;
    std::string vin;    // 17 символів
    Owner owner;
};

#endif
