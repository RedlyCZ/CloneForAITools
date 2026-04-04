#include "../include/cli_parser.hpp"
#include "../include/cli_requester.hpp"
#include "../include/option.hpp"

CLIParser::CLIParser() {}

Flag& CLIParser::add_flag(const std::string& basename) {
	// NOTE : NECESSARY FOR CODE TO COMPILE
	auto flag = std::make_unique<Flag>(basename);
	Flag& flag_ref = *flag;
	name_mapper_[basename] = options_.size();
	options_.push_back(std::move(flag));
	return flag_ref;
}

CLIRequester CLIParser::parse(const std::vector<std::string>& args) {
	CLIRequester req;
	return req;
}

void CLIParser::get_help() {}

void CLIParser::set_plain_arg_delimiter(const std::string& delimiter) {}