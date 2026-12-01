#ifndef MENU_H
#define MENU_H

#include <string>
#include "CarRegistry.h"

// Головне консольне меню програми
class Menu {
public:
    void run();

private:
    CarRegistry registry;

    void printMenu() const;
    int readInt(const std::string& prompt) const;
    std::string readLine(const std::string& prompt) const;
    void notImplemented() const;

    void addCar();
    void searchCar();
};

#endif
