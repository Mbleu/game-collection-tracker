#pragma once
#include "Collection.h"
#include <string>
#include <expected>


class FileManager{
    private:
        std::string file_path;

    public:
        FileManager(std::string file_path);
        std::expected<Collection, std::string> load();
        std::expected<void, std::string> save(const Collection &collection);
};