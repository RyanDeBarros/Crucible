#pragma once

#include <sstream>
#include <stdexcept>

namespace crucible::core
{

class Error
    : public std::runtime_error
{
public:
    explicit Error(const std::string& message)
        : std::runtime_error(message)
    {
    }
};

class ErrorBuilder
{
    std::stringstream stream_;

public:
    template<typename T>
    ErrorBuilder& operator<<(T&& value)
    {
        stream_ << std::forward<T>(value);
        return *this;
    }

    operator Error() const;
};

#define THROW_BUILT_ERROR(message) throw std::move(ErrorBuilder() << message);

} // crucible::core
