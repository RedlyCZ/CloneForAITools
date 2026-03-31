#include "../include/cli_requester.hpp"
#include "../include/option.hpp"

CLIRequester::CLIRequester() {};

bool CLIRequester::is_flag_set(const Flag& flag) const { return true; }

std::vector<std::string> CLIRequester::get_plain_args() const {
	static const std::vector<std::string> s = {};
	return s;
}

void CLIRequester::add_flag(const std::string& name) { return; }

void CLIRequester::add_plain_arg(const std::string& arg) { return; }