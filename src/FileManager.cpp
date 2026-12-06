#include "FileManager.h"
#include <fstream>
#include <nlohmann/json.hpp>

FileManager::FileManager(std::string file_path)
    : file_path{file_path} {}

// Load collection from file
std::expected<Collection, std::string> FileManager::load()
{
    // Open file
    std::ifstream ifs{file_path};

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
std::expected<void, std::string> FileManager::save(const Collection &collection)
{
    // Open file
    std::ofstream ofs{file_path};   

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