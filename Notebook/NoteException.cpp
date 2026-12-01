#include "NoteException.h"
#include <iostream>
using namespace std;

NoteException::NoteException(const char* msg) {
    message = msg;
    cout << "NoteException: constructor\n";
}

const char* NoteException::what() const {
    return message;
}
