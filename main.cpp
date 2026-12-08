#include "Character.hpp"
#include "DamagePolicies.hpp"
#include "Enemy.hpp"
#include "Gold.hpp"
#include "ISellable.hpp"
#include "Potion.hpp"
#include "PotionSize.hpp"
#include "QuestItem.hpp"
#include "Reward.hpp"
#include "Shop.hpp"
#include "Weapon.hpp"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <ranges>
#include <span>
#include <string>
#include <vector>

namespace
{
    void PrintSection(const std::string& title)
    {
        std::cout << "\n===== " << title << " =====\n";
    }

    // обобщенная лямбда
    const auto printAll = [](auto&& container) {
        for (const auto& element : container)
        {
            std::cout << element << "; ";
        }

        std::cout << '\n';
        };

    void DemoContainers()
    {
        PrintSection("1. Containers: vector, array, span, list, map");

        // vector
        std::vector<std::unique_ptr<BaseItem>> loot;
        loot.push_back(std::make_unique<Weapon>("Bow", "Elven bow", 10, ItemEffect{ "Wind", 3 }));
        loot.push_back(std::make_unique<Potion>("Small potion", "Tastes like berries",
            HealFor(PotionSize::eSmall), ItemEffect{ "Heal", 1 }));
        loot.push_back(std::make_unique<QuestItem>("Golden key", "Opens the castle gate"));

        std::cout << "-- vector<unique_ptr<BaseItem>>, items: " << loot.size() << '\n';
        for (const auto& item : loot)
        {
            std::cout << *item << '\n';
        }

        // array
        std::cout << "\n-- array: healing by potion size\n";
        std::cout << "small " << HealFor(PotionSize::eSmall) << ", medium " << HealFor(PotionSize::eMedium)
            << ", large " << HealFor(PotionSize::eLarge) << '\n';

        // span
        const std::vector<std::int32_t> found{ 10, 10 };
        std::cout << "\n-- span:\n";
        std::cout << "all sizes (array):      " << TotalHealing(HEAL_BY_SIZE) << '\n';
        std::cout << "two potions (vector):   " << TotalHealing(found) << '\n';
        std::cout << "two smallest (span):    " << TotalHealing(std::span{ HEAL_BY_SIZE }.first(2)) << '\n';

        // list
        std::list<std::string> turnOrder{ "Hero", "Goblin", "Wolf" };
        turnOrder.insert(std::next(turnOrder.begin(), 2), "Archer");

        std::cout << "\n-- list: turn order\n";
        printAll(turnOrder);

        // map
        const std::map<std::string, Reward> rewards{
            { "Wolf", ExperienceReward{ 40 } },
            { "Goblin", GoldReward{ Gold{ 25 } } },
            { "Troll", ItemReward{ std::make_shared<Potion>("Troll blood", "Thick and warm",
                HealFor(PotionSize::eLarge), ItemEffect{ "Regen", 3 }) } },
        };

        std::cout << "\n-- map: reward by enemy name\n";
        for (const auto& [enemyName, reward] : rewards)
        {
            std::cout << enemyName << ": " << DescribeReward(reward) << '\n';
        }

        std::cout << std::boolalpha;
        std::cout << "reward for Wolf exists: " << rewards.contains("Wolf") << '\n';
        std::cout << "reward for Dragon exists: " << rewards.contains("Dragon") << '\n';

        std::cout << "--- end of scope ---\n";
    }

    void DemoItemAlgorithms()
    {
        PrintSection("2. Algorithms on items: Inventory and Shop");

        Character hero{ "Hero", 100, 100 };
        auto sword = std::make_shared<Weapon>("Runic sword", "A sword with a runic edge", 15, ItemEffect{ "Fire", 5 });
        auto axe = std::make_shared<Weapon>("Axe", "Heavy axe", 20, ItemEffect{ "Ice", 4 });
        auto potion = std::make_shared<Potion>("Healing potion", "Restores health", HealFor(PotionSize::eLarge), ItemEffect{ "Heal", 2 });
        auto key = std::make_shared<QuestItem>("Golden key", "Opens the castle gate");

        hero.AddItem(sword);
        hero.AddItem(axe);
        hero.AddItem(potion);
        hero.AddItem(key);

        std::cout << "\n-- sort by name:\n";
        hero.SortInventoryByName();
        hero.ShowInventory();

        std::cout << "\n-- views::filter + views::transform: value of unsold items\n";
        std::cout << hero.GetInventoryValue() << '\n';

        std::cout << "\n-- copy_if + max_element: most expensive unsold item\n";
        const auto best = hero.FindMostExpensiveItem();
        std::cout << (best != nullptr ? best->GetTitle() : "nothing") << '\n';

        std::cout << "\n-- find_if: item by name, then sell it\n";
        const auto found = hero.FindItem("Axe");
        if (found != nullptr)
        {
            auto* sellable = dynamic_cast<ISellable*>(found.get());
            if (sellable != nullptr)
            {
                sellable->Sell("Merchant");
            }
        }

        std::cout << "value after the sale: " << hero.GetInventoryValue() << '\n';

        std::cout << "\n-- erase_if: remove sold items\n";
        std::cout << "removed: " << hero.RemoveSoldItems() << '\n';
        std::cout << "has axe: " << std::boolalpha << (hero.FindItem("Axe") != nullptr) << '\n';

        std::cout << "\n-- Shop<Weapon>: sort, min_element, max_element, remove_if\n";
        Shop<Weapon> smithy{ "Smithy" };
        smithy.Add(std::make_unique<Weapon>("Axe", "Heavy axe", 20, ItemEffect{ "Ice", 4 }));
        smithy.Add(std::make_unique<Weapon>("Dagger", "Short and sharp", 8, ItemEffect{ "None", 0 }));
        smithy.Add(std::make_unique<Weapon>("Bow", "Elven bow", 10, ItemEffect{ "Wind", 3 }));

        smithy.SortByPrice();

        std::cout << "cheapest: " << smithy.FindCheapest()->GetName() << '\n';
        std::cout << "most expensive: " << smithy.FindMostExpensive()->GetName() << '\n';

        smithy.SellAt(0, "Hero");
        const auto removedCount = smithy.RemoveSold();
        std::cout << "removed sold: " << removedCount << ", left: " << smithy.Size() << '\n';

        std::cout << "--- end of scope ---\n";
    }

