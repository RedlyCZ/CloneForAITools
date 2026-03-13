#ifndef CLI_PARSER_
#define CLI_PARSER_

#include <string>
#include <unordered_map>
#include <memory>

#include "option.hpp"

class CLIRequester;

class CLIParser {
public:
	CLIParser(std::ostream& stream);

	template<typename T> Option<T>& add_option(const std::string& basename) {
		// NOTE : NECESSARY FOR CODE TO COMPILE
		allias_table_[basename] = basename;
		auto option = std::make_unique<Option<T>>(basename);
		Option<T>& ref = *option;
		cache_[basename] = std::move(option);
		return ref;
	}

	FlagOption& add_flag(const std::string& basename);

	void add_allias(const std::string& allias, const std::string& basename);

	void remove_allias(const std::string& allias);

	void remove_option(const std::string& basename);

	void remove_flag(const std::string& basename);

	void get_help();

	void set_plain_arg_delimeter(const std::string& delimeter);

	bool validate();

	CLIRequester parse(const std::vector<std::string>& args);

private:
	std::unordered_map<std::string, std::unique_ptr<AbstractOption>> cache_;
	std::unordered_map<std::string, std::string> allias_table_;
	std::ostream& stream_;

	std::string plain_arg_delimeter = "--";
};

#endif // CLI_PARSER_
