#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"

int main()
{
    std::cout << "==== Test 1: Array of animals (half Dog, half Cat) ====" << std::endl;
    const Animal *zoo[4];

    zoo[0] = new Dog();
    zoo[1] = new Cat();
    zoo[2] = new Dog();
    zoo[3] = new Cat();

    std::cout << std::endl;
    std::cout << "==== Test 2: Making sounds ====" << std::endl;
    for (int i = 0; i < 4; ++i)
    {
        std::cout << zoo[i]->getType() << ": ";
        zoo[i]->makeSound();
    }

    std::cout << std::endl;
    std::cout << "==== Test 3: Cleanup through Animal pointers ====" << std::endl;
    for (int i = 0; i < 4; ++i)
    {
        delete zoo[i];
    }

    std::cout << std::endl;
    std::cout << "==== Test 4: Copy constructor and assignment tests ====" << std::endl;
    Dog dog1;
    Dog dog2 = dog1;
    Dog dog3;
    dog3 = dog1;

    std::cout << std::endl;
    std::cout << "==== Test 5: Copy and assignment with cat ====" << std::endl;
    Cat cat1;
    Cat cat2 = cat1;
    Cat cat3;
    cat3 = cat1;

    return 0;
}
