#include "../include/cli_parser.hpp"
#include "../include/cli_requester.hpp"
#include "../include/option.hpp"

CLIParser::CLIParser(std::ostream& stream) : stream_(stream) {}

FlagOption& CLIParser::add_flag(const std::string& basename) {
	allias_table_[basename] = basename;
	auto option = std::make_unique<FlagOption>(basename);
	FlagOption& ref = *option;
	cache_[basename] = std::move(option);
	return ref;
}

void CLIParser::add_allias(const std::string& allias, const std::string& basename) {}

CLIRequester CLIParser::parse(const std::vector<std::string>& args) {
	CLIRequester req;
	req.add_flag("-i");
	req.add_plain_arg("-some plain arg 1");
	req.add_plain_arg("-another plain arg 2");

	req.add_option_value("-f", std::string("file-name.txt"));
	req.add_option_value("-i", 28);
	req.add_option_value("-b", false);

	return req;
}

void CLIParser::remove_allias(const std::string& allias) {}

void CLIParser::remove_option(const std::string& basename) {}

void CLIParser::remove_flag(const std::string& basename) {}

void CLIParser::get_help() {}

void CLIParser::set_plain_arg_delimeter(const std::string& delimeter) {}

bool CLIParser::validate() { return true; };