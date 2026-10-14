#include "ClapTrap.hpp"

int main()
{
    ClapTrap clap("Unit-01");

    clap.attack("training dummy");
    clap.takeDamage(3);
    clap.beRepaired(2);
    clap.takeDamage(20);
    clap.attack("another target");

    return 0;
}