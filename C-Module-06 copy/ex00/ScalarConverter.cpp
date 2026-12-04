#include "ScalarConverter.hpp"
#include <cstdlib>
#include <cerrno>
#include <cmath>
#include <limits>
#include <iomanip>
#include <cctype>

enum e_type
{
    CHAR,
    INT,
    FLOAT,
    DOUBLE,
    INVALID
};


ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter& copy)
{
    (void)copy;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& copy)
{
    (void)copy;
    return *this;
}

ScalarConverter::~ScalarConverter() {}


static bool isChar(const std::string& literal)
{
    if (literal.length() == 1 && !std::isdigit(static_cast<unsigned char>(literal[0])))
        return true;
    if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'')
        return true;
    return false;
}

static bool isInt(const std::string& literal)
{
    size_t  i = 0;

    if (literal[i] == '+' || literal[i] == '-')
        i++;
    if (i == literal.length())
        return false;
    for (; i < literal.length(); i++)
    {
        if (!std::isdigit(static_cast<unsigned char>(literal[i])))
            return false;
    }
    return true;
}

static bool isDouble(const std::string& literal)
{
    size_t  i = 0;
    int     dots = 0;
    int     digits = 0;

    if (literal[i] == '+' || literal[i] == '-')
        i++;
    for (; i < literal.length(); i++)
    {
        if (std::isdigit(static_cast<unsigned char>(literal[i])))
            digits++;
        else if (literal[i] == '.')
            dots++;
        else
            return false;
    }
    return (dots == 1 && digits > 0);
}

static bool isFloat(const std::string& literal)
{
    if (literal.length() < 2 || literal[literal.length() - 1] != 'f')
        return false;
    return isDouble(literal.substr(0, literal.length() - 1));
}

static e_type detectType(const std::string& literal)
{
    if (literal.empty())
        return INVALID;
    if (literal == "nanf" || literal == "+inff" || literal == "-inff" || literal == "inff")
        return FLOAT;
    if (literal == "nan" || literal == "+inf" || literal == "-inf" || literal == "inf")
        return DOUBLE;
    if (isChar(literal))
        return CHAR;
    if (isInt(literal))
        return INT;
    if (isFloat(literal))
        return FLOAT;
    if (isDouble(literal))
        return DOUBLE;
    return INVALID;
}


static bool isNan(double value)
{
    return (value != value);
}

static bool isInf(double value)
{
    return (value == std::numeric_limits<double>::infinity()
        || value == -std::numeric_limits<double>::infinity());
}

static void printNumber(double value, int precision)
{
    if (value == std::floor(value) && std::fabs(value) < 1e16)
        std::cout << std::fixed << std::setprecision(1) << value;
    else
        std::cout << std::setprecision(precision) << value;
    std::cout.unsetf(std::ios::fixed);
}

static void printChar(double value)
{
    std::cout << "char: ";
    if (isNan(value) || isInf(value) || value < 0 || value > 127)
        std::cout << "impossible" << std::endl;
    else if (!std::isprint(static_cast<int>(value)))
        std::cout << "Non displayable" << std::endl;
    else
        std::cout << "'" << static_cast<char>(value) << "'" << std::endl;
}

static void printInt(double value)
{
    std::cout << "int: ";
    if (isNan(value) || isInf(value)
        || value < static_cast<double>(std::numeric_limits<int>::min())
        || value > static_cast<double>(std::numeric_limits<int>::max()))
        std::cout << "impossible" << std::endl;
    else
        std::cout << static_cast<int>(value) << std::endl;
}

static void printFloat(double value)
{
    std::cout << "float: ";
    if (isNan(value))
        std::cout << "nan";
    else if (isInf(value))
        std::cout << (value > 0 ? "+inf" : "-inf");
    else if (std::fabs(value) > std::numeric_limits<float>::max())
    {
        std::cout << "impossible" << std::endl;
        return;
    }
    else
        printNumber(static_cast<float>(value), 7);
    std::cout << "f" << std::endl;
}

static void printDouble(double value)
{
    std::cout << "double: ";
    if (isNan(value))
        std::cout << "nan";
    else if (isInf(value))
        std::cout << (value > 0 ? "+inf" : "-inf");
    else
        printNumber(value, 15);
    std::cout << std::endl;
}

static void printConversions(double value)
{
    printChar(value);
    printInt(value);
    printFloat(value);
    printDouble(value);
}

static void printImpossible()
{
    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    std::cout << "float: impossible" << std::endl;
    std::cout << "double: impossible" << std::endl;
}

static bool doubleOverflow(double value)
{
    return (errno == ERANGE && isInf(value));
}


void ScalarConverter::convert(const std::string& literal)
{
    e_type  type = detectType(literal);

    if (type == CHAR)
    {
        char    c = (literal.length() == 3) ? literal[1] : literal[0];

        printConversions(static_cast<double>(c));
    }
    else if (type == INT)
    {
        errno = 0;
        double  check = std::strtod(literal.c_str(), NULL);

        if (doubleOverflow(check))
        {
            printImpossible();
            return;
        }
        if (check < std::numeric_limits<int>::min() || check > std::numeric_limits<int>::max())
        {
            printConversions(check);
            return;
        }
        int     n = static_cast<int>(check);

        printConversions(static_cast<double>(n));
    }
    else if (type == FLOAT)
    {
        errno = 0;
        double  check = std::strtod(literal.c_str(), NULL);

        if (doubleOverflow(check))
        {
            printImpossible();
            return;
        }
        if (!isNan(check) && !isInf(check)
            && std::fabs(check) <= std::numeric_limits<float>::max())
            check = static_cast<double>(static_cast<float>(check));
        printConversions(check);
    }
    else if (type == DOUBLE)
    {
        errno = 0;
        double  d = std::strtod(literal.c_str(), NULL);
        if (doubleOverflow(d))
        {
            printImpossible();
            return;
        }
        printConversions(d);
    }
    else
        printImpossible();
}
