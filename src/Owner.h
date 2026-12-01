#ifndef OWNER_H
#define OWNER_H

#include <string>

// Власник автомобіля
class Owner {
public:
    Owner() = default;
    Owner(const std::string& fullName, const std::string& phone,
          const std::string& license);

    const std::string& getFullName() const { return fullName; }
    const std::string& getPhone() const { return phone; }
    const std::string& getLicense() const { return license; }

    void print() const;

private:
    std::string fullName;  // ПІБ
    std::string phone;     // телефон
    std::string license;   // номер посвідчення водія
};

#endif
