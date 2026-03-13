#include "../include/main.hpp"
#include "cli_parser.hpp"
#include "cli_requester.hpp"
#include "option.hpp"

int main()
{
	CLIParser parser(std::cout);
	
	parser.add_option<std::string>("-f")
		.set_argc(1)
		.set_help_message("Specify output format, possibly overriding the format specified in the environment variable TIME.");
	parser.add_allias("--format", "-f");

	parser.add_flag("-p")
		.set_help_message("Use the portable output format.");
	parser.add_allias("-p", "--portability");

	parser.add_option<std::string>("-o")
		.set_argc(1)
		.set_help_message("Do not send the results to stderr, but overwrite the specified file.");
	parser.add_allias("--output", "-o");

	parser.add_flag("-a")
		.set_help_message("(Used together with -o.) Do not overwrite but append.");
	parser.add_allias("--append", "-a");

	parser.add_flag("-v")
		.set_help_message("Give very verbose output about all the program knows about.");
	parser.add_allias("--version", "-v");

	parser.add_flag("--help")
		.set_help_message("Print a usage message on standard output and exit successfully.");
	
	parser.add_flag("-V")
		.set_help_message("Print version information on standard output, then exit successfully.");
	parser.add_allias("--version", "-V");

	parser.set_plain_arg_delimeter("--");

	return 0;
}