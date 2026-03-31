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
	 * 
	 * @tparam type of the arguments
	 * @param name basename of the option
	 * @return const std::vector<T>&  - vector containing all the arguments of the option (can be 1 element long)
	 */
	template<typename T> const std::vector<T>& get_option_values(const Option<T>& option) const {
		// NOTE : NECESSARY FOR CODE TO COMPILE	
		static const std::vector<T> v;
		return v;
	}

	/**
	 * @brief tells programmer whether user has set flag on command line input
	 * 
	 * @param name basename of the flag
	 * @return true if flag is set
	 * @return false otherwise
	 */
	bool get_flag(const std::string& name) const;

	/**
	 * @brief Returns one plain argument from command line
	 * 
	 * @param index index of the argument ordered as user did on command line
	 * @return const std::string& 
	 */
	const std::string& get_plain_arg(int index) const;

private:
	friend class CLIParser;
	std::unordered_map<std::string, std::unique_ptr<AbstractOptionValue>> options_;
	std::set<std::string> flags_;
	std::vector<std::string> plain_args_;

	template<typename T> void add_option_value(const std::string& name, const T& value) { 
		// NOTE : NECESSARY FOR CODE TO COMPILE	
		return; 
	}

	void add_flag(const std::string& name);

	void add_plain_arg(const std::string& arg);

	CLIRequester();
};

#endif // CLI_REQUESTER_
