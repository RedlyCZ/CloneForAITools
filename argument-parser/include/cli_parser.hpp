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
	CLIParser();

	/**
	 * @brief Adds option to the CLIParser, using dot notation enables user to set requirements.
	 * 
	 * @tparam T option argument type
	 * @param basename base name of the option, including the dash symbol if wanted
	 * @return Option<T>& A key (pointer) which is after parsing usable to get the option value
	 */
	template<typename T> Option<T>& add_option(const std::string& basename) {
		// NOTE : NECESSARY FOR CODE TO COMPILE
		auto option = std::make_unique<Option<T>>(basename);
		name_mapper_[basename] = options_.size();
		Option<T>& option_ref = *option;
		options_.push_back(std::move(option));		
		return option_ref;
	}

	/**
	 * @brief adds an positional argument, using dot notation enables user to set requirements
	 * 
	 * @param arg_name - name of the positional argument
	 * @return PositionalArgument& - reference to freshly added positional argument
	 */
	PositionalArgument& add_positional_argument(const std::string& arg_name) {
		auto arg = std::make_unique<PositionalArgument>(arg_name);
		name_mapper_[arg_name] = options_.size();
		PositionalArgument& arg_ref = *arg;
		options_.push_back(std::move(arg));
		return arg_ref;
	}

	/**
	 * @brief add a argumentless option, usually called a flag
	 * 
	 * @param basename base name of the flag
	 * @return Flag& A key (pointer) which is after parsing usable to get the flag value
	 */
	Flag& add_flag(const std::string& basename);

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
	 * @brief gives programmers CLIRequester object from which they can get option arguments
	 * 
	 * @param args command line argument
	 * @return CLIRequester 
	 */
	CLIRequester parse(const std::vector<std::string>& args);

private:
	friend class CLIRequester;
	std::vector<std::unique_ptr<AbstractOption>> options_;
	std::unordered_map<std::string, std::size_t> name_mapper_;

	std::string plain_arg_delimiter = "--";
};

#endif // CLI_PARSER_
