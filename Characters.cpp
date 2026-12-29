#include "Characters.hpp"
#include "GameExceptions.hpp"
#include "World.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

Character::Character(std::string name, int maxHealth)
    : m_name{ std::move(name) }, m_health{ maxHealth }, m_maxHealth{ maxHealth } {}

void Character::EnsureAlive() const
{
    if (!IsAlive())
    {
        throw GameException{ m_name + " не может действовать: персонаж мёртв." };
    }
}

int Character::TakeDamage(int amount)
{
    const int dealt = std::clamp(AbsorbDamage(amount), 0, m_health);
    m_health -= dealt;
    return dealt;
}

void Character::Heal(int amount)
{
    EnsureAlive();
    m_health = std::min(m_maxHealth, m_health + std::max(0, amount));
}

std::string Character::Describe() const
{
    return m_name + " [здоровье " + std::to_string(m_health) + "/" + std::to_string(m_maxHealth) + "]";
}

Hero::Hero(std::string name) : Character{ std::move(name), 100 } {}

int Hero::AbsorbDamage(int amount) const
{
    const int afterArmor = m_armor ? m_armor->Reduce(amount) : amount;
    return m_isDefending ? afterArmor / 2 : afterArmor;
}

void Hero::Attack(Character& target, int multiplier)
{
    EnsureAlive();
    if (!target.IsAlive())
    {
        throw GameException{ "Противник уже побеждён." };
    }
    const int damage = multiplier * (m_weapon ? m_weapon->CalculateDamage(m_baseDamage) : m_baseDamage);
    std::cout << m_name << " атакует: " << target.GetName()
              << " теряет " << target.TakeDamage(damage) << " здоровья.\n";
}

void Hero::Use(const std::shared_ptr<BaseItem>& item)
{
    EnsureAlive();
    if (!item || !m_inventory.Contains(*item))
    {
        throw ItemNotOwnedError{};
    }
    item->Use(*this);
    if (item->IsConsumed())
    {
        m_inventory.Remove(*item);
    }
}

void Hero::CheckEquipment(const BaseItem& item) const
{
    if (!m_inventory.Contains(item))
    {
        throw ItemNotOwnedError{};
    }
    if (!item.CanBeUsedBy(m_experience))
    {
        throw RequirementError{ item.GetName(), item.GetRequiredExperience() };
    }
}

void Hero::EquipWeapon(const Weapon& weapon)
{
    CheckEquipment(weapon);
    m_weapon = &weapon;
}

void Hero::EquipArmor(const Armor& armor)
{
    CheckEquipment(armor);
    m_armor = &armor;
}

void Hero::GainExperience(int points)
{
    m_experience += points;
    std::cout << "Получено опыта: " << points << ".\n";
    while (m_experience >= m_level * EXPERIENCE_PER_LEVEL)
    {
        ++m_level;
        m_maxHealth += 20;
        m_health += 20;
        m_baseDamage += 3;
        std::cout << "Новый уровень: " << m_level << "! Здоровье +20, урон +3.\n";
    }
}

void Hero::ReceiveItem(std::shared_ptr<BaseItem> item)
{
    std::cout << "Получен предмет: " << *item << "\n";
    m_inventory.Add(std::move(item));
}

void Hero::AcceptQuest(const std::shared_ptr<Quest>& quest)
{
    EnsureAlive();
    quest->Accept();
    m_quests.push_back(quest);
}

void Hero::FailActiveQuests()
{
    for (const auto& quest : m_quests)
    {
        quest->Fail();
    }
}

std::string Hero::Describe() const
{
    return Character::Describe() + ", уровень " + std::to_string(m_level) + ", опыт " + std::to_string(m_experience)
        + "\nОружие: " + (m_weapon ? m_weapon->GetName() : "нет")
        + ", броня: " + (m_armor ? m_armor->GetName() : "нет");
}

NPC::NPC(std::string name, std::string info)
    : Character{ std::move(name), 50 }, m_info{ std::move(info) } {}

void NPC::AddQuest(std::shared_ptr<Quest> quest)
{
    m_quests.push_back(std::move(quest));
}

std::string NPC::Talk(const Hero& hero) const
{
    return m_name + ": «Здравствуй, " + hero.GetName() + "! " + m_info + "»";
}

bool NPC::CheckQuest(const std::shared_ptr<Quest>& quest) const
{
    return std::ranges::find(m_quests, quest) != m_quests.end() && quest->CanComplete();
}

std::vector<std::shared_ptr<Quest>> NPC::OfferQuests() const
{
    std::vector<std::shared_ptr<Quest>> available;
    std::ranges::copy_if(m_quests, std::back_inserter(available),
        [](const auto& quest) { return quest->GetState() == QuestState::eAvailable; });
    return available;
}

Enemy::Enemy(std::string name, int maxHealth, int damage, int experienceReward,
             std::shared_ptr<BaseItem> loot)
    : Character{ std::move(name), maxHealth }, m_damage{ damage }, m_experienceReward{ experienceReward },
      m_loot{ std::move(loot) } {}

void Enemy::Hit(Character& target, int damage, const std::string& action) const
{
    std::cout << m_name << " " << action << ": " << target.GetName()
              << " теряет " << target.TakeDamage(damage) << " здоровья.\n";
}

void Enemy::GiveReward(Hero& hero)
{
    if (IsAlive())
    {
        throw GameException{ "Противник ещё не побеждён." };
    }
    hero.GainExperience(m_experienceReward);
    if (m_loot)
    {
        hero.ReceiveItem(std::move(m_loot));
    }
}

Orc::Orc(std::string name, std::shared_ptr<BaseItem> loot)
    : Enemy{ std::move(name), 50, 14, 30, std::move(loot) } {}

void Orc::Attack(Character& target)
{
    EnsureAlive();
    Hit(target, m_damage, "бьёт дубиной");
}

Dragon::Dragon(std::string name, std::shared_ptr<BaseItem> loot)
    : Enemy{ std::move(name), 120, 16, 100, std::move(loot) } {}

void Dragon::Attack(Character& target)
{
    EnsureAlive();
    if (++m_turnCounter % FLAME_PERIOD == 0)
    {
        Hit(target, m_damage * 2, "извергает пламя");
    }
    else
    {
        Hit(target, m_damage, "бьёт хвостом");
    }
}
