#include "ShrubberyCreationForm.hpp"
#include <fstream>
#include <stdexcept>

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target)
	: AForm("ShrubberyCreationForm", 145, 137), _target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &o)
	: AForm(o), _target(o._target)
{
}

ShrubberyCreationForm &ShrubberyCreationForm::operator=(
	const ShrubberyCreationForm &o)
{
	if (this != &o)
		AForm::operator=(o);
	return *this;
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

const std::string &ShrubberyCreationForm::getTarget() const
{
	return _target;
}

void ShrubberyCreationForm::executeAction() const
{
	std::ofstream file((_target + "_shrubbery").c_str());
	if (!file)
		throw std::runtime_error("could not create shrubbery file");
	file << "       *\n      ***\n     *****\n    *******\n   *********\n      |||\n";
	if (!file)
		throw std::runtime_error("could not write shrubbery file");
}
