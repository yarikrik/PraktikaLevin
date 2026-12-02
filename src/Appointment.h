#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <list>
#include <stack>
#include <string>
#include "Date.h"
#include "Defect.h"

// Етапи процесу техогляду (строго послідовні)
enum class Stage {
    Booked,     // записано
    Arrived,    // прибув, у черзі
    Accepted,   // прийнято на лінію
    Checked,    // перевірку проведено
    Approved,   // допущено
    Rejected,   // відмовлено
    Issued,     // документ видано
    Cancelled   // запис скасовано
};

// Запис автомобіля на техогляд
class Appointment {
public:
    Appointment(int id, const std::string& plate, const Date& date, int slot,
                bool repeat = false);

    int getId() const { return id; }
    const std::string& getPlate() const { return plate; }
    const Date& getDate() const { return date; }
    int getSlot() const { return slot; }
    Stage getStage() const { return stage; }
    bool isRepeat() const { return repeat; }

    bool isActive() const;                    // запис ще не завершено
    bool canMoveTo(Stage next) const;         // чи дозволений перехід
    bool moveTo(Stage next);                  // false, якщо перехід заборонений

    std::list<Defect>& getDefects() { return defects; }
    const std::list<Defect>& getDefects() const { return defects; }

    void print() const;
    void printHistory() const;
    void printDefects() const;
    static std::string stageName(Stage s);

private:
    int id;
    std::string plate;
    Date date;
    int slot;                                 // індекс часового слоту
    bool repeat;                              // повторний огляд після відмови
    Stage stage = Stage::Booked;
    std::stack<std::string> history;          // журнал етапів (останній зверху)
    std::list<Defect> defects;                // виявлені несправності
};

#endif
