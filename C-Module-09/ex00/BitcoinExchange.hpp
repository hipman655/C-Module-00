#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange
{
public:
	bool loadDatabase(const std::string& path);
	bool processInputFile(const std::string& path) const;

private:
	void processLine(const std::string& line) const;

	std::map<std::string, double> _rates;
};

#endif
