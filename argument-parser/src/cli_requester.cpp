#include "../include/cli_requester.hpp"
#include "../include/option.hpp"

CLIRequester::CLIRequester() {};

bool CLIRequester::get_flag(const std::string& name) const { return true; }

const std::string& CLIRequester::get_plain_arg(int index) const {
	static const std::string s = "";
	return s;
}

void CLIRequester::add_flag(const std::string& name) { return; }

void CLIRequester::add_plain_arg(const std::string& arg) { return; }