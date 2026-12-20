#include "Application.h"
#include "FileManager.h"
#include "ExpectedMacro.h"
#include <regex>

std::expected<CommandSpecification, std::string> find_command_spec(const std::string &command_name, const std::vector<CommandSpecification> &command_specs)
{
    auto command_spec_it{
        std::find_if(command_specs.begin(), command_specs.end(),
                     [&command_name](const CommandSpecification &command_spec)
                     { return command_name == command_spec.name; })};

    if (command_spec_it == command_specs.end())
        return std::unexpected{"Command not found."};

    return *command_spec_it;
}

std::expected<CommandSpecification::OptionalArgumentSpecification, std::string> find_option_spec(const std::string &option_key, const std::vector<CommandSpecification::OptionalArgumentSpecification> &option_specs)
{
    auto option_spec_it{
        std::find_if(option_specs.begin(), option_specs.end(),
                     [&option_key](const CommandSpecification::OptionalArgumentSpecification &option_spec)
                     { return option_key == option_spec.long_key || option_key == option_spec.short_key; })};
    
    if (option_spec_it == option_specs.end())
        return std::unexpected{"Option not found."};

    return *option_spec_it;
}

std::expected<Command, std::string> create_command(const std::string &name)
{
    if (name == "add")
        return AddCommand{};
    else if (name == "view")
        return ViewCommand{};
    else if (name == "search")
        return SearchCommand{};
    else if (name == "update")
        return UpdateCommand{};
    else if (name == "remove")
        return RemoveCommand{};
    else if (name == "exit")
        return ExitCommand{};
    else
        std::unexpected{"Command type does not exist."};
}

Application::Application()
{
    auto load_collection_result{::load_collection(collection_file_path)};
    auto load_command_specs_result{::load_command_specs(command_specs_file_path)};

    if (!load_collection_result || !load_command_specs_result)
    {
        if (!load_collection_result)
            ui.output(load_collection_result.error());

        if (!load_command_specs_result)
            ui.output(load_command_specs_result.error());

        throw std::runtime_error("Failed to initialise application.");
    }

    collection = load_collection_result.value();
    command_specs = load_command_specs_result.value();
}

// Main programme loop
void Application::run()
{
    ui.output("Collection tracker running, please enter commands.");

    while(!exit_)
    {
        // Get token line
        auto token_result{ui.get_token_line()};
        if(!token_result){
            ui.output(token_result.error());
            continue;
        }
        std::deque<Token> tokens{token_result.value()};

        // Convert tokens to command
        auto command_result{parse_command(tokens)};
        if(!command_result){
            ui.output(command_result.error());
            continue;
        }
        Command command{command_result.value()};

        // Execute command
        auto execute_result{std::visit([this](const auto &command){return execute(command);}, command)};
        if (!execute_result)
            ui.output(execute_result.error());
    }
}

std::expected<Command, std::string> Application::parse_command(std::deque<Token> &tokens)
{
    if (tokens.empty())
        return {};

    ASSIGN_ELSE_RETURN_ERROR(command_spec, find_command_spec(tokens.front(), command_specs));
    tokens.pop_front();

    ASSIGN_ELSE_RETURN_ERROR(command, create_command(command_spec.name));

    std::optional<CommandSpecification::OptionalArgumentSpecification> current_option_spec;
    int option_value_count{0};

    while (!tokens.empty())
    {
        Token token{std::move(tokens.front())};

        if (token.starts_with('-'))
        {
            if (current_option_spec && option_value_count < current_option_spec->min_values)
                return std::unexpected{"Option has too few values."};

            if (token.starts_with("--"))
            {
                ASSIGN_ELSE_RETURN_ERROR(option_spec, find_option_spec(token.substr(2), command_spec.optional_argument_specs));
                current_option_spec = option_spec;
            }
            else
            {
                for (char ch : token.substr(1))
                {
                    ASSIGN_ELSE_RETURN_ERROR(option_spec, find_option_spec({ch}, command_spec.optional_argument_specs));
                    current_option_spec = option_spec;
                    if (option_spec.max_values > 0)
                        // remaining chars go to 
                }

                
            }
        }
        else
        {
            if (current_option_spec)
            {
                if (option_value_count < current_option_spec->max_values)
                {
                    command
                }
            }
        }

        tokens.pop_front();
    }

    return command;
}

std::expected<void, std::string> Application::execute(const AddCommand &command)
{
    DO_ELSE_RETURN_ERROR(collection.add_game(command.title));

    return {};
}

std::expected<void, std::string> Application::execute(const ViewCommand &command)
{
    return {};
}

std::expected<void, std::string> Application::execute(const SearchCommand &command)
{
    return {};
}

std::expected<void, std::string> Application::execute(const UpdateCommand &command)
{
    return {};
}

std::expected<void, std::string> Application::execute(const RemoveCommand &command)
{
    return {};
}

std::expected<void, std::string> Application::execute(const ExitCommand &command)
{
    return {};
}

 std::string get_option_values(const Token& token)
 {
    option
 }

// Convert tokens into command and its arguments
// Returns command or error msg
std::expected<Command, std::string> Application::parse_command(const std::vector<Token> &tokens)
{
    if (tokens.empty())
        return {};

    // Get command name
    std::string command_name{tokens.front()};

    // Get command spec
    auto command_spec_it{find_command_spec(command_name, command_specs)};
    if (command_spec_it == command_specs.end())
        return std::unexpected{"Command not recognised."};

    Command command{.name{command_name}};

    // Parse arguments
    for (std::size_t token_index{1}; token_index < tokens.size(); ++token_index)
    {
        // Optional argument
        if(tokens[token_index].starts_with('-'))
        {
            std::size_t option_count{0};
            std::vector<CommandSpecification::OptionalArgumentSpecification>::const_iterator option_spec_it;

            // Long option
            if (tokens[token_index].starts_with("--"))
            {
                // Get option spec
                option_spec_it = find_option_spec(tokens[token_index].substr(2), command_spec_it->optional_argument_specs);
                if (option_spec_it == command_spec_it->optional_argument_specs.end())
                    return std::unexpected{"Option not recognised for " + command_name + "."};

                // Add option to command
                command.optional_arguments.push_back({.name{option_spec_it->name}});
                ++option_count;
            }
            // Short options
            else
            {
                for(std::size_t char_index{1}; char_index < tokens[token_index].length(); ++char_index)
                {
                    // Get option spec
                    option_spec_it = find_option_spec(tokens[token_index].substr(char_index, 1), command_spec_it->optional_argument_specs);
                    if (option_spec_it == command_spec_it->optional_argument_specs.end())
                        return std::unexpected{"Option not recognised for " + command_name + "."};

                    // Add option to command
                    command.optional_arguments.push_back({.name{option_spec_it->name}});
                    ++option_count;

                    if (tokens[token_index][char_index] == '-')
                        continue;

                    if (option_spec_it->max_values > 0)
                    {
                        command.optional_arguments.back().values.push_back(tokens[token_index].substr(char_index));
                        break;
                    }
                }
            }

            // Add values to option
            while(command.optional_arguments.back().values.size() < option_spec_it->max_values && 
                token_index < tokens.size() &&
                !tokens[++token_index].starts_with('-'))
                command.optional_arguments.back().values.push_back(tokens[token_index]);

            for (int i{0}; i < option_count; ++i)
                if (command.optional_arguments[command.optional_arguments.size() - i].values.size() < option_spec_it->min_values)
                    return std::unexpected{"Too few values supplied for " + option_spec_it->name + " option."};
        }
        // Positional argument
        else
            command.positional_arguments.push_back(tokens[token_index]);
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