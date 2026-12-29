#include "World.hpp"
#include "GameExceptions.hpp"
#include <algorithm>
#include <utility>

Reward::Reward(int experience, std::shared_ptr<BaseItem> item)
    : m_experience{ experience }, m_item{ std::move(item) } {}

void Reward::Apply(Hero& hero)
{
    if (m_isGranted)
    {
        throw GameException{ "Награда уже выдана." };
    }
    hero.GainExperience(m_experience);
    if (m_item)
    {
        hero.ReceiveItem(std::move(m_item));
    }
    m_isGranted = true;
}

Quest::Quest(std::string title, std::vector<std::shared_ptr<Enemy>> targets,
             std::vector<Reward> rewards, std::function<void()> onComplete)
    : m_title{ std::move(title) }, m_targets{ std::move(targets) },
      m_rewards{ std::move(rewards) }, m_onComplete{ std::move(onComplete) } {}

void Quest::Accept()
{
    if (m_state != QuestState::eAvailable)
    {
        throw GameException{ "Это задание нельзя принять." };
    }
    m_state = QuestState::eActive;
}

bool Quest::CanComplete() const
{
    return m_state == QuestState::eActive
        && std::ranges::none_of(m_targets, [](const auto& enemy) { return enemy->IsAlive(); });
}

void Quest::Complete(Hero& hero)
{
    if (!CanComplete())
    {
        throw GameException{ "Условия задания не выполнены." };
    }
    m_state = QuestState::eCompleted;
    for (Reward& reward : m_rewards)
    {
        reward.Apply(hero);
    }
    if (m_onComplete)
    {
        m_onComplete();
    }
}

void Quest::Fail()
{
    if (m_state == QuestState::eActive)
    {
        m_state = QuestState::eFailed;
    }
}

std::string Quest::Describe() const
{
    static constexpr const char* NAMES[]{ "доступно", "активно", "выполнено", "провалено" };
    return m_title + " — " + NAMES[static_cast<int>(m_state)];
}

Location::Location(std::string name, bool isOpen) : m_name{ std::move(name) }, m_isOpen{ isOpen } {}

void Location::Connect(const std::shared_ptr<Location>& first, const std::shared_ptr<Location>& second)
{
    first->m_neighbors.push_back(second);
    second->m_neighbors.push_back(first);
}

bool Location::CanEnterFrom(const Location& from) const
{
    return m_isOpen && std::ranges::any_of(from.GetNeighbors(),
        [this](const auto& neighbor) { return neighbor.get() == this; });
}

void Location::Open()
{
    m_isOpen = true;
}

void Location::RemoveItem(const BaseItem& item)
{
    std::erase_if(m_items, [&item](const auto& lying) { return lying.get() == &item; });
}

std::vector<std::shared_ptr<Location>> Location::GetNeighbors() const
{
    std::vector<std::shared_ptr<Location>> result;
    for (const auto& neighbor : m_neighbors)
    {
        if (auto location = neighbor.lock())
        {
            result.push_back(std::move(location));
        }
    }
    return result;
}

std::vector<std::shared_ptr<Enemy>> Location::GetAliveEnemies() const
{
    std::vector<std::shared_ptr<Enemy>> alive;
    std::ranges::copy_if(m_enemies, std::back_inserter(alive),
        [](const auto& enemy) { return enemy->IsAlive(); });
    return alive;
}

std::string Location::Describe() const
{
    return m_isOpen ? m_name : m_name + " (путь закрыт)";
}
