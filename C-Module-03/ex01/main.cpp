#include "ScavTrap.hpp"

int main()
{
    ClapTrap clap("Base");

    clap.attack("dummy");
    clap.takeDamage(4);
    clap.beRepaired(2);

    {
        ScavTrap scav("Guardian");

        scav.attack("intruder");
        scav.takeDamage(25);
        scav.beRepaired(10);
        scav.guardGate();
    }

    return 0;
}