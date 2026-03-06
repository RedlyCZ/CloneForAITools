#ifndef CLI_PARSER_
#define CLI_PARSER_

#include <string>
#include <unordered_set>
#include <unordered_map>
#include <memory>

class Option;
class OptionLookup;

class CLIParser {
public:
	CLIParser();

	void add_option_string(const std::string& base_name, bool mandatory, int argc, bool arg_mandatory);

	void add_option_bool(const std::string& base_name, bool mandatory, int argc, bool arg_mandatory);

	void add_option_int(const std::string& base_name, bool mandatory, int argc, bool arg_mandatory, int lower_bound=INT_MIN, int upper_bound=INT_MAX);

	void add_option_enum(const std::string& base_name, bool mandatory, int argc, bool arg_mandatory, const std::unordered_set<std::string>& enums);

	void add_flag(const std::string& base_name);

	void set_terminate_delim(const std::string& delim);

	void add_alias(const std::string& option_base_name, const std::string& alias);

	void remove_option(const std::string& base_name);

	void get_help(std::ostream& os);

	// returns basenames with brief description
	std::vector<std::string> validate_cli(const std::vector<std::string>& args);

	OptionLookup parse_cli(const std::vector<std::string>& args);

private:
	std::unordered_map<std::string, std::unique_ptr<Option>> cache_;
	std::unordered_map<std::string, std::string> alias_table_;

	std::string terminate_delim = "--";
};

#endif // CLI_PARSER_
