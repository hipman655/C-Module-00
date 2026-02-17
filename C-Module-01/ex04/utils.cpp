#include "sed_is_for_losers.hpp"

std::string read_content(std::ifstream& file){
	std::string content;
	std::string line;
	while (std::getline(file, line))
	{
		content += line;
		if (!file.eof())
			content += "\n";
	}
	return content;
}

std::string replace_content(const std::string& content, const std::string& s1, const std::string& s2){
	std::string result;
	size_t pos = 0;
	size_t found = 0;
	
	while ((found = content.find(s1, pos)) != std::string::npos)
	{
		result += content.substr(pos, found - pos);
		result += s2;
		pos = found + s1.length();
	}
	result += content.substr(pos);
	return result;
}
