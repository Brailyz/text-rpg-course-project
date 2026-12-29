#include "Game.hpp"
#include "Battle.hpp"
#include "GameExceptions.hpp"
#include <algorithm>
#include <concepts>
#include <cstdlib>
#include <iostream>
#include <string>

namespace
{
    std::string ReadLine()
    {
        std::string line;
        if (!std::getline(std::cin, line))
        {
            std::exit(0);
        }
        return line;
    }

    int ReadNumber(int max)
    {
        while (true)
        {
            std::cout << "> ";
            const std::string line = ReadLine();
            for (int number = 0; number <= max; ++number)
            {
                if (line == std::to_string(number))
                {
                    return number;
                }
            }
            std::cout << "Введите число от 0 до " << max << ".\n";
        }
    }

    template <std::derived_from<IDescribable> T>
    std::shared_ptr<T> Choose(const std::vector<std::shared_ptr<T>>& options)
    {
        if (options.empty())
        {
            std::cout << "Здесь ничего нет.\n";
            return nullptr;
        }
        for (std::size_t i = 0; i < options.size(); ++i)
        {
            std::cout << i + 1 << ". " << *options[i] << "\n";
        }
        std::cout << "0. Назад\n";
        const int choice = ReadNumber(static_cast<int>(options.size()));
        return choice == 0 ? nullptr : options[choice - 1];
    }
}

void Game::CreateWorld()
{
    auto village = std::make_shared<Location>("Деревня");
    auto forest = std::make_shared<Location>("Тёмный лес");
    auto cave = std::make_shared<Location>("Пещера");
    auto mountain = std::make_shared<Location>("Драконья гора", false);
    Location::Connect(village, forest);
    Location::Connect(forest, cave);
    Location::Connect(forest, mountain);
    m_locations = { village, forest, cave, mountain };
    m_current = village;

    village->AddItem(std::make_shared<Weapon>("Ржавый меч", 7));
    village->AddItem(std::make_shared<Potion>("Малое зелье", 40));
    forest->AddItem(std::make_shared<Armor>("Кольчуга", 5));
    cave->AddItem(std::make_shared<Weapon>("Драконобой", 18, 50));
    cave->AddItem(std::make_shared<Potion>("Большое зелье", 70));

    auto orc = std::make_shared<Orc>("Орк-разбойник", std::make_shared<Potion>("Трофейное зелье", 30));
    auto dragon = std::make_shared<Dragon>("Дракон Игнар");
    forest->AddEnemy(orc);
    cave->AddEnemy(std::make_shared<Orc>("Орк-страж", std::make_shared<Armor>("Латы стража", 8, 50)));
    cave->AddEnemy(std::make_shared<Orc>("Орк-дозорный"));
    mountain->AddEnemy(dragon);

    auto elder = std::make_shared<NPC>("Староста", "Деревне нужна помощь.");
    elder->AddQuest(std::make_shared<Quest>("Победить орка в лесу (откроет путь на гору)",
        std::vector<std::shared_ptr<Enemy>>{ orc },
        std::vector<Reward>{ Reward{ 30, std::make_shared<Potion>("Зелье старосты", 50) } },
        [mountain] { mountain->Open(); std::cout << "Открыт путь: Драконья гора!\n"; }));
    m_mainQuest = std::make_shared<Quest>("Главное задание: победить дракона",
        std::vector<std::shared_ptr<Enemy>>{ dragon }, std::vector<Reward>{ Reward{ 100 } });
    elder->AddQuest(m_mainQuest);
    village->AddNPC(elder);
    village->AddNPC(std::make_shared<NPC>("Охотник",
        "Дракон каждый третий ход дышит пламенем — в этот момент защищайся. Меч для него лежит в пещере."));
}

void Game::Travel()
{
    const auto target = Choose(m_current->GetNeighbors());
    if (!target)
    {
        return;
    }
    if (!target->CanEnterFrom(*m_current))
    {
        throw GameException{ "Путь туда ещё закрыт." };
    }
    m_current = target;
}

