#include "UI.h"
#include <iostream>
#include <sstream>
#include <regex>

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
    if (!args.empty()){
        handle_output("Exit takes no arguments.");
        return;
    }

    exit_ = true;
    handle_output("exiting");
}

// Add game to collection
void UI::add(const std::vector<std::string> &args)
{
    if (args.empty()){
        handle_output("Title must be specified.");
        return;
    }

    if (args.size() > 1)
    {
        handle_output("Too many arguments.");
        return;
    }

    if (args.front().front() == '-')
    {
        handle_output("Title cannot start with -.");
        return;
    }

    auto result{collection.add_game(args.front())};

    if (result)
    {
        handle_output("Title added.");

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
    if (args.empty()){
        handle_output("Title must be specified.");
        return;
    }

    if (args.size() > 1)
    {
        handle_output("Too many arguments.");
        return;
    }

    if (args.front().front() == '-')
    {
        handle_output("Title cannot start with -.");
        return;
    }

    auto result{collection.remove_game(args.front())};

    if (result)
    {
        handle_output("Title removed.");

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
    if (!args.empty()){
        handle_output("List takes no arguments.");
        return;
    }

    const auto &games{collection.get_games()};

    if (games.empty())
        handle_output("Game collection empty.");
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

// Search for a game in the collection
void UI::search(const std::vector<std::string> &args)
{
    // These must be optional because an empty string is different to no string
    std::optional<std::string> title;
    std::optional<std::string> year;
    std::optional<std::string> publisher;
    std::optional<std::string> genre;

    std::optional<std::string> *option_value{nullptr};
    for (auto it{args.begin()}; it < args.end(); ++it)
    {
        // Handle -options
        if (it->starts_with("-"))
        {
            if (option_value){
                handle_output("Missing value after option.");
                return;
            }

            if (*option_value){
                handle_output("Each option can only be used once per command.");
                return;
            }

            std::string option{it->begin() + 1, it->end()};

            if (option == "title" || option == "t")
                option_value = &title;
            if (option == "year" || option == "y")
                option_value = &year;
            if (option == "publisher" || option == "p")
                option_value = &publisher;
            if (option == "genre" || option == "g")
                option_value = &genre;
            else{
                handle_output("Unrecognised option.\n Search options are -title, -year, -publisher, -genre, -t, -y, -p, -g.");
                return;
            }
        }

        // Handle values
        if (!option_value){
            handle_output("Missing option for value.");
            return;
        }

        **option_value = *it;
        option_value = nullptr;
    }

    const auto &result{collection.search(title, year, publisher, genre)};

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
    if (args.empty()){
        handle_output("Title to modify not specified.");
        return;
    }

    std::string title{args.front()};

    // These must be optional because an empty string is different to no string
    std::optional<std::string> new_title;
    std::optional<Date> new_date;
    std::optional<std::string> new_publisher;
    std::optional<std::string> new_genre;

    for (auto it{args.begin() + 1}; (it + 1) < args.end(); it += 2)
    {
        const std::string &option{*it};
        const std::string &value{*(it + 1)};

        if (option == "-title" || option == "-t")
            new_title = value;
        else if (option == "-date" || option == "-d")
        {
            static const std::regex date_pattern(R"((\d{2})/(\d{2})/(\d{4}))");
            std::smatch match;

            if (!std::regex_match(value, match, date_pattern)){
                handle_output("Unrecognised date. Format is dd/mm/yyyy");
                return;
            }
            
            int day{std::stoi(match[1])}, month{std::stoi(match[2])}, year{std::stoi(match[3])};
            auto result{Date::create(day, month, year)};
            if (!result){
                handle_output(result.error());
                return;
            }

            new_date = result.value();
        }
        else if (option == "-publisher" || option == "-p")
            new_publisher = value;
        else if (option == "-genre" || option == "-g")
            new_genre = value;
        else{
            handle_output("Unrecognised option.\n Modify options are -title, -date, -publisher, -genre, -t, -d, -p, -g.");
            return;
        }
    }

    if (!new_title && !new_date && !new_publisher && !new_genre){
        handle_output("No options specified. \n Modify options are -title, -date, -publisher, -genre, -t, -d, -p, -g.");
        return;
    }

    auto modify_result{collection.modify_game(title, new_title, new_date, new_publisher, new_genre)};
    if (!modify_result){
        handle_output(modify_result.error());
        return;
    }

    auto save_result{file_manager.save()};
    if (!save_result){
        handle_output("Could not save: " + save_result.error());
        return;
    }
}