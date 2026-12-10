#pragma once
#include "Collection.h"
#include "Command.h"
#include <string>
#include <expected>


class FileManager{
    private:
        std::string collection_file_path;
        std::string command_file_path;

    public:
        FileManager(std::string collection_file_path);
        std::expected<Collection, std::string> load();
        std::expected<void, std::string> save(const Collection &collection);
        std::expected<std::vector<CommandSpecification>, std::string> load_commands();
};