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

	/**
	 * @brief removes an alias from its corresponding base name
	 * 
	 * @param alias alias you want to remove
	 */
	void remove_alias(const std::string& alias);

	/**
	 * @brief removes whole option and its aliases
	 * 
	 * @param basename the basename set to the option on creation
	 */
	void remove_option(const std::string& basename);

	/**
	 * @brief removes whole flag and its aliases
	 * 
	 * @param basename basename set to the flag on creation
	 */
	void remove_flag(const std::string& basename);

	/**
	 * @brief prints all the generated help messages and the user set help messages to all set options
	 * has to be invoked manually by programmer
	 * 
	 */
	void get_help();

	/**
	 * @brief Set the plain arg delimiter; after which all arguments are plain
	 * 
	 * @param delimiter string which will serve as delimiter
	 */
	void set_plain_arg_delimiter(const std::string& delimiter);

	/**
	 * @brief validates all the requirements previously set for the options
	 * 
	 * @param args command line arguments
	 * @return true if all option requirements are valid
	 * @return false otherwise
	 */
	bool validate(const std::vector<std::string>& args);

	/**
	 * @brief gives programmers CLIRequester object from which they can get option arguments
	 * 
	 * @param args command line argument
	 * @return CLIRequester 
	 */
	CLIRequester parse(const std::vector<std::string>& args);

private:
	std::unordered_map<std::string, std::unique_ptr<AbstractOption>> cache_;
	std::unordered_map<std::string, std::string> alias_table_;
	std::ostream& stream_;

	std::string plain_arg_delimiter = "--";
};

#endif // CLI_PARSER_
