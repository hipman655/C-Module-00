#include "FragTrap.hpp"
#include "ScavTrap.hpp"

int main()
{
    ClapTrap clap("Base");

    clap.attack("dummy");
    clap.takeDamage(5);
    clap.beRepaired(3);

    {
        ScavTrap scav("Guardian");

        scav.attack("intruder");
        scav.guardGate();
    }

    {
        FragTrap frag("Champion");

        frag.attack("target practice");
        frag.highFivesGuys();
    }

    return 0;
}