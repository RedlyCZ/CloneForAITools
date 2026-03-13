#ifndef CLI_PARSER_
#define CLI_PARSER_

#include <string>
#include <unordered_map>
#include <memory>

#include "option.hpp"

class CLIRequester;

/**
 * @brief Class whose objects serve for configuring options and their characteristics
 * 
 */
class CLIParser {
public:
	CLIParser(std::ostream& stream);

	/**
	 * @brief Adds option to the CLIParser, using dot notation enables user to set requirements
	 * 
	 * @tparam T option argument type
	 * @param basename base name of the option
	 * @return Option<T>& 
	 */
	template<typename T> Option<T>& add_option(const std::string& basename) {
		// NOTE : NECESSARY FOR CODE TO COMPILE
		alias_table_[basename] = basename;
		auto option = std::make_unique<Option<T>>(basename);
		Option<T>& ref = *option;
		cache_[basename] = std::move(option);
		return ref;
	}

	/**
	 * @brief add a argumentless option, usually called a flag
	 * 
	 * @param basename base name of the flag
	 * @return Flag& 
	 */
	Flag& add_flag(const std::string& basename);

	/**
	 * @brief add new alias to some option, now the end user can type this alias in command line and it will behave like the former option
	 * 
	 * @param alias the alias we want our option to have
	 * @param basename base name of the option
	 */
	void add_alias(const std::string& alias, const std::string& basename);

	void remove_alias(const std::string& alias);

	void remove_option(const std::string& basename);

	void remove_flag(const std::string& basename);

	void get_help();

	void set_plain_arg_delimeter(const std::string& delimeter);

	bool validate();

	CLIRequester parse(const std::vector<std::string>& args);

private:
	std::unordered_map<std::string, std::unique_ptr<AbstractOption>> cache_;
	std::unordered_map<std::string, std::string> alias_table_;
	std::ostream& stream_;

	std::string plain_arg_delimeter = "--";
};

#endif // CLI_PARSER_
