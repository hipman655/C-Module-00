#include "sed_is_for_losers.hpp"

int main(int ac, char **av){
	if (ac != 4)
	{
		std::cout << "Usage: ./ex04 <string> <string> <string>" << std::endl;
		return 1;
	}
	std::string filename = av[1];
	std::string s1 = av[2];
	std::string s2 = av[3];
	if (s1.empty() || s2.empty())
	{
		std::cout << "Error: s1 and s2 must not be empty" << std::endl;
		return 1;
	}
	std::ifstream infile(filename);
	if (!infile.is_open()){
		std::cout << "Error: Could not open file " << filename << std::endl;
		return 1;
	}
	std::ofstream outfile(filename + ".replace");
	if (!outfile.is_open())
		return 1;
	std::string content = read_content(infile);
	std::string replaced_content = replace_content(content, s1, s2);
	outfile << replaced_content;
	infile.close();
	outfile.close();
	return 0;
}