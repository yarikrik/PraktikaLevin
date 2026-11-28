#ifndef MENU_H
#define MENU_H

// Головне консольне меню програми
class Menu {
public:
    void run();

private:
    void printMenu() const;
    int readChoice() const;
    void notImplemented() const;
};

#endif
