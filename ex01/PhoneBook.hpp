#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP
#include <iostream>
#include "Contact.hpp"

class PhoneBook {
public: 
    PhoneBook();
    ~PhoneBook();
    void addContact();
    void searchContact();
private:
    static const int maxContacts = 8;
    Contact contacts[maxContacts];
    int contactCount;
};
#endif