    void DemoEnemyAlgorithms()
    {
        PrintSection("3. Algorithms on enemies: any_of, copy_if, find_if, transform, sort");

        std::vector<Enemy> wave;
        wave.emplace_back("Goblin", 30, [](std::int32_t) { return 5; });
        wave.emplace_back("Wolf", 45, [](std::int32_t) { return 8; });
        wave.emplace_back("Bandit", 20, [](std::int32_t round) { return 4 + round; });
        wave.emplace_back("Troll", 80, [](std::int32_t round) { return 4 * round; });

        wave[2].TakeDamage(25);

        const auto isAlive = [](const Enemy& enemy) { return enemy.IsAlive(); };

        std::cout << std::boolalpha;
        std::cout << "someone is defeated: " << std::ranges::any_of(wave, [](const Enemy& enemy) { return !enemy.IsAlive(); }) << '\n';

        std::vector<Enemy> alive;
        std::ranges::copy_if(wave, std::back_inserter(alive), isAlive);
        std::cout << "alive: " << alive.size() << " of " << wave.size() << '\n';

        const auto byHealth = [](const Enemy& left, const Enemy& right) {
            return left.GetHealth() < right.GetHealth();
            };

        const auto weakest = std::ranges::min_element(alive, byHealth);
        const auto strongest = std::ranges::max_element(alive, byHealth);
        std::cout << "weakest: " << weakest->GetName() << ", strongest: " << strongest->GetName() << '\n';

        const std::int32_t round = 3;
        const auto dangerous = std::ranges::find_if(alive, [round](const Enemy& enemy) {
            return enemy.Attack(round) >= 10;
            });

        if (dangerous != alive.end())
        {
            std::cout << "first one who hits for 10+ in round " << round << ": " << dangerous->GetName() << '\n';
        }

        std::ranges::sort(alive, [](const Enemy& left, const Enemy& right) {
            return left.GetHealth() > right.GetHealth();
            });

        std::vector<std::string> names;
        std::ranges::transform(alive, std::back_inserter(names), [](const Enemy& enemy) {
            return enemy.GetName();
            });

        std::list<std::string> turnOrder{ "Hero" };
        std::ranges::copy(names, std::back_inserter(turnOrder));
        std::cout << "turn order: ";
        printAll(turnOrder);

        const auto wolf = std::ranges::find(turnOrder, std::string{ "Wolf" });
        if (wolf != turnOrder.end())
        {
            turnOrder.erase(wolf);
        }

        std::cout << "after Wolf runs away: ";
        printAll(turnOrder);

        const auto attackInRound = [round](const Enemy& enemy) { return enemy.Attack(round); };
        auto attacks = alive | std::views::transform(attackInRound);
        std::cout << "attacks in round " << round << " (views::transform): ";
        printAll(attacks);

        auto aliveNames = wave
            | std::views::filter(isAlive)
            | std::views::transform([](const Enemy& enemy) { return enemy.GetName(); });
        std::cout << "alive names (views::filter + views::transform): ";
        printAll(aliveNames);

        const auto defeated = std::erase_if(wave, [](const Enemy& enemy) { return !enemy.IsAlive(); });
        std::cout << "removed defeated: " << defeated << ", left: " << wave.size() << '\n';
    }

    void DemoVariant()
    {
        PrintSection("4. std::variant and std::visit: rewards");

        Character hero{ "Hero", 100, 100 };

        const std::vector<Reward> rewards{
            GoldReward{ Gold{ 25 } },
            ExperienceReward{ 40 },
            ItemReward{ std::make_shared<Potion>("Troll blood", "Thick and warm", HealFor(PotionSize::eLarge), ItemEffect{ "Regen", 3 }) },
            GoldReward{ Gold{ 10 } },
        };

        for (const Reward& reward : rewards)
        {
            std::cout << "reward: " << DescribeReward(reward) << '\n';
            ApplyReward(hero, reward);
        }

        hero.ShowInfo();

        const auto goldRewards = std::ranges::count_if(rewards, [](const Reward& reward) {
            return std::get_if<GoldReward>(&reward) != nullptr;
            });
        std::cout << "gold rewards: " << goldRewards << '\n';

        std::cout << "--- end of scope ---\n";
    }

