#ifndef CLI_REQUESTER_
#define CLI_REQUESTER_

#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include <set>
#include <iostream>

#include "option.hpp"

class CLIParser;
class AbstractOptionValue;

/**
 * @brief Class which enables programmer to access user set argument of options on command line
 * 
 */
class CLIRequester {
public:
	/**
	 * @brief gives users all arguments of specific option
	 * Caller must ensure that the CLIRequester and CLIParser object outlive the stored reference
	 * @tparam type of the arguments
	 * @param name basename of the option
	 * @return const std::vector<T>&  - vector containing all the arguments of the option (can be 1 element long)
	 */
	template<typename T> const std::vector<T>& get_option_values(const Option<T>& option) const {
		// NOTE : NECESSARY FOR CODE TO COMPILE	
		static const std::vector<T> v;
		return v;
	}

	template<typename T> const T& get_option_value(const Option<T>& option) const {
		// NOTE : NECESSARY FOR CODE TO COMPILE
		static const std::vector<T> v;
		return v.front();
	}

	/**
	 * @brief tells programmer whether user has set flag on command line input
	 * 
	 * @param name basename of the flag
	 * @return true if flag is set
	 * @return false otherwise
	 */
	bool is_flag_set(const Flag& flag) const;

	/**
	 * @brief Returns vector of plain arguments from command line
	 * 
	 * @return std::vector<std::string>
	 */
	std::vector<std::string> get_plain_args() const;

private:
	friend class CLIParser;
	std::unordered_map<std::string, std::unique_ptr<AbstractOptionValue>> options_;
	std::set<std::string> flags_;
	std::vector<std::string> plain_args_;

	void add_flag(const std::string& name);

	void add_plain_arg(const std::string& arg);

	CLIRequester();
};

#endif // CLI_REQUESTER_
