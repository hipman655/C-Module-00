#include "Intern.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <iostream>

namespace
{
	typedef AForm *(*FormCreator)(const std::string &);

	AForm *createShrubbery(const std::string &target)
	{
		return new ShrubberyCreationForm(target);
	}

	AForm *createRobotomy(const std::string &target)
	{
		return new RobotomyRequestForm(target);
	}

	AForm *createPardon(const std::string &target)
	{
		return new PresidentialPardonForm(target);
	}
}

Intern::Intern(){}

Intern::Intern(const Intern &){}

Intern &Intern::operator=(const Intern &)
{
	return *this;
}

Intern::~Intern(){}

AForm *Intern::makeForm(const std::string &formName, const std::string &target) const
{
	static const char *names[] = {
		"shrubbery creation", "robotomy request", "presidential pardon"};
	static FormCreator creators[] = {
		createShrubbery, createRobotomy, createPardon};
	for (int i = 0; i < 3; ++i)
	{
		if (formName == names[i])
		{
			std::cout << "Intern creates " << formName << std::endl;
			return creators[i](target);
		}
	}
	throw UnknownFormException();
}

const char *Intern::UnknownFormException::what() const throw()
{
	return "unknown form name";
}
