#pragma once
#include "Collection.h"
#include "FileManager.h"
#include "UI.h"
#include "Command.h"
#include <unordered_map>
#include <string>
#include <optional>
#include <iostream>

class Application
{
    private:
        Collection collection;
        const std::string collection_data_file_path{"data/collection_data.json"};
        const std::string commands_file_path{"resources/commands.json"};
        std::vector<CommandSpecification> command_specs;
        UI ui{std::cin, std::cout};
        bool exit_{false};

        
        std::expected<std::vector<Token>, std::string> get_tokens();
        std::expected<Command, std::string> parse_command(const std::vector<Token> &tokens);
        std::expected<void, std::string> execute_command(const Command &command);
        std::expected<void, std::string> add(const Command &command);
        std::expected<void, std::string> view(const Command &command);
        std::expected<void, std::string> search(const Command &command);
        std::expected<void, std::string> update(const Command &command);
        std::expected<void, std::string> remove(const Command &command);
        std::expected<void, std::string> exit(const Command &command);
        std::expected<void, std::string> load_collection();
        std::expected<void, std::string> save_collection();
        std::expected<void, std::string> load_commands();

    public : 
        void run();
};