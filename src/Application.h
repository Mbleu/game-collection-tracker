#pragma once
#include "Collection.h"
#include "Command.h"
#include "UI.h"
#include <string>
#include <vector>
#include <iostream>
#include <optional>

std::expected<CommandSpecification, std::string> find_command_spec(const std::string &command_name, const std::vector<CommandSpecification> &command_specs);
std::expected<CommandSpecification::OptionalArgumentSpecification, std::string> find_option_spec(const std::string &option_key, const std::vector<CommandSpecification::OptionalArgumentSpecification> &option_specs);

class Application
{
    private:
        Collection collection;
        const std::string collection_file_path{"data/collection_data.json"};
        const std::string command_specs_file_path{"resources/commands.json"};
        std::vector<CommandSpecification> command_specs;
        UI ui{std::cin, std::cout};
        bool exit_{false};
        
        std::expected<Command, std::string> parse_command(std::deque<Token> &tokens);
        std::expected<void, std::string> execute(const AddCommand &command);
        std::expected<void, std::string> execute(const ViewCommand &command);
        std::expected<void, std::string> execute(const SearchCommand &command);
        std::expected<void, std::string> execute(const UpdateCommand &command);
        std::expected<void, std::string> execute(const RemoveCommand &command);
        std::expected<void, std::string> execute(const ExitCommand &command);

    public : 
        void run();
};