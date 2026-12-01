#pragma once
#include <iostream>

class NOTE {
private:
    char* surname;       // фамилия (динамическая строка)
    char* name;          // имя (динамическая строка)
    char* phone;         // номер телефона (динамическая строка)
    int birthday[3];     // день рождения: [0] - день, [1] - месяц, [2] - год

    static void checkText(const char* t, const char* emptyMessage);
    static void checkPhone(const char* p);
    static void checkDate(int d, int m, int y);
public:
    NOTE();
    NOTE(const char* s, const char* n, const char* ph, int d, int m, int y);
    NOTE(const NOTE& other);
    ~NOTE();
    NOTE& operator=(const NOTE& other);

    const char* getSurname() const;
    void setSurname(const char* s);
    const char* getName() const;
    void setName(const char* n);
    const char* getPhone() const;
    void setPhone(const char* p);
    const int* getBirthday() const;
    void setBirthday(int d, int m, int y);
    void set(const char* s, const char* n, const char* ph, int d, int m, int y);

    bool operator<(const NOTE& other) const;
};

std::istream& operator>>(std::istream& in, NOTE& note);
std::ostream& operator<<(std::ostream& out, const NOTE& note);
