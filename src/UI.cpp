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

    while (!exit_flag)
    {
        std::string user_input{get_input()};
        handle_input(user_input);
    }
}

// Waits for user input from console and returns it
std::string UI::get_input() const
{
    // Prompt user
    handle_output("> ");

    std::string user_input;
    if (!std::getline(std::cin, user_input))
        throw "Input stream entered bad state";
    return user_input;
}

// Outputs a string to console
void UI::handle_output(const std::string &user_output) const
{
    std::cout << user_output << '\n';
}

std::istream &token_stream(std::string &token)
{
    std::istream &is{std::cin};
    std::istream *istream_ptr{&std::cin};

    return std::cin;
}

std::expected<std::optional<std::string>, std::string> get_token()
{
    char c;
    std::string token;
    bool in_quote{false};

    // Skip leading whitespace
    while (std::cin.get(c) && std::isspace(static_cast<unsigned char>(c)))
        ;
    std::cin.putback(c);

    // Token stops at next whitespace that's not inside a quote
    while (std::cin.get(c) && (!std::isspace(c) || in_quote))
    {
        if (c == '"')
            in_quote = !in_quote;
        else
            token.push_back(c);
    }

    if (in_quote)
        return std::unexpected("Unterminated quote."); // fail

    return token; // success
}

// Parses input
void UI::handle_input(const std::string &user_input)
{
    // Track our position in the string
    auto it{user_input.begin()};

    // Skip leading whitespace
    while (it < user_input.end() && std::isspace(*it))
        ++it;

    // Get command
    std::string command_str;
    while (it < user_input.end() && !std::isspace(*it))
    {
        command_str.push_back(*it);
        ++it;
    }

    // Get arguments
    while (it < user_input.end())
    {
        // Skip leading whitespace
        while (it < user_input.end() && std::isspace(*it))
            ++it;

        if (it < user_input.end() && *it == '"')

            while (it < user_input.end() && std::isspace(*it))
    }

    std::istringstream iss{user_input};

    // Get command
    std::string command_str;
    iss >> command_str;
    auto command_it{commands.find(command_str)};
    if (command_it == commands.end())
        handle_output("Command not recognised.");
    Command command{command_it->second};

    iss.str

        std::vector<std::string>
            tokens;
    std::string token;
    while (iss >> token)
    {
        if (token.starts_with("--"))
        {
            tokens.push_back(token);
        }
        else if (token.starts_with('"'))
        {
            std::string temp_token;
            while (iss >> temp_token && temp_token.ends_with('"'))
                temp_token.iss.getline(iss, , '"');
        }
    }

    std::string temp;
    while (iss >> temp)
    {
        if (temp.front() == '-')
        {
        }
        else
            (temp.front() == '"')
    }

    // Get arguments
    std::vector<std::string> args;

    while (iss)
    {
        iss >> std::ws;

        std::string arg;

        // Value arguments
        if (iss.peek() == '"')
        {
            iss.get();
            iss.getline(iss, arg, '"');
        }
        else
            iss >> arg;

        switch (c)
        {
            case '-'
            if (c == '-')
            return 
        }
        if (std::isspace(c))
            continue;
        iss >> std::ws;
        if (iss.peek()
    }

    std::string arg;
    iss >> arg;

    while (iss >> std::ws && iss.get())

        std::function<void(const std::vector<CommandArg> &)>
            command_function;

    // Choose command function
    if (command == "exit")
        command_function = exit;
    else if (command == "add")
        command_function = add;
    else if (command == "remove")
        command_function = remove;
    else if (command == "list")
        command_function = list;
    else if (command == "search")
        command_function = search;
    else if (command == "modify")
        command_function = modify;
    else // unrecognised
        handle_output("Command not recognised.");

    // Get command arguments
    std::vector<CommandArg> command_args;
    while (iss)
    {
        iss >> std::ws;

        iss.get()

        CommandArg command_arg;

        switch (iss.get())
        {
            // Get argument type
            case '-':
            {
                iss >> command_arg.type;
                break;
            }
            // Get argument value
            case '"':
            {
                std::getline(iss, command_arg.value, '"');
                break;
            }
            default:
            {
                handle_output("Invalid argument format.");
                return;
            }
            }

            command_args.push_back(command_arg);
    }

    // Call command function, passing the arguments
    command_function(command_args);
}

// Exit, close the program
void UI::exit(const std::string &args)
{
    exit_flag = true;
    handle_output("exiting");
}

// Add game to collection
void UI::add(const std::string &args)
{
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
void UI::remove(const std::string &args)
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
void UI::list(const std::string &args)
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
void UI::search(const std::string &args)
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
void UI::modify(const std::string &args)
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