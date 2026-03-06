#include "../include/main.hpp"
#include "../argument-parser/include/cli_parser.hpp"
#include "../argument-parser/include/option_lookup.hpp"

int main(int argc, char argv* [])
{
	std::vector<std::string> args(argv + 1, argv + argc);

	CLIParser parser;
	parser.add_option_string("-f", true, 1, true); parser.add_alias("-f", "--format");
	parser.add_flag("-p"); parser.add_alias("--portability");
	parser.add_option_string("-o"); parser.add_alias("-o", "--output");
	parser.add_flag("-a"); parser.add_alias("-a", "--append");
	parser.add_flag("-v"); parser.add_alias("-v", "--verbose");
	parser.add_flag("--help");
	parser.add_flag("-V"); parser.add_alias("-V", "--version");
	parser.set_terminate_delim("--");


	std::vector<std::string> errors = parser.validate_cli(args);
	if (errors.size() != 0) {
		for (auto&& err : errors) {
			std::cout << err << std::endl;
		}
		return 1;
	}

	OptionLookup al = parser.parse_cli(args);
	std::string format = al.get_args<std::string>("-f").front();

	bool verbose = al.is_option_set("-v");

	std::cout << "Format: " << format << std::endl;
	std::cout << "Verbose: " << (verbose ? "set" : "not set") << std::endl;
	
	return 0;
}
