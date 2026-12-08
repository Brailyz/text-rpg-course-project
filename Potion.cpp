#include "Potion.hpp"

#include "GameExceptions.hpp"

#include <iostream>
#include <sstream>

Potion::Potion()
    : BaseItem{}
    , m_healAmount{ 0 }
    , m_effect{ std::make_shared<ItemEffect>() }
{
    std::cout << "[Potion] default constructor\n";
}

Potion::Potion(const std::string& name, const std::string& description,
    std::int32_t healAmount, const ItemEffect& effect)
    : BaseItem{ name, description }
    , m_healAmount{ healAmount }
    , m_effect{ std::make_shared<ItemEffect>(effect) }
{
    std::cout << "[Potion] parameterized constructor: heals " << m_healAmount << '\n';
}

Potion::~Potion() noexcept
{
    std::cout << "[Potion] destructor: " << m_name << '\n';
}

void Potion::Use() const
{
    std::cout << "You drink " << m_name << ": +" << m_healAmount << " health\n";
}

std::string Potion::Describe() const
{
    std::ostringstream out;
    out << "Potion " << m_name << " heals " << m_healAmount;

    if (m_effect != nullptr)
    {
        out << ", effect: " << m_effect->name << " (power " << m_effect->power
            << ", shared by " << m_effect.use_count() << " owner(s))";
    }

    return out.str();
}

std::unique_ptr<BaseItem> Potion::Clone() const
{
    return std::make_unique<Potion>(*this);
}

std::string Potion::GetTypeName() const
{
    return "Potion";
}

Gold Potion::GetPrice() const
{
    return Gold{ m_healAmount * PRICE_PER_HEAL };
}

bool Potion::IsSold() const
{
    return m_sold;
}

void Potion::Sell(std::string_view buyer)
{
    if (m_sold)
    {
        throw ItemAlreadySoldException{ m_name };
    }

    m_sold = true;
    std::cout << m_name << " sold to " << buyer << " for " << GetPrice() << '\n';
}

void Potion::SetEffectPower(std::int32_t power)
{
    if (m_effect != nullptr)
    {
        m_effect->power = power;
    }
}

long Potion::GetEffectUseCount() const
{
    return m_effect.use_count();
}
std::int32_t Potion::GetHealAmount() const
{
    return m_healAmount;
}
