#include "PhoneBook.hpp"

PhoneBook::PhoneBook() : contactCount(0) {}

void makecolumn(std::string str) {
	if (str.length() > 10) {
		std::cout << str.substr(0, 9) << ".";
	} 
	else {
		std::cout << str << std::string(10 - str.length(), ' ');
	}
}

void PhoneBook::addContact() {
	if (contactCount < 8) {
		std::string firstName, lastName, nickname, phoneNumber, darkSecret;

		do {
			std::cout << "Enter first name: ";
			std::getline(std::cin, firstName);
			if (firstName.empty())
				std::cout << "First name cannot be empty. Contact not added." << std::endl;
		} while (firstName.empty());
		do {
			std::cout << "Enter last name: ";
			std::getline(std::cin, lastName);
			if (lastName.empty())
				std::cout << "Last name cannot be empty. Contact not added." << std::endl;
		} while (lastName.empty());
		do {
			std::cout << "Enter nickname: ";
			std::getline(std::cin, nickname);
			if (nickname.empty())
				std::cout << "Nickname cannot be empty. Contact not added." << std::endl;
		} while (nickname.empty());
		do {
			std::cout << "Enter phone number: ";
			std::getline(std::cin, phoneNumber);
			if (phoneNumber.empty())
				std::cout << "Phone number cannot be empty. Contact not added." << std::endl;
		} while (phoneNumber.empty());
		do {
			std::cout << "Enter dark secret: ";
			std::getline(std::cin, darkSecret);
			if (darkSecret.empty())
				std::cout << "Dark secret cannot be empty. Contact not added." << std::endl;
		} while (darkSecret.empty());

			contacts[contactCount].setFirstName(firstName);
			contacts[contactCount].setLastName(lastName);
			contacts[contactCount].setNickname(nickname);
			contacts[contactCount].setPhoneNumber(phoneNumber);
			contacts[contactCount].setDarkSecret(darkSecret);

			contactCount++;
	} 
	else {
		std::cout << "Phone book is full. Cannot add more contacts." << std::endl;
	}
}

void PhoneBook::searchContact() const {
	if (contactCount == 0) {
		std::cout << "Phone book is empty. No contacts to display." << std::endl;
		return;
	}

	std::cout << "Index     |First Name|Last Name |Nickname  " << std::endl;
	std::cout << "--------------------------------------------" << std::endl;

	for (int i = 0; i < contactCount; i++) {
		std::cout << i + 1 << "         |";
		makecolumn(contacts[i].getFirstName());
		std::cout << "|";
		makecolumn(contacts[i].getLastName());
		std::cout << "|";
		makecolumn(contacts[i].getNickname());
		std::cout << std::endl;
	}
}


