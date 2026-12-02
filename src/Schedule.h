#ifndef SCHEDULE_H
#define SCHEDULE_H

#include <array>
#include <map>
#include <string>
#include <vector>
#include "Appointment.h"
#include "Date.h"

// Результат спроби запису
enum class BookingResult {
    Ok,
    DateInPast,
    Sunday,
    BadSlot,
    SlotBusy,
    AlreadyBooked
};

// Розклад станції техогляду: одна лінія, 8 слотів на день (09:00 - 16:00).
// Для кожної дати зберігається масив слотів з номером запису (0 - вільно).
class Schedule {
public:
    static const int SLOTS = 8;
    static std::string slotTime(int slot);

    BookingResult book(const std::string& plate, const Date& date, int slot, int& newId);
    bool cancel(int id);                         // false, якщо запис не знайдено або вже не на етапі "Записано"
    Appointment* findById(int id);
    Appointment* findActiveByPlate(const std::string& plate);

    int countVisits(const std::string& plate) const;   // кількість візитів (без скасованих)
    bool hasRejection(const std::string& plate) const;

    void printDay(const Date& date) const;
    void printStatistics() const;
    void printAll() const;                       // відсортовано за датою і часом

    static std::string resultMessage(BookingResult r);

private:
    std::vector<Appointment> appointments;
    std::map<Date, std::array<int, SLOTS>> days;
    int nextId = 1;
};

#endif
