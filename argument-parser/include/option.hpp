#ifndef OPTION_
#define OPTION_

#include <string>
#include <set>
#include <vector>
#include <climits>
#include <functional>
#include <iostream>

class CLIParser;
class CLIRequester;

/**
 * @brief Abstract base class representing a generic command-line option.
 */
class AbstractOption {
public:
	virtual ~AbstractOption() = default;

protected:
	friend class CLIParser;
	friend class CLIRequester;

    /** @brief The raw name of the option provided by the user. */
	std::string basename_;
    /** @brief Flag indicating if the option is mandatory. */
	bool mandatory_;
    /** @brief The description printed when the user requests help. */
	std::string help_message_;
    /** @brief Alternative names for this option. */
	std::set<std::string> aliases_;

    /**
     * @brief Constructs an AbstractOption.
     * @param basename The primary name of the option.
     */
	AbstractOption(const std::string& basename) : basename_(basename), mandatory_(false) {}

    /**
     * @brief Process raw string arguments.
     * @param arg The raw string argument.
     */
	virtual void process(const std::string& arg) = 0;
};

template<typename T> class Option;

template<typename T>
class OptionBase : public AbstractOption {
public:
	OptionBase(const std::string& basename) : AbstractOption(basename) {}
	
	/**
	 * @brief allows you to set an option as mandatory
	 * 
	 * @return Option<T>& technical, user shouldnt touch this
	 */
	Option<T>& mandatory() { return static_cast<Option<T>&>(*this); }


	/**
	 * @brief Give an alias to an option (short/long name)
	 * 
	 * @param alias the new name
	 * @return Option<T>& technical, user shouldnt touch this
	 */
	Option<T>& set_alias(const std::string& alias) { return static_cast<Option<T>&>(*this); }

	/**
	 * @brief set number of arguments of an option
	 * 
	 * @param argc number of arguments
	 * @return Option<T>& technical, user shouldnt touch this
	 */
	Option<T>& set_argc(int argc) {	return static_cast<Option<T>&>(*this); }

	/**
	 * @brief Set the help message that will be displayed when help is invoked from CLIRequester
	 * 
	 * @param message the help message
	 * @return Option<T>& technical, user shouldnt touch this
	 */
	Option<T>& set_help_message(const std::string& message) { return static_cast<Option<T>&>(*this); }

	/**
	 * @brief How your type should be parsed from the command line (from string)
	 * 
	 * @param f functor, parsing the type
	 * @return Option<T>& technical, user shouldnt touch this
	 */
	Option<T>& set_parse_method(std::function<T(const std::string&)> f) { return static_cast<Option<T>&>(*this); }
	
	/**
	 * @brief How this option argument should be validated
	 * 
	 * @param f functor, validating the argument
	 * @return Option<T>& technical, user shouldnt touch this
	 */
	Option<T>& set_validation_method(std::function<bool(const T&)> f) {	return static_cast<Option<T>&>(*this); }

	/**
	 * @brief Set default value of an option
	 * 
	 * @param value the default
	 * @return Option<T>& technical, user shouldnt touch this
	 */
	Option<T>& set_default(const T& value) { return static_cast<Option<T>&>(*this);}

	/**
	* @brief Build the option and verify all option properties
	* 
	* @return Option<T>& technical, user shouldnt touch this
	*/
	Option<T>& build() { return static_cast<Option<T>&>(*this); }

protected:
	friend class CLIParser;
	friend class CLIRequester;

	int argc_;

	std::function<T(const std::string&)> parse_func_;
	std::function<bool(const T&)> validation_func_;
	std::vector<T> values_;
	T default_;

	virtual void process(const std::string& arg) override {}
};

template<typename T>
class Option : public OptionBase<T> {
	using OptionBase<T>::OptionBase;
};

template<>
class Option<int> final : public OptionBase<int> {
public:
	using OptionBase<int>::OptionBase;

	/**
	* @brief Allow user to set minimum possible value of integer Option<int>
	*
	* @param int - minimum value
	* @return Option<int>& technical, user shouldnt touch this
	*/
	Option<int>& set_min_value(int val) { return *this; }

	/**
	* @brief Allow user to set maximum possible value of integer Option<int>
	* 
	* @param int - maximum value
	* @return Option<int>& technical, user shouldnt touch this
	*/
	Option<int>& set_max_value(int val) { return *this; }

	/**
	* @brief Build the option and verify all option properties
	*
	* @return Option<int>& technical, user shouldnt touch this
	*/
	Option<int>& build() { return *this; }

private:
	virtual void process(const std::string& arg) override {}
};

template<>
class Option<std::string> final : public OptionBase<std::string> {
public:
	using OptionBase<std::string>::OptionBase;

	/**
	* @brief Allow user to set enum of accepted values
	* 
	* @param const std::set<std::string>& - set of accepted enums
	* @return Option<std::string>& technical, user shouldnt touch this
	*/
	Option<std::string>& set_enum_values(const std::set<std::string>& enums) { return *this; };

	/**
	* @brief Build the option and verify all option properties
	*
	* @return Option<std::string>& technical, user shouldnt touch this
	*/
	Option<std::string>& build() { return *this; }

private:
	std::set<std::string> enum_values_;

	virtual void process(const std::string& arg) override {}
};

class Flag final : public AbstractOption {
public:
	Flag(const std::string& basename) : AbstractOption(basename) {}

	/**
	* @brief Allow user to set flag as mandatory
	* 
	* @return Flag& technical, user shouldnt touch this 
	*/
	Flag& mandatory() { return *this; }

	/**
	* @brief Allow user to set flag allias
	*
	* @param const std::string& - allias for flag
	* @return Flag& technical, user shouldnt touch this
	*/
	Flag& set_alias(const std::string& allias) { return *this; }

	/**
	* @brief Allow user to set flag help message
	*
	* @param const std::string& - allias for flag
	* @return Flag& technical, user shouldnt touch this
	*/
	Flag& set_help_message(const std::string& message) { return *this; }

	/*
	* @brief Build the flag
	*
	* @return Flag& - technical, user shouldnt touch this
	*/
	Flag& build() { return *this; }

private:
	friend class CLIParser;
	friend class CLIRequester;

	bool set_;

	virtual void process(const std::string& arg) override {};
};

class PositionalArgument final : public AbstractOption {
public:
	PositionalArgument(const std::string& arg_name) : AbstractOption(arg_name) {};

	/*
	* @brief Allow user to set positional argument as mandatory
	* 
	* @return PositionalArgument& - technical, user shouldnt touch this
	*/
	PositionalArgument& mandatory() { return *this; }

	/*
	* @brief Allow user to set default value
	*
	* @return PositionalArgument& - technical, user shouldnt touch this
	*/
	PositionalArgument& set_default(const std::string& value) { return *this; }

	/*
	* @brief Allow user to set custom help message
	*/
	PositionalArgument& set_help_message(const std::string& message) { return *this; }

	/*
	* @brief Build the positional argument instance
	*
	* @return Flag& - technical, user shouldnt touch this
	*/
	PositionalArgument& build() { return *this; }

private:
	friend class CLIRequester;
	std::string value_;

	virtual void process(const std::string& arg) override {}
};


#endif // OPTION_