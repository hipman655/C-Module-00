#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <exception>

Base*   generate(void)
{
    int pick = std::rand() % 3;

    if (pick == 0)
    {
        std::cout << "generate(): created an A" << std::endl;
        return new A();
    }
    if (pick == 1)
    {
        std::cout << "generate(): created a B" << std::endl;
        return new B();
    }
    std::cout << "generate(): created a C" << std::endl;
    return new C();
}

void    identify(Base* p)
{
    if (dynamic_cast<A*>(p))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknown" << std::endl;
}

void    identify(Base& p)
{
    try
    {
        (void)dynamic_cast<A&>(p);
        std::cout << "A" << std::endl;
        return;
    }
    catch (std::exception&) {}

    try
    {
        (void)dynamic_cast<B&>(p);
        std::cout << "B" << std::endl;
        return;
    }
    catch (std::exception&) {}

    try
    {
        (void)dynamic_cast<C&>(p);
        std::cout << "C" << std::endl;
        return;
    }
    catch (std::exception&) {}

    std::cout << "Unknown" << std::endl;
}

int main()
{
    std::srand(std::time(NULL));

    std::cout << "========== Random Objects: Pointer vs Reference ==========\n";
    for (int i = 1; i <= 5; i++)
    {
        std::cout << "\n--- Round " << i << " ---" << std::endl;
        Base*   obj = generate();

        std::cout << "identify(Base*) : ";
        identify(obj);
        std::cout << "identify(Base&) : ";
        identify(*obj);

        delete obj;
    }


    std::cout << "\n========== Known Objects (no randomness) ==========\n";
    {
        A   a;
        B   b;
        C   c;

        std::cout << "a -> pointer: "; identify(&a);
        std::cout << "a -> reference: "; identify(a);
        std::cout << "b -> pointer: "; identify(&b);
        std::cout << "b -> reference: "; identify(b);
        std::cout << "c -> pointer: "; identify(&c);
        std::cout << "c -> reference: "; identify(c);
    }


    std::cout << "\n========== Edge Case: Plain Base (not A, B or C) ==========\n";
    {
        Base    plain;

        std::cout << "pointer: "; identify(&plain);
        std::cout << "reference: "; identify(plain);
    }


    std::cout << "\n========== Edge Case: NULL Pointer ==========\n";
    {
        Base*   nothing = NULL;

        std::cout << "pointer: "; identify(nothing);
    }

    return 0;
}
