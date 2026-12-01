#include "Car.h"
#include <cctype>
#include <iostream>

Car::Car(const std::string& plate, const std::string& brand,
         const std::string& model, int year, const std::string& vin,
         const Owner& owner)
    : plate(normalizePlate(plate)), brand(brand), model(model),
      year(year), vin(vin), owner(owner) {}

void Car::print() const {
    std::cout << "[" << plate << "] " << brand << " " << model
              << " (" << year << "), VIN: " << vin << "\n";
    owner.print();
}

bool Car::isValidYear(int year) {
    return year >= 1950 && year <= 2026;
}

bool Car::isValidVin(const std::string& vin) {
    if (vin.size() != 17) return false;
    for (char c : vin) {
        if (!std::isalnum(static_cast<unsigned char>(c))) return false;
        // У VIN не використовуються літери I, O, Q
        char u = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        if (u == 'I' || u == 'O' || u == 'Q') return false;
    }
    return true;
}

// Прибирає пробіли та переводить номер у верхній регістр
std::string Car::normalizePlate(const std::string& plate) {
    std::string result;
    for (char c : plate) {
        if (c == ' ' || c == '-') continue;
        result += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return result;
}
