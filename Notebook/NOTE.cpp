#include "NOTE.h"
#include "NoteException.h"
#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

// Создаёт в динамической памяти копию строки
static char* copyText(const char* src) {
    char* p = new char[strlen(src) + 1];
    strcpy_s(p, strlen(src) + 1, src);
    return p;
}

void NOTE::checkText(const char* t, const char* emptyMessage) {
    if (t == nullptr || t[0] == '\0')
        throw NoteException(emptyMessage);
    if (strlen(t) > 100)
        throw NoteException("Text is too long (maximum is 100 characters)");
}

void NOTE::checkPhone(const char* p) {
    if (p == nullptr || p[0] == '\0')
        throw NoteException("Phone number must not be empty");
    int i = (p[0] == '+') ? 1 : 0;
    int digits = 0;
    for (; p[i] != '\0'; i++) {
        if (p[i] < '0' || p[i] > '9')
            throw NoteException("Phone number may contain only digits and a leading '+'");
        digits++;
    }
    if (digits < 5 || digits > 15)
        throw NoteException("Phone number must contain from 5 to 15 digits");
}

void NOTE::checkDate(int d, int m, int y) {
    if (y < 1900 || y > 2100)
        throw NoteException("Year must be from 1900 to 2100");
    if (m < 1 || m > 12)
        throw NoteException("Month must be from 1 to 12");
    int days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    int maxDay = days[m - 1];
    if (m == 2 && leap)
        maxDay = 29;
    if (d < 1 || d > maxDay)
        throw NoteException("This day does not exist in the given month");
}

NOTE::NOTE() {
    surname = copyText("");
    name = copyText("");
    phone = copyText("");
    birthday[0] = 0;
    birthday[1] = 0;
    birthday[2] = 0;
    cout << "NOTE: constructor without parameters\n";
}

NOTE::NOTE(const char* s, const char* n, const char* ph, int d, int m, int y) {
    checkText(s, "Surname must not be empty");
    checkText(n, "Name must not be empty");
    checkPhone(ph);
    checkDate(d, m, y);
    surname = copyText(s);
    name = copyText(n);
    phone = copyText(ph);
    birthday[0] = d;
    birthday[1] = m;
    birthday[2] = y;
    cout << "NOTE: constructor with parameters\n";
}

NOTE::NOTE(const NOTE& other) {
    surname = copyText(other.surname);
    name = copyText(other.name);
    phone = copyText(other.phone);
    for (int i = 0; i < 3; i++)
        birthday[i] = other.birthday[i];
    cout << "NOTE: copy constructor\n";
}

NOTE::~NOTE() {
    delete[] surname;
    delete[] name;
    delete[] phone;
    cout << "NOTE: destructor\n";
}

NOTE& NOTE::operator=(const NOTE& other) {
    if (this == &other)
        return *this;
    char* s = copyText(other.surname);
    char* n = copyText(other.name);
    char* p = copyText(other.phone);
    delete[] surname;
    delete[] name;
    delete[] phone;
    surname = s;
    name = n;
    phone = p;
    for (int i = 0; i < 3; i++)
        birthday[i] = other.birthday[i];
    cout << "NOTE: assignment operator\n";
    return *this;
}

const char* NOTE::getSurname() const {
    return surname;
}

void NOTE::setSurname(const char* s) {
    checkText(s, "Surname must not be empty");
    char* tmp = copyText(s);
    delete[] surname;
    surname = tmp;
}

const char* NOTE::getName() const {
    return name;
}

void NOTE::setName(const char* n) {
    checkText(n, "Name must not be empty");
    char* tmp = copyText(n);
    delete[] name;
    name = tmp;
}

const char* NOTE::getPhone() const {
    return phone;
}

void NOTE::setPhone(const char* p) {
    checkPhone(p);
    char* tmp = copyText(p);
    delete[] phone;
    phone = tmp;
}

const int* NOTE::getBirthday() const {
    return birthday;
}

void NOTE::setBirthday(int d, int m, int y) {
    checkDate(d, m, y);
    birthday[0] = d;
    birthday[1] = m;
    birthday[2] = y;
}

// Меняет все поля сразу: либо все данные верны и записываются, либо исключение и запись не меняется
void NOTE::set(const char* s, const char* n, const char* ph, int d, int m, int y) {
    checkText(s, "Surname must not be empty");
    checkText(n, "Name must not be empty");
    checkPhone(ph);
    checkDate(d, m, y);
    char* ns = copyText(s);
    char* nn = copyText(n);
    char* np = copyText(ph);
    delete[] surname;
    delete[] name;
    delete[] phone;
    surname = ns;
    name = nn;
    phone = np;
    birthday[0] = d;
    birthday[1] = m;
    birthday[2] = y;
}

// Алфавитный порядок: сначала по фамилии, при равенстве - по имени
bool NOTE::operator<(const NOTE& other) const {
    int c = strcmp(surname, other.surname);
    if (c != 0)
        return c < 0;
    return strcmp(name, other.name) < 0;
}

// Извлечение: при вводе с клавиатуры подсказки выводятся, при чтении из файла - нет
istream& operator>>(istream& in, NOTE& note) {
    char surname[256] = "";
    char name[256] = "";
    char phone[256] = "";
    int d = 0, m = 0, y = 0;
    bool fromKeyboard = (&in == &cin);

    if (fromKeyboard) cout << "Фамилия: ";
    in.width(256);
    in >> surname;
    if (fromKeyboard) cout << "Имя: ";
    in.width(256);
    in >> name;
    if (fromKeyboard) cout << "Номер телефона: ";
    in.width(256);
    in >> phone;
    if (fromKeyboard) cout << "День рождения (день месяц год через пробел): ";
    in >> d >> m >> y;

    if (!in)
        throw NoteException("Wrong input format");
    in.ignore(10000, '\n');
    note.set(surname, name, phone, d, m, y);
    return in;
}

// Вставка: фамилия имя, телефон, дата рождения в виде ДД.ММ.ГГГГ
ostream& operator<<(ostream& out, const NOTE& note) {
    const int* b = note.getBirthday();
    out << note.getSurname() << ' ' << note.getName()
        << ", тел.: " << note.getPhone() << ", дата рождения: ";
    char old = out.fill('0');
    out << setw(2) << b[0] << '.' << setw(2) << b[1] << '.' << setw(4) << b[2];
    out.fill(old);
    return out;
}
