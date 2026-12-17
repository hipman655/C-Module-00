#include "BitcoinExchange.hpp"

#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>

static std::string trim(const std::string& value)
{
	std::string::size_type first = 0;
	while (first < value.size()
		&& std::isspace(static_cast<unsigned char>(value[first])))
		++first;
	std::string::size_type last = value.size();
	while (last > first
		&& std::isspace(static_cast<unsigned char>(value[last - 1])))
		--last;
	return value.substr(first, last - first);
}

static bool parseDate(const std::string& date)
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	for (std::string::size_type i = 0; i < date.size(); ++i)
	{
		if (i != 4 && i != 7
			&& !std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	}
	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());
	if (year < 1 || month < 1 || month > 12 || day < 1)
		return false;
	static const int monthDays[] =
		{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	int maximum = monthDays[month - 1];
	if (month == 2 && (year % 400 == 0
		|| (year % 4 == 0 && year % 100 != 0)))
		maximum = 29;
	return day <= maximum;
}

static bool parseNumber(const std::string& text, double& value)
{
	if (text.empty())
		return false;
	char* end = 0;
	value = std::strtod(text.c_str(), &end);
	while (end != 0 && *end != '\0'
		&& std::isspace(static_cast<unsigned char>(*end)))
		++end;
	return end != text.c_str() && end != 0 && *end == '\0'
		&& value >= -std::numeric_limits<double>::max()
		&& value <= std::numeric_limits<double>::max();
}

BitcoinExchange::BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) :
	_rates(other._rates)
{
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
	if (this != &other)
		_rates = other._rates;
	return *this;
}

BitcoinExchange::~BitcoinExchange()
{
}

bool BitcoinExchange::loadDatabase(const std::string& path)
{
	std::ifstream file(path.c_str());
	if (!file)
	{
		std::cerr << "Error: could not open " << path << std::endl;
		return false;
	}
	std::string line;
	if (!std::getline(file, line) || trim(line) != "date,exchange_rate")
	{
		std::cerr << "Error: invalid data.csv header" << std::endl;
		return false;
	}
	while (std::getline(file, line))
	{
		if (trim(line).empty())
			continue;
		std::string::size_type comma = line.find(',');
		if (comma == std::string::npos
			|| line.find(',', comma + 1) != std::string::npos)
		{
			std::cerr << "Error: invalid row in data.csv" << std::endl;
			return false;
		}
		std::string date = trim(line.substr(0, comma));
		double rate = 0.0;
		if (!parseDate(date)
			|| !parseNumber(trim(line.substr(comma + 1)), rate)
			|| rate < 0.0)
		{
			std::cerr << "Error: invalid row in data.csv" << std::endl;
			return false;
		}
		_rates[date] = rate;
	}
	if (file.bad() || _rates.empty())
	{
		std::cerr << "Error: could not read " << path << std::endl;
		return false;
	}
	return true;
}

void BitcoinExchange::processLine(const std::string& line) const
{
	std::string::size_type separator = line.find('|');
	if (separator == std::string::npos
		|| line.find('|', separator + 1) != std::string::npos)
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return;
	}
	std::string date = trim(line.substr(0, separator));
	double amount = 0.0;
	if (!parseDate(date))
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return;
	}
	if (!parseNumber(trim(line.substr(separator + 1)), amount))
	{
		std::cerr << "Error: not a valid number." << std::endl;
		return;
	}
	if (amount < 0.0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return;
	}
	if (amount > 1000.0)
	{
		std::cerr << "Error: too large a number." << std::endl;
		return;
	}
	std::map<std::string, double>::const_iterator rate =
		_rates.upper_bound(date);
	if (rate == _rates.begin())
	{
		std::cerr << "Error: no exchange rate available for " << date
			<< std::endl;
		return;
	}
	--rate;
	std::cout << std::fixed << std::setprecision(2)
		<< date << " => " << amount << " = " << amount * rate->second
		<< std::endl;
}

bool BitcoinExchange::processInputFile(const std::string& path) const
{
	std::ifstream input(path.c_str());
	if (!input)
	{
		std::cerr << "Error: could not open input file." << std::endl;
		return false;
	}
	std::string line;
	if (!std::getline(input, line) || trim(line) != "date | value")
	{
		std::cerr << "Error: invalid input header" << std::endl;
		return false;
	}
	while (std::getline(input, line))
	{
		if (!trim(line).empty())
			processLine(line);
	}
	if (input.bad())
	{
		std::cerr << "Error: failed to read input file." << std::endl;
		return false;
	}
	return true;
}
