#pragma once
#include "Collection.h"
#include "FileManager.h"
#include <string>
#include <unordered_map>
#include <functional>

enum class Command{exit, add, remove, list, search, modify};
std::unordered_map<std::string, Command> commands{
    {"exit", Command::exit},
    {"add", Command::add},
    {"remove", Command::remove},
    {"list", Command::list},
    {"search", Command::search},
    {"modify", Command::modify}
};

enum class Flag{id, title, date_published, publisher, genre, complete};
std::unordered_map<std::string, Flag> commands{
    {"-id", Flag::id},
    {"-title", Flag::title},
    {"-date", Flag::date_published},
    {"-pub", Flag::publisher},
    {"-genre", Flag::genre},
    {"-comp", Flag::complete}
};

struct TokenInputStream : public std::istream
{
    std::istream is;
    TokenInputStream get_token(std::string &s);
    TokenInputStream operator>>(std::string &s);
};

// Handles user interaction to promote modularity
class UI
{
    private:
        Collection &collection;
        FileManager file_manager;
        bool exit_flag{false}; // program closes on next loop when true
        std::istream{std::cin};


        std::string get_input() const;
        void handle_output(const std::string &user_output) const;
        void handle_input(const std::string &user_input);
        void exit(const std::vector<CommandArg>);
        void add(const std::vector<CommandArg>);
        void remove(const std::vector<CommandArg>);
        void list(const std::vector<CommandArg>);
        void search(const std::vector<CommandArg>);
        void modify(const std::vector<CommandArg>);

    public:
        UI(Collection &collection);
        void run();
};