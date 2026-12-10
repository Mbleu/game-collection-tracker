#include "Application.h"
#include <regex>

// Main programme loop
void Application::run()
{
    load_collection();
    load_commands();
    ui.handle_output("Collection tracker running, please enter commands.");

    while(!exit_)
    {
        // prompt user
        ui.prompt();

        // get input
        std::string input{ui.get_input()};

        // convert input to tokens
        auto tokens_result{ui.tokenise(input)};
        if (!tokens_result){
            ui.handle_output(tokens_result.error());
            continue;
        }
        const std::vector<Token> &tokens{tokens_result.value()};

        // parse command
        auto command_result{parse_command(tokens)};
        if (!command_result){
            ui.handle_output(command_result.error());
            continue;
        }
        const Command &command{command_result.value()};

        // execute command
        auto execute_result{execute_command(command)};
        if (!execute_result)
            ui.handle_output(execute_result.error());
    }
}

// Convert tokens into command and its arguments
// Returns command or error msg
std::expected<Command, std::string> Application::parse_command(const std::vector<Token> &tokens)
{
    Command command;

    if (tokens.empty()){
        command.name = CommandName::none;
        return command;
    }

    // Identify command name e.g. add
    auto command_name_map_it{command_name_map.find(tokens[0])};
    if (command_name_map_it == command_name_map.end())
        return std::unexpected{"Unrecognised command."};
    command.name = command_name_map_it->second;

    // Sort arguments, flagged vs positional
    bool flagged{false};
    for (auto tokens_it{tokens.begin() + 1}; tokens_it < tokens.end(); ++tokens_it)
    {
        // Flag
        if (tokens_it->starts_with('-')){
            command.flagged_arguments.push_back({.flag{tokens_it->begin() + 1, tokens_it->end()}});
            flagged = true;
        }
        // Value
        else{
            // Flagged value
            if (flagged)
                command.flagged_arguments.back().value = *tokens_it;
            // Positional value
            else
                command.positional_arguments.push_back(*tokens_it);
        }
    }

    return command;
}

// Calls correct function based on command name, and passes arguments
// Returns void or error msg
std::expected<void, std::string> Application::execute_command(const Command &command)
{
    switch(command.name)
    {
        case CommandName::add:{
            auto add_result{add(command)};
            if (!add_result)
                return std::unexpected{add_result.error()};
            break;
        }
        case CommandName::view:{
            auto view_result{view(command)};
            if (!view_result)
                return std::unexpected{view_result.error()};
            break;
        }
        case CommandName::search:{
            auto search_result{search(command)};
            if (!search_result)
                return std::unexpected{search_result.error()};
            break;
        }
        case CommandName::update:{
            auto update_result{update(command)};
            if (!update_result)
                return std::unexpected{update_result.error()};
            break;
        }
        case CommandName::remove:{
            auto remove_result{remove(command)};
            if (!remove_result)
                return std::unexpected{remove_result.error()};
            break;
        }
        case CommandName::exit:{
            auto exit_result{exit(command)};
            if (!exit_result)
                return std::unexpected{exit_result.error()};
            break;
        }
        case CommandName::none:
            break;
        default:
            throw;
    }

    return {};
}

// Validate arguments and add games to collection
// Returns void or error msg
std::expected<void, std::string> Application::add(const Command &command)
{
    if (!command.flagged_arguments.empty())
        return std::unexpected{"Add command does not take flagged arguments."};

    if (command.positional_arguments.empty())
        return std::unexpected{"No titles specified."};

    // Add all titles input with command to collection
    for (const auto &positional_argument : command.positional_arguments){
        auto add_result{collection.add_game(positional_argument)};
        if (add_result)
            ui.handle_output("Added " + positional_argument + ".");
        else
            ui.handle_output(add_result.error());
    }

    save_collection();
    return {};
}

