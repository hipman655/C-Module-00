#include "AForm.hpp"
#include "Bureaucrat.hpp"

AForm::AForm(const std::string &name, int signGrade, int executeGrade)
	: _name(name), _signed(false), _signGrade(signGrade),
	  _executeGrade(executeGrade)
{
	if (signGrade < 1 || executeGrade < 1)
		throw GradeTooHighException();
	if (signGrade > 150 || executeGrade > 150)
		throw GradeTooLowException();
}

AForm::AForm(const AForm &o): _name(o._name), _signed(o._signed), _signGrade(o._signGrade), _executeGrade(o._executeGrade){}

AForm &AForm::operator=(const AForm &o)
{
	if (this != &o)
		_signed = o._signed;
	return *this;
}

AForm::~AForm(){}

const std::string &AForm::getName() const
{
	return _name;
}

bool AForm::isSigned() const
{
	return _signed;
}

int AForm::getSignGrade() const
{
	return _signGrade;
}

int AForm::getExecuteGrade() const
{
	return _executeGrade;
}

void AForm::beSigned(const Bureaucrat &b)
{
	if (b.getGrade() > _signGrade)
		throw GradeTooLowException();
	_signed = true;
}

void AForm::execute(const Bureaucrat &b) const
{
	if (!_signed)
		throw FormNotSignedException();
	if (b.getGrade() > _executeGrade)
		throw GradeTooLowException();
	executeAction();
}

const char *AForm::GradeTooHighException::what() const throw()
{
	return "form grade is too high";
}

const char *AForm::GradeTooLowException::what() const throw()
{
	return "form grade is too low";
}

const char *AForm::FormNotSignedException::what() const throw()
{
	return "form is not signed";
}

std::ostream &operator<<(std::ostream &os, const AForm &f)
{
	return os << "Form " << f.getName() << ", signed: "
			  << (f.isSigned() ? "yes" : "no")
			  << ", sign grade: " << f.getSignGrade()
			  << ", execute grade: " << f.getExecuteGrade() << ".";
}