void Game::TalkToNPC()
{
    const auto npc = Choose(m_current->GetNPCs());
    if (!npc)
    {
        return;
    }
    std::cout << npc->Talk(*m_hero) << "\n";

    for (const auto& quest : m_hero->GetQuests())
    {
        if (npc->CheckQuest(quest))
        {
            quest->Complete(*m_hero);
            std::cout << "Задание: " << *quest << "\n";
        }
    }
    if (m_mainQuest->GetState() == QuestState::eCompleted)
    {
        return;
    }
    const auto offered = npc->OfferQuests();
    if (offered.empty())
    {
        return;
    }
    std::cout << "Доступные задания:\n";
    if (const auto quest = Choose(offered))
    {
        m_hero->AcceptQuest(quest);
        std::cout << "Задание принято.\n";
    }
}

void Game::PickUpItem()
{
    if (const auto item = Choose(m_current->GetItems()))
    {
        m_current->RemoveItem(*item);
        m_hero->ReceiveItem(item);
    }
}

void Game::UseInventory()
{
    if (const auto item = Choose(m_hero->GetInventory().GetItems()))
    {
        m_hero->Use(item);
        std::cout << *m_hero << "\n";
    }
}

void Game::Fight()
{
    const auto enemies = m_current->GetAliveEnemies();
    if (enemies.empty())
    {
        std::cout << "Врагов здесь нет.\n";
        return;
    }
    Battle battle{ *m_hero, enemies };
    battle.Start();

    while (!battle.IsFinished())
    {
        std::cout << "\n" << *m_hero << "\n";
        for (const auto& enemy : m_current->GetAliveEnemies())
        {
            std::cout << "Враг: " << *enemy << "\n";
        }
        std::cout << "1. Атаковать  2. Защищаться  3. Использовать предмет  4. Мощный удар\n";
        try
        {
            switch (ReadNumber(4))
            {
            case 1:
            {
                const auto target = Choose(m_current->GetAliveEnemies());
                if (!target) { continue; }
                battle.HeroAttack(*target);
                break;
            }
            case 2:
                battle.HeroDefend();
                break;
            case 3:
            {
                const auto item = Choose(m_hero->GetInventory().GetItems());
                if (!item) { continue; }
                battle.HeroUseItem(item);
                break;
            }
            case 4:
            {
                const auto target = Choose(m_current->GetAliveEnemies());
                if (!target) { continue; }
                battle.HeroPowerStrike(*target);
                break;
            }
            default:
                continue;
            }
        }
        catch (const GameException& error)
        {
            std::cout << error.what() << "\n";
            continue;
        }
        battle.EnemyTurn();
    }

    if (battle.IsVictory())
    {
        std::cout << "Победа!\n";
        battle.GiveRewards();
    }
    else
    {
        m_hero->FailActiveQuests();
    }
}

void Game::ShowStatus() const
{
    std::cout << *m_hero << "\nИнвентарь:\n";
    for (const auto& item : m_hero->GetInventory().GetItems())
    {
        std::cout << "  " << *item << "\n";
    }
    std::cout << "Задания:\n";
    for (const auto& quest : m_hero->GetQuests())
    {
        std::cout << "  " << *quest << "\n";
    }
}

void Game::Run()
{
    std::cout << "=== Тень дракона ===\nВведите имя героя: ";
    std::string name = ReadLine();
    std::erase(name, '\0');
    m_hero = std::make_unique<Hero>(name.empty() ? "Странник" : name);
    CreateWorld();

    while (m_hero->IsAlive() && m_mainQuest->GetState() != QuestState::eCompleted)
    {
        std::cout << "\n--- " << m_current->Describe() << " ---\n";
        for (const auto& enemy : m_current->GetAliveEnemies())
        {
            std::cout << "Здесь враг: " << *enemy << "\n";
        }
        std::cout << "1. Идти  2. Поговорить  3. Подобрать предмет  4. Инвентарь\n"
                     "5. Сражаться  6. О герое  0. Выход\n";
        try
        {
            switch (ReadNumber(6))
            {
            case 1: Travel(); break;
            case 2: TalkToNPC(); break;
            case 3: PickUpItem(); break;
            case 4: UseInventory(); break;
            case 5: Fight(); break;
            case 6: ShowStatus(); break;
            default: return;
            }
        }
        catch (const GameException& error)
        {
            std::cout << error.what() << "\n";
        }
    }

    std::cout << (m_hero->IsAlive() ? "\nДракон повержен. Победа!\n"
                                    : "\nГерой погиб. Игра окончена.\n");
}
