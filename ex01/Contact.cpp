#include "PhoneBook.hpp"

std::string Contact::getFirstName() const {
	return firstName;
}
std::string Contact::getLastName() const {
	return lastName;
}
std::string Contact::getNickname() const {
	return nickname;
}
std::string Contact::getPhoneNumber() const {
	return phoneNumber;
}
std::string Contact::getDarkSecret() const {
	return darkSecret;
}
void Contact::setFirstName(const std::string& firstName) {
	this->firstName = firstName;
}
void Contact::setLastName(const std::string& lastName) {
	this->lastName = lastName;
}
void Contact::setNickname(const std::string& nickname) {
	this->nickname = nickname;
}
void Contact::setPhoneNumber(const std::string& phoneNumber) {
	this->phoneNumber = phoneNumber;
}
void Contact::setDarkSecret(const std::string& darkSecret) {
	this->darkSecret = darkSecret;
}