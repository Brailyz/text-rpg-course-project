#pragma once
#include <ostream>
#include <string>

class IDescribable
{
public:
    virtual ~IDescribable() = default;
    [[nodiscard]] virtual std::string Describe() const = 0;
};

inline std::ostream& operator<<(std::ostream& out, const IDescribable& object)
{
    return out << object.Describe();
}
