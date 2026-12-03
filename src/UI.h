#pragma once
#include "Collection.h"
#include "FileManager.h"
#include <string>
#include <unordered_map>
#include <functional>

// Handles user interaction to promote modularity
class UI
{
    private:
        const std::unordered_map<std::string, void (UI::*)(const std::vector<std::string>&)> command_map{
            {"exit", &UI::exit},
            {"add", &UI::add},
            {"remove", &UI::remove},
            {"list", &UI::list},
            {"search", &UI::search},
            {"modify", &UI::modify}
        };

        Collection &collection;
        FileManager file_manager;
        bool exit_{false}; // program closes on next loop when true

        void handle_output(const std::string &user_output) const;
        void handle_input(const std::string &user_input);
        std::expected<std::vector<std::string>, std::string> tokenise(const std::string &input) const;
        void exit(const std::vector<std::string> &args);
        void add(const std::vector<std::string> &args);
        void remove(const std::vector<std::string> &args);
        void list(const std::vector<std::string> &args);
        void search(const std::vector<std::string> &args);
        void modify(const std::vector<std::string> &args);

    public:
        UI(Collection &collection);
        void run();
};