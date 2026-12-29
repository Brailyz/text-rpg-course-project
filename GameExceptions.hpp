#pragma once
#include <stdexcept>
#include <string>

class GameException : public std::runtime_error
{
public:
    explicit GameException(const std::string& message) : std::runtime_error{ message } {}
};

class ItemNotOwnedError : public GameException
{
public:
    ItemNotOwnedError() : GameException{ "У героя нет этого предмета." } {}
};

class RequirementError : public GameException
{
public:
    RequirementError(const std::string& item, int experience)
        : GameException{ "«" + item + "»: требуется опыт " + std::to_string(experience) + "." } {}
};