    void DemoCapture()
    {
        PrintSection("5. Lambda capture: by value, by reference, [this]");

        std::vector<std::unique_ptr<Weapon>> arsenal;
        arsenal.push_back(std::make_unique<Weapon>("Dagger", "Short and sharp", 10, ItemEffect{ "None", 0 }));
        arsenal.push_back(std::make_unique<Weapon>("Bow", "Elven bow", 15, ItemEffect{ "Wind", 3 }));
        arsenal.push_back(std::make_unique<Weapon>("Axe", "Heavy axe", 20, ItemEffect{ "Ice", 4 }));
        arsenal.push_back(std::make_unique<Weapon>("Hammer", "Slow and heavy", 25, ItemEffect{ "Quake", 6 }));

        std::int32_t minDamage = 10;

        const auto byValue = [minDamage](const std::unique_ptr<Weapon>& weapon) {
            return weapon->GetDamage() > minDamage;
            };

        const auto byReference = [&minDamage](const std::unique_ptr<Weapon>& weapon) {
            return weapon->GetDamage() > minDamage;
            };

        minDamage = 18;

        std::cout << "minDamage changed to " << minDamage << '\n';
        std::cout << "by value (still compares with 10):  " << std::ranges::count_if(arsenal, byValue) << '\n';
        std::cout << "by reference (compares with 18):    " << std::ranges::count_if(arsenal, byReference) << '\n';

        std::cout << "\n-- [this]: potion that does not waste healing\n";
        Character hero{ "Hero", 100, 100 };
        auto largePotion = std::make_shared<Potion>("Large potion", "Bitter", HealFor(PotionSize::eLarge), ItemEffect{ "Heal", 3 });
        auto mediumPotion = std::make_shared<Potion>("Medium potion", "Sweet", HealFor(PotionSize::eMedium), ItemEffect{ "Heal", 2 });
        hero.AddItem(largePotion);
        hero.AddItem(mediumPotion);

        hero.TakeDamage(40);
        const auto useful = hero.FindUsefulPotion();
        std::cout << "missing 40 health, useful: " << (useful != nullptr ? useful->GetName() : "none") << '\n';

        hero.TakeDamage(35);
        const auto usefulNow = hero.FindUsefulPotion();
        std::cout << "missing 75 health, useful: " << (usefulNow != nullptr ? usefulNow->GetName() : "none") << '\n';

        std::cout << "--- end of scope ---\n";
    }

    void DemoFunctionField()
    {
        PrintSection("6. std::function in a field: enemy attack rule");

        Character hero{ "Hero", 200, 200 };
        hero.SetDamagePolicy(std::make_unique<LightArmor>());

        Enemy goblin{ "Goblin", 30, [](std::int32_t) { return 10; } };

        std::cout << "-- steady attack:\n";
        for (std::int32_t round = 1; round <= 3; ++round)
        {
            hero.TakeDamage(goblin.Attack(round));
        }

        const std::int32_t rage = 3;
        goblin.SetAttackRule([rage](std::int32_t round) { return rage * round; });

        std::cout << "-- enraged attack:\n";
        for (std::int32_t round = 1; round <= 3; ++round)
        {
            hero.TakeDamage(goblin.Attack(round));
        }

        std::cout << "--- end of scope ---\n";
    }

    void DemoGenericLambda()
    {
        PrintSection("7. Generic lambda");

        const std::vector<Gold> prices{ Gold{ 100 }, Gold{ 200 }, Gold{ 80 } };
        const std::list<std::string> names{ "Axe", "Bow", "Dagger" };
        const std::vector<std::int32_t> heals{ 10, 25, 50 };

        std::cout << "vector<Gold>:         ";
        printAll(prices);
        std::cout << "list<string>:         ";
        printAll(names);
        std::cout << "vector<int32_t>:      ";
        printAll(heals);

        const auto printVector = []<typename T>(const std::vector<T>&values) {
            std::cout << "vector of " << values.size() << ": ";
            printAll(values);
        };
        printVector(prices);

        const std::vector<Reward> rewards{ GoldReward{ Gold{ 25 } }, ExperienceReward{ 40 }, GoldReward{ Gold{ 10 } } };

        Gold total{};
        for (const Reward& reward : rewards)
        {
            std::visit([&total](const auto& concrete) {
                if constexpr (requires { concrete.amount; })
                {
                    total += concrete.amount;
                }
                }, reward);
        }

        std::cout << "gold in rewards: " << total << '\n';
    }
}

int main()
{
    DemoContainers();
    DemoItemAlgorithms();
    DemoEnemyAlgorithms();
    DemoVariant();
    DemoCapture();
    DemoFunctionField();
    DemoGenericLambda();

    std::cout << "\nTotal objects created: " << BaseItem::GetCreatedCount() << '\n';
    return 0;
}
