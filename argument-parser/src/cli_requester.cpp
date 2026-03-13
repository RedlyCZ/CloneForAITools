#include "../include/cli_requester.hpp"
#include "../include/option.hpp"

CLIRequester::CLIRequester() {};

bool CLIRequester::get_flag(const std::string& name) const { return flags_.find(name) != flags_.end(); }

const std::string& CLIRequester::get_plain_arg(int index) const { return plain_args_.at(index); }

void CLIRequester::add_flag(const std::string& name) { flags_.insert(name); }

void CLIRequester::add_plain_arg(const std::string& arg) { plain_args_.push_back(arg); }