#include "HumanA.hpp"

HumanA::HumanA(std::string name, Weapon& weapon) : _name(name), _weapon(weapon) {
	std::cout << "Human Cloned: " << _name << ", with Weapon: " << _weapon.getType() << std::endl;
}

HumanA::~HumanA(){
	std::cout << "Human Erased: " << _name<< std::endl;
}

void HumanA::attack(){
	std::cout << _name << " attacks with " << _weapon.getType() << std::endl;
}

