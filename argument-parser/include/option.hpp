#ifndef OPTION_
#define OPTION_

#include <string>
#include <set>
#include <vector>
#include <climits>
#include <functional>

class CLIParser;
class AbstractOptionValue;

class AbstractOption {
public:
    virtual ~AbstractOption() = default;

protected:
    virtual void process(const std::string& arg, AbstractOptionValue* option_value) const = 0;
};

template<typename T>
class OptionBuilder : public AbstractOption {
public:
    OptionBuilder(const std::string& basename) : basename_(basename), min_argc_(1), max_argc_(1), mandatory_(false) {};

    T& mandatory() { return static_cast<T&>(*this); }

    T& set_allias(const std::string& allias) { return static_cast<T&>(*this); }

    T& set_argc(int min, int max) { return static_cast<T&>(*this); }

    T& set_argc(int argc) { return static_cast<T&>(*this); }

    T& set_help_message(const std::string& message) { return static_cast<T&>(*this); }

    T& build() { return static_cast<T&>(*this); }

protected:
    std::string basename_;
    int min_argc_, max_argc_;
    bool mandatory_;
    std::string help_message_;

    std::set<std::string> alliases_;
};

template<typename T>
class Option : public OptionBuilder<Option<T>> {
public:
    using OptionBuilder<Option<T>>::OptionBuilder;

    Option<T>& set_parse_method(std::function<T(const std::string&)>&& parse_func) { return *this; }

    Option<T>& set_validation_method(std::function<bool(const T&)>&& validation_func) { return *this; }

    Option<T>& set_default(const T& value) { return *this; }

    virtual void process(const std::string& arg, AbstractOptionValue* option_value) const override {}

protected:
    std::function<T(const std::string&)> parse_func_;

    std::function<bool(const T&)> validation_func_;

    T default_;
};

template<>
class Option<int> final : public OptionBuilder<Option<int>> {
public:
    using OptionBuilder<Option<int>>::OptionBuilder;

    Option<int>& set_min_value(int val) { return *this; }

    Option<int>& set_max_value(int val) { return *this; }

    Option<int>& set_validation_method(std::function<bool(int)>&& validation_func) { return *this; }

    Option<int>& set_default(int value) { return *this; }

private:
    int min_val_ = INT_MIN, max_val_ = INT_MAX;

    virtual void process(const std::string& arg, AbstractOptionValue* option_value) const override {}
};

template<>
class Option<std::string> final : public OptionBuilder<Option<std::string>> {
public:
    using OptionBuilder<Option<std::string>>::OptionBuilder;

    Option<std::string>& set_enum_values(const std::set<std::string>& enums) { return *this; };

    Option<std::string>& set_validation_method(std::function<bool(const std::string&)>&& validation_func) { return *this; }

    Option<std::string>& set_default(const std::string& value) { return *this; }

private:
    std::set<std::string> enum_values_;

    virtual void process(const std::string& arg, AbstractOptionValue* option_value) const override {}
};

template<>
class Option<bool> final : public OptionBuilder<Option<bool>> {
public:
    using OptionBuilder<Option<bool>>::OptionBuilder;

    Option<bool>& set_validation_method(std::function<bool(bool)>&& validation_func) { return *this; }

    Option<bool>& set_default(bool value) { return *this; }

private:
    virtual void process(const std::string& arg, AbstractOptionValue* option_value) const override {}
};

class Flag final : public AbstractOption {
public:
    Flag(const std::string& basename) : basename_(basename), mandatory_(false) {}

    Flag& set_allias(const std::string& allias) { return *this; }

    Flag& mandatory() { return *this; }

    Flag& set_help_message(const std::string& message) { return *this; }

private:
    std::string basename_;
    bool mandatory_;
    std::string help_message_;

    std::set<std::string> alliases_;

    virtual void process(const std::string& arg, AbstractOptionValue* option_value) const override {};
};

class AbstractOptionValue {
public:
    virtual ~AbstractOptionValue() = default;
};

template<typename T> class OptionValue : public AbstractOptionValue {
public:
    OptionValue() = default;

    const std::vector<T>& get_values() const { return values_; }

    void add_value(const T& value) { values_.push_back(value); }
private:
    std::vector<T> values_;
};

#endif // OPTION_