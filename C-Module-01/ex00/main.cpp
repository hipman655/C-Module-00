#include "Zombie.hpp"

int main(){
	Zombie* heapZombie = newZombie("heapZombie");
	heapZombie->announce();
	delete heapZombie;	
	randomChump("randomChump");
	Zombie stackZombie("stackZombie");
	stackZombie.announce();
	return 0;
}