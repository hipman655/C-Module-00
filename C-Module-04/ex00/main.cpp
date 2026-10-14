#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongCat.hpp"

int main()
{
    std::cout << "==== Subject test (correct polymorphism) ====" << std::endl;
    const Animal *meta = new Animal();
    const Animal *j = new Dog();
    const Animal *i = new Cat();

    std::cout << j->getType() << std::endl;
    std::cout << i->getType() << std::endl;
    i->makeSound();
    j->makeSound();
    meta->makeSound();

    delete meta;
    delete j;
    delete i;

    std::cout << std::endl;
    std::cout << "==== Wrong polymorphism demo ====" << std::endl;
    const WrongAnimal *wrongMeta = new WrongAnimal();
    const WrongAnimal *wrongCatAsAnimal = new WrongCat();

    std::cout << wrongCatAsAnimal->getType() << std::endl;
    wrongCatAsAnimal->makeSound();
    wrongMeta->makeSound();

    delete wrongMeta;
    delete wrongCatAsAnimal;

    std::cout << std::endl;
    std::cout << "==== Stack object tests ====" << std::endl;
    Dog stackDog;
    Cat stackCat;
    Animal *zoo[2] = {&stackDog, &stackCat};

    for (int idx = 0; idx < 2; ++idx)
    {
        std::cout << zoo[idx]->getType() << ": ";
        zoo[idx]->makeSound();
    }

    return 0;
}