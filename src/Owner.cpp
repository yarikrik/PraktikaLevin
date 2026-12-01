#include "Owner.h"
#include <iostream>

Owner::Owner(const std::string& fullName, const std::string& phone,
             const std::string& license)
    : fullName(fullName), phone(phone), license(license) {}

void Owner::print() const {
    std::cout << "  Власник: " << fullName
              << ", тел. " << phone
              << ", посвідчення " << license << "\n";
}
