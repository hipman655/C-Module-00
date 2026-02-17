#ifndef SED_IS_FOR_LOSERS_HPP
#define SED_IS_FOR_LOSERS_HPP
#include <string>
#include <fstream>
#include <iostream>

std::string read_content(std::ifstream& file);
std::string replace_content(const std::string& content, const std::string& s1, const std::string& s2);

#endif