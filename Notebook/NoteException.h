#pragma once

class NoteException {
private:
    const char* message;
public:
    NoteException(const char* msg);
    const char* what() const;
};
