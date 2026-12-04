#include "Character.hpp"
#include "DamagePolicies.hpp"
#include "GameExceptions.hpp"
#include "GameMath.hpp"
#include "Gold.hpp"
#include "Potion.hpp"
#include "QuestItem.hpp"
#include "Shop.hpp"
#include "Weapon.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace
{
    void PrintSection(const std::string& title)
    {
        std::cout << "\n===== " << title << " =====\n";
    }

    void PrintFound(const std::shared_ptr<BaseItem>& item)
    {
        if (item == nullptr)
        {
            std::cout << "Not found\n";
            return;
        }

        std::cout << "Found: " << item->GetTitle() << '\n';
    }

    void DemoOverloading()
    {
        PrintSection("1. Function overloading: FindItem");

        Character hero{ "Hero", 100, 100 };
        auto sword = std::make_shared<Weapon>("Runic sword", "A sword with a runic edge", 15, ItemEffect{ "Fire", 5 });
        auto potion = std::make_shared<Potion>("Healing potion", "Restores health", 25, ItemEffect{ "Heal", 2 });

        hero.AddItem(sword);
        hero.AddItem(potion);

        std::cout << "-- by name (string_view version):\n";
        PrintFound(hero.FindItem("Healing potion"));

        std::cout << "-- by inventory number (int version):\n";
        PrintFound(hero.FindItem(sword->GetInventoryNumber()));

        std::cout << "-- missing item:\n";
        PrintFound(hero.FindItem("Dragon scale"));
        PrintFound(hero.FindItem(1));

        std::cout << "--- end of scope ---\n";
    }

    void DemoOperators()
    {
        PrintSection("2. Operator overloading: Gold and items");

        const Gold arrowPrice{ 3 };
        const Gold swordPrice{ 150 };

        Gold total = arrowPrice * 20 + swordPrice;
        std::cout << "20 arrows + sword: " << total << '\n';

        total += Gold{ 15 };
        std::cout << "after += 15:       " << total << '\n';

        Gold reward{ 5 };
        reward *= 4;
        std::cout << "5 gold *= 4:       " << reward << '\n';
        std::cout << "20 * arrow:        " << 20 * arrowPrice << '\n';

        std::cout << std::boolalpha;
        std::cout << "arrow < sword:     " << (arrowPrice < swordPrice) << '\n';
        std::cout << "arrow == 3 gold:   " << (arrowPrice == Gold{ 3 }) << '\n';
        std::cout << "arrow != sword:    " << (arrowPrice != swordPrice) << '\n';
        std::cout << "total >= sword:    " << (total >= swordPrice) << '\n';

        std::cout << "\n-- comparing items (name + type):\n";

        Weapon sword{ "Sword", "Sharp steel blade", 15, ItemEffect{ "Fire", 5 } };
        Weapon bow{ "Bow", "Elven bow", 10, ItemEffect{ "Wind", 3 } };
        Potion sameNamePotion{ "Sword", "Strange name for a potion", 5, ItemEffect{ "Heal", 1 } };
        const auto copy = sword.Clone();

        std::cout << "sword == its clone:       " << (sword == *copy) << '\n';
        std::cout << "sword == bow:             " << (sword == bow) << '\n';
        std::cout << "sword == potion 'Sword':  " << (sword == sameNamePotion) << '\n';
        std::cout << "bow < sword:              " << (bow < sword) << '\n';

        std::cout << "--- end of scope ---\n";
    }

    void DemoOutput()
    {
        PrintSection("3. operator<<: friend and hierarchy");

        std::cout << "Price: " << Gold{ 250 } << '\n';

        std::array<std::unique_ptr<BaseItem>, 3> items{
            std::make_unique<Weapon>("Bow", "Elven bow", 10, ItemEffect{ "Wind", 3 }),
            std::make_unique<Potion>("Mana potion", "Blue and bitter", 10, ItemEffect{ "Focus", 1 }),
            std::make_unique<QuestItem>("Golden key", "Opens the castle gate")
        };

        std::cout << "\n-- through BaseItem&:\n";
        for (const auto& item : items)
        {
            std::cout << *item << '\n';
        }

        std::cout << "--- end of scope ---\n";
    }

    void DemoTemplateFunction()
    {
        PrintSection("4. Function template with a concept: Percent");

        Character hero{ "Hero", 100, 100 };
        hero.SetDamagePolicy(std::make_unique<LightArmor>());
        hero.TakeDamage(30);

        std::cout << "Health: " << Percent(hero.GetHealth(), hero.GetMaxHealth()) << "%\n";

        std::cout << "Experience to next level: " << Percent(37.5, 150.0) << "%\n";

        std::cout << "Mixed arguments: " << Percent<double>(3, 12.0) << "%\n";

        try
        {
            std::cout << Percent(5, 0) << '\n';
        }
        catch (const std::invalid_argument& error)
        {
            std::cout << "Error: " << error.what() << '\n';
        }

        std::cout << "--- end of scope ---\n";
    }

    void DemoTemplateClass()
    {
        PrintSection("5. Class template with a concept: Shop<T>");

        Shop<Weapon> smithy{ "Smithy" };
        smithy.Add(std::make_unique<Weapon>("Bow", "Elven bow", 10, ItemEffect{ "Wind", 3 }));
        smithy.Add(std::make_unique<Weapon>("Axe", "Heavy axe", 20, ItemEffect{ "Ice", 4 }));

        Shop<Potion> alchemist{ "Alchemist" };
        alchemist.Add(std::make_unique<Potion>("Mana potion", "Blue and bitter", 10, ItemEffect{ "Focus", 1 }));
        alchemist.Add(std::make_unique<Potion>("Elixir", "Glowing liquid", 30, ItemEffect{ "Regen", 3 }));

        smithy[0].SetEffectPower(6);
        std::cout << "Smithy item 0 effect power: " << smithy[0].GetEffectPower() << '\n';

        smithy.SellAt(0, "Hero");
        std::cout << smithy.GetName() << ": " << smithy.CountUnsold() << " of " << smithy.Size()
            << " unsold, stock value " << smithy.GetStockValue() << '\n';
        std::cout << alchemist.GetName() << ": " << alchemist.CountUnsold() << " of " << alchemist.Size()
            << " unsold, stock value " << alchemist.GetStockValue() << '\n';

        Shop<ISellable> market{ "Market" };
        market.TakeAll(smithy);
        market.TakeAll(alchemist);

        std::cout << "Market: " << market.Size() << " items, smithy " << smithy.Size()
            << ", alchemist " << alchemist.Size() << '\n';
        std::cout << "Market stock value: " << market.GetStockValue() << '\n';

        std::cout << "--- end of scope ---\n";
    }

    void DemoInventoryValue()
    {
        PrintSection("6. Inventory value");

        Character hero{ "Hero", 100, 100 };
        auto sword = std::make_shared<Weapon>("Hero sword", "Plain but reliable", 14, ItemEffect{ "None", 0 });
        auto potion = std::make_shared<Potion>("Small potion", "Tastes like berries", 15, ItemEffect{ "Heal", 1 });
        auto key = std::make_shared<QuestItem>("Golden key", "Opens the castle gate");

        hero.AddItem(sword);
        hero.AddItem(potion);
        hero.AddItem(key);

        std::cout << "Sellable value: " << hero.GetInventoryValue() << '\n';
        hero.ShowInventory();

        std::cout << "--- end of scope ---\n";
    }
}

int main()
{
    DemoOverloading();
    DemoOperators();
    DemoOutput();
    DemoTemplateFunction();
    DemoTemplateClass();
    DemoInventoryValue();

    std::cout << "\nTotal objects created: " << BaseItem::GetCreatedCount() << '\n';
    return 0;
}
