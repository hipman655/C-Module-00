#include "HumanB.hpp"

HumanB::HumanB(std::string name) : _name(name){
	std::cout << "Human Cloned: " << _name << std::endl;
}

HumanB::~HumanB(){
	std::cout << "Human Erased: " << _name<< std::endl;
}

void HumanB::setWeapon(Weapon& weapon){
	_weapon = &weapon;
	std::cout << _name << " has been armed with: " << _weapon->getType() << std::endl;
}

void HumanB::attack(){
	if (_weapon)
		std::cout << _name << " attacks with " << _weapon->getType() << std::endl;
	else
		std::cout << _name << " has no weapon!" << std::endl;
}