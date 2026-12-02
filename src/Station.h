#ifndef STATION_H
#define STATION_H

#include <queue>
#include <string>
#include "CarRegistry.h"
#include "Schedule.h"

// Станція техогляду: керує проходженням автомобіля по етапах
class Station {
public:
    Station(Schedule& schedule, CarRegistry& registry);

    // Прибуття авто: перевірка запису і документів, постановка в чергу
    bool arrive(const std::string& plate, bool hasRegistration,
                const std::string& licenseNumber, std::string& error);

    // Прийом наступного авто з черги на лінію
    Appointment* acceptNext(std::string& error);

    // Перевірка за пунктами (лише для авто на етапі "Прийнято")
    Appointment* runChecks(const std::string& plate, std::string& error);

    // Рішення за результатами перевірки: допуск або відмова
    Appointment* decide(const std::string& plate, bool& approved, std::string& error);

    void printQueue() const;
    size_t queueSize() const { return arrivals.size(); }

private:
    Schedule& schedule;
    CarRegistry& registry;
    std::queue<int> arrivals;   // черга прибулих (номери записів), FIFO
};

#endif
