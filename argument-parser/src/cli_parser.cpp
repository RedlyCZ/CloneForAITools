#include "../include/cli_parser.hpp"
#include "../include/cli_requester.hpp"
#include "../include/option.hpp"

CLIParser::CLIParser(std::ostream& stream) : stream_(stream) {}

Flag& CLIParser::add_flag(const std::string& basename) {
	// NOTE : NECESSARY FOR CODE TO COMPILE
	alias_table_[basename] = basename;
	auto option = std::make_unique<Flag>(basename);
	Flag& ref = *option;
	cache_[basename] = std::move(option);
	return ref;
}

void CLIParser::add_alias(const std::string& alias, const std::string& basename) {}

CLIRequester CLIParser::parse(const std::vector<std::string>& args) {
	CLIRequester req;
	return req;
}

void CLIParser::remove_alias(const std::string& alias) {}

void CLIParser::remove_option(const std::string& basename) {}

void CLIParser::remove_flag(const std::string& basename) {}

void CLIParser::get_help() {}

void CLIParser::set_plain_arg_delimeter(const std::string& delimeter) {}

bool CLIParser::validate(const std::vector<std::string>& args) { return true; };