// Validate arguments and show games in collection
// Returns void or error msg
std::expected<void, std::string> Application::view(const Command &command)
{
    if (!command.positional_arguments.empty())
        return std::unexpected{"View command does not take positional arguments."};

    // Validate and apply flagged arguments
    bool verbose{false};
    for (const auto &flag_arg : command.flagged_arguments)
    {
        if (flag_arg.flag == "verbose" || flag_arg.flag == "v") // output all game data instead of just titles
            verbose = true;
        else
            return std::unexpected{"Invalid flag."};
    }

    // Check if collection empty
    const auto &games{collection.get_games()};
    if (games.empty()){
        ui.handle_output("Collection is empty.");
        return {};
    }

    // Construct output string
    std::string output;
    for (auto games_it{games.begin()}; games_it < games.end(); ++games_it)
    {
        output.push_back('\n');
        if (!verbose)
            output.append(games_it->title);
        else {
            output.append("Title:" + games_it->title + "\n");

            output += "Date:";
            if (games_it->date_published)
                output += games_it->date_published->as_string();
            output += '\n';

            output.append("Publisher:" + games_it->publisher + "\n");
            output.append("Genre:" + games_it->genre + "\n");
        }
    }
    output += '\n';

    // Output data
    ui.handle_output(output);

    return {};
}

// Validate arguments and search games in collection
// Returns void or error msg
std::expected<void, std::string> Application::search(const Command &command)
{
    // These must be optional because an empty string will erase a value, which is different to no string
    std::optional<std::string> title;
    std::optional<std::string> year;
    std::optional<std::string> publisher;
    std::optional<std::string> genre;

    // Handle positional arguments
    if (!command.positional_arguments.empty())
        title = command.positional_arguments[0];
    if (command.positional_arguments.size() > 1)
        year = command.positional_arguments[1];
    if (command.positional_arguments.size() > 2)
        publisher = command.positional_arguments[2];
    if (command.positional_arguments.size() > 3)
        genre = command.positional_arguments[3];
    if (command.positional_arguments.size() > 4)
        return std::unexpected{"Search only takes up to four positional arguments."};

    // Handle flagged arguments
    for (const auto &flag_arg : command.flagged_arguments)
    {
        if (flag_arg.flag == "title" || flag_arg.flag == "t")
            title = flag_arg.value;
        else if (flag_arg.flag == "year" || flag_arg.flag == "y")
            year = flag_arg.value;
        else if (flag_arg.flag == "publisher" || flag_arg.flag == "p")
            publisher = flag_arg.value;
        else if (flag_arg.flag == "genre" || flag_arg.flag == "g")
            genre = flag_arg.value;
        else
            return std::unexpected{"Invalid flag."};
    }

    // Check if no search matches were found
    const auto &games{collection.search(title, year, publisher, genre)};
    if (games.empty()){
        ui.handle_output("No matches found.");
        return {};
    }

    // Construct output string
    std::string output;
    for (auto games_it{games.begin()}; games_it < games.end(); ++games_it)
    {
        output.push_back('\n');
        if (games.size() > 3)
            output.append((*games_it)->title);
        else {
            output.append("Title:" + (*games_it)->title + "\n");

            output += "Date:";
            if ((*games_it)->date_published)
                output += (*games_it)->date_published->as_string();
            output += '\n';

            output.append("Publisher:" + (*games_it)->publisher + "\n");
            output.append("Genre:" + (*games_it)->genre + "\n");
        }
    }
    output += '\n';

    // Output data
    ui.handle_output(output);

    return {};
}

