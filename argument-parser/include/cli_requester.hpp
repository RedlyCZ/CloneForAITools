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

class CLIRequester {
public:
	template<typename T> const std::vector<T>& get_option_values(const std::string& name) const {
		// NOTE : NECESSARY FOR CODE TO COMPILE	
		
		auto it = options_.find(name);
		if (it == options_.end()) {
			return {};
		}
		else {
			auto* derived = dynamic_cast<OptionValue<T>*>(it->second.get());
			if (derived) return derived->get_values();
			return {};
		}
	}

	bool get_flag(const std::string& name) const;

	const std::string& get_plain_arg(int index) const;

private:
	friend class CLIParser;
	std::unordered_map<std::string, std::unique_ptr<AbstractOptionValue>> options_;
	std::set<std::string> flags_;
	std::vector<std::string> plain_args_;

	template<typename T> void add_option_value(const std::string& name, const T& value) { 
		
		// NOTE : NECESSARY FOR CODE TO COMPILE	
		auto it = options_.find(name);
		if (it == options_.end()) {
			auto new_val_obj = std::make_unique<OptionValue<T>>();
			new_val_obj->add_value(value);
			options_[name] = std::move(new_val_obj);
		}
		else {
			
			auto* derived = dynamic_cast<OptionValue<T>*>(it->second.get());
			if (derived) derived->add_value(value);
		}
		return; 
	}

	void add_flag(const std::string& name);

	void add_plain_arg(const std::string& arg);

	CLIRequester();
};

#endif // CLI_REQUESTER_
