#ifndef OPTION_LOOKUP_
#define OPTION_LOOKUP_

#include <string>
#include <vector>

class OptionLookup {
public:
	OptionLookup();

	bool is_option_set(const std::string& name);

	template<typename T> std::vector<T> get_args(const std::string& base_name);

	std::vector<std::string> get_plain_args();
};

#endif // OPTION_LOOKUP_
