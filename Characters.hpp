#pragma once
#include "Describable.hpp"
#include "Items.hpp"
#include <memory>
#include <string>
#include <vector>

class Quest;

class Character : public IDescribable
{
protected:
    std::string m_name;
    int m_health;
    int m_maxHealth;

    [[nodiscard]] virtual int AbsorbDamage(int amount) const { return amount; }
    void EnsureAlive() const;

public:
    Character(std::string name, int maxHealth);

    int TakeDamage(int amount);
    void Heal(int amount);
    [[nodiscard]] bool IsAlive() const { return m_health > 0; }
    [[nodiscard]] const std::string& GetName() const { return m_name; }
    [[nodiscard]] std::string Describe() const override;
};

class Hero final : public Character
{
private:
    int m_experience{ 0 };
    int m_baseDamage{ 8 };
    int m_level{ 1 };
    static constexpr int EXPERIENCE_PER_LEVEL = 50;
    bool m_isDefending{ false };
    Inventory m_inventory;
    const Weapon* m_weapon{ nullptr };
    const Armor* m_armor{ nullptr };
    std::vector<std::shared_ptr<Quest>> m_quests;

    [[nodiscard]] int AbsorbDamage(int amount) const override;
    void CheckEquipment(const BaseItem& item) const;

public:
    explicit Hero(std::string name);

    void Attack(Character& target, int multiplier = 1);
    void SetDefending(bool value) { m_isDefending = value; }
    void Use(const std::shared_ptr<BaseItem>& item);
    void EquipWeapon(const Weapon& weapon);
    void EquipArmor(const Armor& armor);
    void GainExperience(int points);
    void ReceiveItem(std::shared_ptr<BaseItem> item);
    void AcceptQuest(const std::shared_ptr<Quest>& quest);
    void FailActiveQuests();

    [[nodiscard]] const Inventory& GetInventory() const { return m_inventory; }
    [[nodiscard]] const std::vector<std::shared_ptr<Quest>>& GetQuests() const { return m_quests; }
    [[nodiscard]] std::string Describe() const override;
};

class NPC final : public Character
{
private:
    std::string m_info;
    std::vector<std::shared_ptr<Quest>> m_quests;

public:
    NPC(std::string name, std::string info);
    [[nodiscard]] bool CheckQuest(const std::shared_ptr<Quest>& quest) const;
    void AddQuest(std::shared_ptr<Quest> quest);
    [[nodiscard]] std::string Talk(const Hero& hero) const;
    [[nodiscard]] std::vector<std::shared_ptr<Quest>> OfferQuests() const;
    [[nodiscard]] std::string Describe() const override { return m_name; }
};

class Enemy : public Character
{
protected:
    int m_damage;
    int m_experienceReward;
    std::shared_ptr<BaseItem> m_loot;

    void Hit(Character& target, int damage, const std::string& action) const;

public:
    Enemy(std::string name, int maxHealth, int damage, int experienceReward,
          std::shared_ptr<BaseItem> loot);
    virtual void Attack(Character& target) = 0;
    void GiveReward(Hero& hero);
};

class Orc final : public Enemy
{
public:
    explicit Orc(std::string name, std::shared_ptr<BaseItem> loot = nullptr);
    void Attack(Character& target) override;
};

class Dragon final : public Enemy
{
private:
    static constexpr int FLAME_PERIOD = 3;
    int m_turnCounter{ 0 };

public:
    explicit Dragon(std::string name, std::shared_ptr<BaseItem> loot = nullptr);
    void Attack(Character& target) override;
};
