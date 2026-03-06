#ifndef OPTION_TYPES_
#define OPTION_TYPES_

#include <string>
#include <unordered_set>

enum class ArgType {
	INT,
	STRING,
	BOOL,
	ENUM
};

class Option {
public:
	virtual ~Option() = default;
};

class BoolOption : public Option {
public:
	BoolOption(const std::string& base_name, bool mandatory, int argc, bool arg_mandatory, const std::string& help);
};

class StringOption : public Option {
public:
	StringOption(const std::string& base_name, bool mandatory, int argc, bool arg_mandatory, const std::string& help);
};

class IntOption : public Option {
public:
	IntOption(const std::string& base_name, bool mandatory, int argc, bool arg_mandatory, const std::string& help, int lower_bound = INT_MIN, int upper_bound = INT_MAX)
};

class EnumOption : public Option {
public:
	EnumOption(const std::string& base_name, bool mandatory, int argc, bool arg_mandatory, const std::string& help, const std::unordered_set<std::string>& enums);

};

class ArgumentValue {
public:
	virtual ~ArgumentValue() = default;

	template<typename T> virtual get_values();
};

class ArgumentIntValues : public ArgumentValue {
	
};
#endif // OPTION_TYPES_
