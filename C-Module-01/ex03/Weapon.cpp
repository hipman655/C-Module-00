#include "Weapon.hpp"

Weapon::Weapon(std::string type) : _type(type) {
	std::cout << "Weapon constructed: " << _type << std::endl;
}

Weapon::~Weapon() {
	std::cout << "Weapon destroyed: " << _type << std::endl;
}

const std::string& Weapon::getType() const {
	return _type;
}

void Weapon::setType(std::string type){
	_type = type;
}


