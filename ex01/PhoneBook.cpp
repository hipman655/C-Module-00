#include "PhoneBook.hpp"
PhoneBook::PhoneBook() : contactCount(0) {}
PhoneBook::~PhoneBook() {} 

static void printcolumn(const std::string& str) {
    if (str.length() > 10)
        std::cout << str.substr(0, 9) << ".";
    else {
        std::cout << str;
        for (size_t i = str.length(); i < 10; ++i)
            std::cout << " ";
    }
}

void PhoneBook::addContact() {
    Contact& newContact = (contactCount >= maxContacts) ? contacts[0] : contacts[contactCount];
    std::string input;

    do {
        std::cout << "Enter First Name: ";
        std::getline(std::cin, input);
        if (input.empty())
            std::cout << "Empty First Name is not allowed." << std::endl;
    } while (input.empty());
    newContact.setFirstName(input);

    do {
        std::cout << "Enter Last Name: ";
        std::getline(std::cin, input);
        if (input.empty())
            std::cout << "Empty Last Name is not allowed." << std::endl;
    } while (input.empty());
    newContact.setLastName(input);

    do {
        std::cout << "Enter Nickname: ";
        std::getline(std::cin, input);
        if (input.empty())
            std::cout << "Empty Nickname is not allowed." << std::endl;
    } while (input.empty());
    newContact.setNickname(input);

    do {
        std::cout << "Enter Phone Number: ";
        std::getline(std::cin, input);
        if (input.empty())
            std::cout << "Empty Phone Number is not allowed." << std::endl;
    } while (input.empty());
    newContact.setPhoneNumber(input);

    do {
        std::cout << "Enter Darkest Secret: ";
        std::getline(std::cin, input);
        if (input.empty())
            std::cout << "Empty Darkest Secret is not allowed." << std::endl;
    } while (input.empty());
    newContact.setDarkestSecret(input);

    contactCount++;
    std::cout << "Contact added successfully!" << std::endl;
}

void PhoneBook::searchContact() {
    if (contactCount == 0) {
        std::cout << "No contacts available." << std::endl;
        return;
    }

    std::cout << "Index     |First Name|Last Name |Nickname  " << std::endl;
    std::cout << "-------------------------------------------" << std::endl;
    for (int i = 0; i < contactCount; ++i) {
        std::cout << i + 1 << "         |";
        printcolumn(contacts[i].getFirstName());
        std::cout << "|";
        printcolumn(contacts[i].getLastName());
        std::cout << "|";
        printcolumn(contacts[i].getNickname());
        std::cout << std::endl;
    }

    std::cout << "Enter the index of the contact to view details: ";
    int index;
    std::cin >> index;
    std::cin.ignore(); // Clear newline character from input buffer

    if (index < 1 || index > contactCount) {
        std::cout << "Invalid index." << std::endl;
        return;
    }

    const Contact& contact = contacts[index - 1];
    std::cout << "First Name: " << contact.getFirstName() << std::endl;
    std::cout << "Last Name: " << contact.getLastName() << std::endl;
    std::cout << "Nickname: " << contact.getNickname() << std::endl;
    std::cout << "Phone Number: " << contact.getPhoneNumber() << std::endl;
    std::cout << "Darkest Secret: " << contact.getDarkestSecret() << std::endl;
} 


