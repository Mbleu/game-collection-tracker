#include "UI.h"
#include <iostream>
#include <sstream>

// UI constructor. Stores reference to a collection.
UI::UI(Collection &collection)
    : collection{collection}, file_manager{collection}
{
    // Loads games from file
    auto result{file_manager.load()};
    if (!result)
        handle_output(result.error());
}

// Runs the UI
void UI::run()
{
    handle_output("Collection tracker running, please enter commands.");

    while (!exit_)
    {
        // Prompt user
        handle_output("> ");

        // Get input
        std::string input_line;
        std::getline(std::cin, input_line);

        // Handle input
        handle_input(input_line);
    }
}

// Outputs a string to console
void UI::handle_output(const std::string &user_output) const
{
    std::cout << user_output << '\n';
}

// Turn string into tokens
std::expected<std::vector<std::string>, std::string> UI::tokenise(const std::string &input) const
{
    std::vector<std::string> tokens;
    bool in_quote{false};
    
    // Iterate through characters in input string
    for (auto it{input.begin()}; it < input.end(); ++it)
    {
        std::string token;

        // Skip leading whitespace
        if(std::isspace(static_cast<unsigned char>(*it)))
            continue;

        // Iterate through characters in token
        for (; !std::isspace(static_cast<unsigned char>(*it) || in_quote); ++it)
        {
            // Open or close quote
            if (*it == '"')
                in_quote = !in_quote;
            else
                token.push_back(*it);
        }

        tokens.push_back(token);
    }

    if (in_quote)
        return std::unexpected{"Unterminated quote."};

    return tokens;
}

// Parses input and returns the next token
// Note 3 possible return types:
//  std::expected<std::string> : valid token, including empty string token (useful for clearing values)
//  std::expected<std::nullopt_t> : no token (no more tokens in stream)
//  std::unexpected<std::string> : error with message

// Parses input
void UI::handle_input(const std::string &input)
{
    // Convert input to tokens
    auto result{tokenise(input)};
    if (!result){
        handle_output(result.error());
        return;
    }
    std::vector<std::string> tokens{result.value()};

    // No command
    if (tokens.empty())
        return;

    // First token is command, validate
    auto it{command_map.find(tokens.front())};
    if (it == command_map.end()){
        handle_output("Unrecognised command.");
        return;
    }

    auto command_function{it->second};
    std::vector<std::string> arguments{tokens.begin() + 1, tokens.end()};

    // Invoke command function
    (this->*command_function)(arguments);
}

// Exit, close the program
void UI::exit(const std::vector<std::string> &args)
{
    exit_ = true;
    handle_output("exiting");
}

// Add game to collection
void UI::add(const std::vector<std::string> &args)
{
    for (const auto &token : arg_tokens)
    {
        if (token.front() == '-')
    }

    auto result{collection.add_game(title)};

    if (result)
    {
        handle_output(title + " added");

        auto save_result{file_manager.save()};

        if (!save_result)
            handle_output("Could not save: " + save_result.error());
    }
    else
        handle_output(result.error());
}

// Remove game from collection
void UI::remove(const std::vector<std::string> &args)
{
    const auto &title{args};

    auto result{collection.remove_game(title)};

    if (result)
    {
        handle_output(title + " removed");

        auto save_result{file_manager.save()};

        if (!save_result)
            handle_output("Could not save: " + save_result.error());
    }
    else
        handle_output(result.error());
}

// List all games in collection
void UI::list(const std::vector<std::string> &args)
{
    if (!args.empty())
        handle_output("Invalid arguments for 'list'.");

    const auto &games{collection.get_games()};

    if (games.empty())
        handle_output("no games to list");
    else
    {
        std::string user_output;

        // Put each title on a newline
        for (auto it{games.begin()}; it < games.end(); ++it)
        {
            // Newline for all but the first title
            if (it != games.begin())
                user_output.push_back('\n');

            user_output.append(it->title);
        }

        handle_output(user_output);
    }
}

// Search for a game in the collection by title
void UI::search(const std::vector<std::string> &args)
{
    const auto &title{args};

    const auto &result{collection.search(title)};

    if (result.empty())
        handle_output("no games match search");
    else
    {
        std::string user_output;

        // Put each title on a newline
        for (auto it{result.begin()}; it < result.end(); ++it)
        {
            // Newline for all but the first title
            if (it != result.begin())
                user_output.push_back('\n');

            user_output.append((*it)->title);
        }

        handle_output(user_output);
    }
}

// Modify a title in the collection
void UI::modify(const std::vector<std::string> &args)
{
    const auto &title{args};

    std::
        std::string title_to{get_input()};

    auto result{collection.modify_game(title_from, title_to)};

    if (result)
    {
        handle_output("new title set");

        // Save change to file
        auto save_result{file_manager.save()};

        if (!save_result)
            handle_output("Could not save: " + save_result.error());
    }
    else
        handle_output(result.error());
}