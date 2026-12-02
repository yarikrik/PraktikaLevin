#ifndef MENU_H
#define MENU_H

#include <string>
#include "CarRegistry.h"
#include "Schedule.h"
#include "Station.h"

// Головне консольне меню програми
class Menu {
public:
    Menu();
    void run();

private:
    CarRegistry registry;
    Schedule schedule;
    Station station;

    void printMenu() const;
    int readInt(const std::string& prompt) const;
    std::string readLine(const std::string& prompt) const;
    bool readYesNo(const std::string& prompt) const;
    bool readDate(const std::string& prompt, Date& date) const;
    void notImplemented() const;

    void addCar();
    void searchCar();
    void showDay();
    void bookInspection();
    void cancelBooking();
    void arriveCar();
    void acceptCar();
    void showAppointment();
    void inspectCar();
    void makeDecision();
};

#endif
