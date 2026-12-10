#include "FileManager.h"
#include <fstream>
#include <nlohmann/json.hpp>

// Load collection from file
std::expected<Collection, std::string> load(const std::string &collection_file_path)
{
    // Open file
    std::ifstream ifs{collection_file_path};

    // Fail if file can't be opened
    if (!ifs)
        return std::unexpected{"Failed to open load file."};    // fail

    // Input file into json data object
    nlohmann::json json_data;
    ifs >> json_data;

    // Convert json data into collection data
    Collection collection;
    for (const auto &game : json_data){
        collection.add_game(game["title"]);
        collection.modify_game(game["title"], {}, {}, {game["publisher"]}, {game["genre"]});
    }

    return collection;                                          // success
}

// Save collection to file
std::expected<void, std::string> save(const std::string &collection_file_path, const Collection &collection)
{
    // Open file
    std::ofstream ofs{collection_file_path};   

    // Fail if file can't be opened
    if (!ofs)
        return std::unexpected{"Failed to open save file."}; // fail

    // Input file data into json data object
    nlohmann::json json_data;

    // Convert collection data into json data
    for (const auto &game : collection.get_games())
        json_data.push_back({
            {"title", game.title},
            {"date", game.date_published ? game.date_published->as_string() : ""},
            {"publisher", game.publisher},
            {"genre", game.genre}
        });

    // Output 'pretty' json to file
    ofs << std::setw(4) << json_data;

    return {};
}

std::expected<std::vector<CommandSpecification>, std::string> load_commands(const std::string &command_file_path)
{
    // Open file
    std::ifstream ifs{command_file_path};

    // Fail if file can't be opened
    if (!ifs)
        return std::unexpected{"Failed to open load file."};    // fail

    // Input file into json data object
    nlohmann::json json_data;
    ifs >> json_data;

    // Convert json data into command specification data
    std::vector<CommandSpecification> command_specs;
    for (const auto &[key, value] : json_data["commands"].items())
    {
        CommandSpecification command_spec;

        command_spec.name = key;

        for (const auto &[key, value] : value["positional_arguments"].items())
            command_spec.positional_argument_specs.push_back({.name{value["name"]}, .required{value["required"]}});
        
        for (const auto &[key, value] : value["optional_arguments"].items())
            command_spec.optional_argument_specs.push_back({.name{value["name"]}, .long_key{value["long_key"]}, .short_key{value["short_key"]}, .min_values{value["min_values"]}, .max_values{value["max_values"]}});

        command_specs.push_back(command_spec);
    }

    return command_specs;                                          // success
}