// Validate arguments and update game info in collection
// Returns void or error msg
std::expected<void, std::string> Application::update(const Command &command)
{
    // These must be optional because an empty string is different to no string
    std::string title;
    std::optional<std::string> new_title;
    std::optional<Date> new_date;
    std::optional<std::string> new_publisher;
    std::optional<std::string> new_genre;

    if (command.positional_arguments.empty())
        return std::unexpected{"Title to update not specified."};

    title = command.positional_arguments[0];
    if (!command.positional_arguments.size() > 1)
        new_title = command.positional_arguments[1];
    if (command.positional_arguments.size() > 2)
    {
        static const std::regex date_pattern(R"((\d{2})/(\d{2})/(\d{4}))");
        std::smatch match;

        if (!std::regex_match(command.positional_arguments[2], match, date_pattern))
            return std::unexpected{"Unrecognised date. Format is dd/mm/yyyy"};
            
        int day{std::stoi(match[1])}, month{std::stoi(match[2])}, year{std::stoi(match[3])};
        auto result{Date::create(day, month, year)};
        if (!result)
            return std::unexpected{result.error()};

        new_date = result.value();
    }
    if (command.positional_arguments.size() > 3)
        new_publisher = command.positional_arguments[3];
    if (command.positional_arguments.size() > 4)
        new_genre = command.positional_arguments[4];
    if (command.positional_arguments.size() > 5)
        return std::unexpected{"Update only takes up to four positional arguments."};

    for (const auto &flag_arg : command.flagged_arguments)
    {
        if (flag_arg.flag == "title" || flag_arg.flag == "t")
            new_title = flag_arg.value;
        else if (flag_arg.flag == "date" || flag_arg.flag == "d")
        {
            static const std::regex date_pattern(R"((\d{2})/(\d{2})/(\d{4}))");
            std::smatch match;

            if (!std::regex_match(*flag_arg.value, match, date_pattern))
                return std::unexpected{"Unrecognised date. Format is dd/mm/yyyy"};
            
            int day{std::stoi(match[1])}, month{std::stoi(match[2])}, year{std::stoi(match[3])};
            auto result{Date::create(day, month, year)};
            if (!result)
                return std::unexpected{result.error()};

            new_date = result.value();
        }
        else if (flag_arg.flag == "publisher" || flag_arg.flag == "p")
            new_publisher = flag_arg.value;
        else if (flag_arg.flag == "genre" || flag_arg.flag == "g")
            new_genre = flag_arg.value;
        else
            return std::unexpected{"Invalid flag."};
    }

    auto update_result{collection.modify_game(title, new_title, new_date, new_publisher, new_genre)};
    if (!update_result)
        return std::unexpected{update_result.error()};

    save_collection();
    return {};
}

// Validate arguments and remove game from collection
// Returns void or error msg
std::expected<void, std::string> Application::remove(const Command &command)
{
    if (!command.flagged_arguments.empty())
        return std::unexpected{"Remove command does not take flagged arguments."};

    for (const auto &title : command.positional_arguments){
        auto remove_result{collection.remove_game(title)};
        if (!remove_result)
            ui.handle_output(remove_result.error());
    }

    save_collection();
    return {};
}

// Validate arguments and close programme on next loop
// Returns void or error msg
std::expected<void, std::string> Application::exit(const Command &command)
{
    if (!command.positional_arguments.empty() || !command.flagged_arguments.empty())
        return std::unexpected{"Exit command does not take any arguments."};

    exit_ = true;
    return {};
}

// Load collection data from json file
// Returns void or error msg
std::expected<void, std::string> Application::load_collection()
{
    auto result{::load_collection(collection_data_file_path)};
    if (!result)
        return std::unexpected{result.error()};

    collection = result.value();
    return {};
}

// Save collection data to json file
// Returns void or error msg
std::expected<void, std::string> Application::save_collection()
{
    auto result{::save_collection(collection_data_file_path, collection)};
    if (!result)
        return std::unexpected{result.error()};

    return {};
}

// Load collection data from json file
// Returns void or error msg
std::expected<void, std::string> Application::load_commands()
{
    auto result{::load_commands(commands_file_path)};
    if (!result)
        return std::unexpected{result.error()};

    command_specs = result.value();
    return {};
}