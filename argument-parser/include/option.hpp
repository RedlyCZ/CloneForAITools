#ifndef OPTION_
#define OPTION_

#include <string>
#include <set>
#include <vector>
#include <climits>

class AbstractOption {
public:
    virtual ~AbstractOption() = default;
};

template<typename T>
class OptionBuilder : public AbstractOption {
public:
    OptionBuilder(const std::string& basename) {};

    T& mandatory() { return static_cast<T&>(*this); }

    T& set_argc(int min, int max) { return static_cast<T&>(*this); }

    T& set_argc(int argc) { return static_cast<T&>(*this); }

protected:
    std::string basename_;
    int min_argc_, max_argc_;
    bool mandatory_;
};

template<typename T>
class Option : public OptionBuilder<Option<T>> {
public:
    using OptionBuilder<Option<T>>::OptionBuilder;
private:
    T value_;
};

template<>
class Option<int> : public OptionBuilder<Option<int>> {
public:
    using OptionBuilder<Option<int>>::OptionBuilder;

    Option<int>& set_min_value(int val) { return *this; };

    Option<int>& set_max_value(int val) { return *this; };

private:
    int min_val_ = INT_MIN, max_val_ = INT_MAX, value_ = 0;
};

template<>
class Option<std::string> : public OptionBuilder<Option<std::string>> {
public:
    using OptionBuilder<Option<std::string>>::OptionBuilder;

    Option<std::string>& set_enum_values(const std::set<std::string>& enums) { return *this; };
private:
    std::set<std::string> enum_values_;
};

class FlagOption : public AbstractOption {
public:
    FlagOption(const std::string& basename) : basename_(basename), mandatory_(false) {}

    FlagOption& mandatory();
private:
    std::string basename_;
    bool mandatory_;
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