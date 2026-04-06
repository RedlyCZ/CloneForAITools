#ifndef CLI_REQUESTER_
#define CLI_REQUESTER_

#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include <set>

#include "option.hpp"
#include "cli_parser.hpp"

/**
 * @brief Class which enables programmer to access user set argument of options on command line
 * 
 */
class CLIRequester {
public:

	/**
	 * @brief gives users all arguments of specific option
	 * Caller must ensure that the CLIRequester and CLIParser object outlive the stored reference
	 * @tparam T type of the arguments
	 * @param option a key (pointer) you got at CLIParser setup, which you now use to get its value
	 * @return const std::vector<T>& - vector containing all the arguments of the option (can be 1 element long)
	 */
	template<typename T> const std::vector<T>& get_option_values(const Option<T>& option) const {
		// NOTE : NECESSARY FOR CODE TO COMPILE	
		return option.values_;
	}

	/**
	 * @brief gives user the first argument of specific option
	 * 
	 * @tparam T type of the argument
	 * @param option a key (pointer) you got at CLIParser setup, which you now use to get its value
	 * @return const T& first argument of the option
	 */
	template<typename T> const T& get_option_value(const Option<T>& option) const {
		// NOTE : NECESSARY FOR CODE TO COMPILE
		if (option.values_.empty()) return option.default_;
		return option.values_.front();
	}

	/**
	 * @brief tells programmer whether user has set flag on command line input
	 * 
	 * @param flag a key (pointer) you got at CLIParser setup, which you now use to get its value
	 * @return true if flag is set
	 * @return false otherwise
	 */
	bool is_flag_set(const Flag& flag) const;

	/**
	 * @brief Returns value of positional argument 
	 * 
	 * @param PositionalArgument& - reference to instance of positional argument
	 * @return const std::string& - value of positional argument
	 */
	const std::string& get_positional_arg(const PositionalArgument& arg) const {
		return arg.value_;
	}

private:
	friend class CLIParser;
	std::vector<std::string> plain_args_;

	CLIRequester();
};

#endif // CLI_REQUESTER_
