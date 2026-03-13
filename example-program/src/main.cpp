#include "../include/main.hpp"
#include "cli_parser.hpp"
#include "cli_requester.hpp"
#include "option.hpp"

int main()
{
	CLIParser parser(std::cout);
	parser.add_flag("-i");
	parser.add_option<std::string>("-f").mandatory();
	parser.add_option<int>("-i");
	parser.add_option<bool>("-b");


	std::vector<std::string> v;
	auto req = parser.parse(v);
	auto s = req.get_option_values<bool>(std::string("-b"));
	for (auto&& c : s) std::cout << c << " " << std::endl;
	return 0;
}