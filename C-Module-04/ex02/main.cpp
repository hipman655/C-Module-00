#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"

int main()
{
    std::cout << "==== Test 1: Cannot instantiate abstract Animal ====" << std::endl;
    std::cout << "(Trying to create Animal would cause compile error - see comment)" << std::endl;
    std::cout << "// const Animal *a = new Animal(); // This won't compile!" << std::endl;

    std::cout << std::endl;
    std::cout << "==== Test 2: Array of animals (half Dog, half Cat) ====" << std::endl;
    const Animal *zoo[4];

    zoo[0] = new Dog();
    zoo[1] = new Cat();
    zoo[2] = new Dog();
    zoo[3] = new Cat();

    std::cout << std::endl;
    std::cout << "==== Test 3: Making sounds through abstract base class ====" << std::endl;
    for (int i = 0; i < 4; ++i)
    {
        std::cout << zoo[i]->getType() << ": ";
        zoo[i]->makeSound();
    }

    std::cout << std::endl;
    std::cout << "==== Test 4: Cleanup through Animal pointers ====" << std::endl;
    for (int i = 0; i < 4; ++i)
    {
        delete zoo[i];
    }

    std::cout << std::endl;
    std::cout << "==== Test 5: Copy and assignment operations ====" << std::endl;
    Dog dog1;
    Dog dog2 = dog1;
    Dog dog3;
    dog3 = dog1;

    Cat cat1;
    Cat cat2 = cat1;
    Cat cat3;
    cat3 = cat1;

    std::cout << std::endl;
    std::cout << "==== Cleanup at program end ====" << std::endl;

    return 0;
}
