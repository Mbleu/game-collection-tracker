#pragma once
#include "Collection.h"
#include "FileManager.h"
#include "UI.h"
#include <unordered_map>
#include <string>
#include <optional>
#include <iostream>

enum class CommandName{add, view, search, update, remove, exit, none};
const std::unordered_map<std::string, CommandName> command_name_map{
    {"add", CommandName::add},
    {"view", CommandName::view},
    {"search", CommandName::search},
    {"update", CommandName::update},
    {"remove", CommandName::remove},
    {"exit", CommandName::exit}};

struct FlaggedArgument
{
    std::string flag;
    std::optional<std::string> value;
};

struct Command
{
    CommandName name;
    std::vector<std::string> positional_arguments;
    std::vector<FlaggedArgument> flagged_arguments;
};

struct FlaggedArgumentSpec
{
    std::string long_name;
    std::string short_name;
    bool required;
    bool takes_value;
};

class Application
{
    private:
        Collection collection;
        FileManager file_manager{"tests/test_data.json"};
        UI ui{std::cin, std::cout};
        bool exit_{false};

        std::expected<Command, std::string> parse_command(const std::vector<Token> &tokens);
        std::expected<void, std::string> execute_command(const Command &command);
        std::expected<void, std::string> add(const Command &command);
        std::expected<void, std::string> view(const Command &command);
        std::expected<void, std::string> search(const Command &command);
        std::expected<void, std::string> update(const Command &command);
        std::expected<void, std::string> remove(const Command &command);
        std::expected<void, std::string> exit(const Command &command);
        std::expected<void, std::string> load();
        std::expected<void, std::string> save();

    public : 
        void run();
};