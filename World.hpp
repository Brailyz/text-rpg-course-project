#pragma once
#include "Characters.hpp"
#include <functional>
#include <memory>
#include <string>
#include <vector>

class Reward
{
private:
    int m_experience;
    std::shared_ptr<BaseItem> m_item;
    bool m_isGranted{ false };

public:
    explicit Reward(int experience, std::shared_ptr<BaseItem> item = nullptr);
    void Apply(Hero& hero);
};

enum class QuestState { eAvailable, eActive, eCompleted, eFailed };

class Quest final : public IDescribable
{
private:
    std::string m_title;
    QuestState m_state{ QuestState::eAvailable };
    std::vector<std::shared_ptr<Enemy>> m_targets;
    std::vector<Reward> m_rewards;
    std::function<void()> m_onComplete;

public:
    Quest(std::string title, std::vector<std::shared_ptr<Enemy>> targets,
          std::vector<Reward> rewards, std::function<void()> onComplete = {});

    void Accept();
    [[nodiscard]] bool CanComplete() const;
    void Complete(Hero& hero);
    void Fail();
    [[nodiscard]] QuestState GetState() const { return m_state; }
    [[nodiscard]] std::string Describe() const override;
};

class Location final : public IDescribable
{
private:
    std::string m_name;
    bool m_isOpen;
    std::vector<std::weak_ptr<Location>> m_neighbors;
    std::vector<std::shared_ptr<NPC>> m_npcs;
    std::vector<std::shared_ptr<Enemy>> m_enemies;
    std::vector<std::shared_ptr<BaseItem>> m_items;

public:
    explicit Location(std::string name, bool isOpen = true);

    static void Connect(const std::shared_ptr<Location>& first, const std::shared_ptr<Location>& second);
    [[nodiscard]] bool CanEnterFrom(const Location& from) const;
    void Open();

    void AddNPC(std::shared_ptr<NPC> npc) { m_npcs.push_back(std::move(npc)); }
    void AddEnemy(std::shared_ptr<Enemy> enemy) { m_enemies.push_back(std::move(enemy)); }
    void AddItem(std::shared_ptr<BaseItem> item) { m_items.push_back(std::move(item)); }
    void RemoveItem(const BaseItem& item);

    [[nodiscard]] std::vector<std::shared_ptr<Location>> GetNeighbors() const;
    [[nodiscard]] const std::vector<std::shared_ptr<NPC>>& GetNPCs() const { return m_npcs; }
    [[nodiscard]] const std::vector<std::shared_ptr<BaseItem>>& GetItems() const { return m_items; }
    [[nodiscard]] std::vector<std::shared_ptr<Enemy>> GetAliveEnemies() const;
    [[nodiscard]] std::string Describe() const override;
};
