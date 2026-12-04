#include "Collection.h"
#include <limits>
#include <cctype>

// Find a game in collection and return iterator if found, otherwise returns end()
std::vector<Game>::iterator Collection::find_game(const std::string& title)
{
    // Find game by title and return iterator
    for (auto it{games.begin()}; it < games.end(); ++it)
        if (it->title == title)
            return it;

    // Return end iterator when game not found
    return games.end();
}

// Const overload for use by const functions
std::vector<Game>::const_iterator Collection::find_game(const std::string& title) const
{
    // Find game by title and return const iterator
    for (auto it{games.cbegin()}; it < games.cend(); ++it)
        if (it->title == title)
            return it;

    // Return end iterator when game not found
    return games.end();
}

// Check that title conforms to naming rules
std::expected<void, std::string> Collection::validate_title(const std::string &title) const
{
    // Reject empty titles
    if (title.empty())
        return std::unexpected("Title cannot be empty.");                   // fail

    // Reject titles containing only whitespace
    bool only_whitespace{true};
    for (unsigned char c : title){
        if (!std::isspace(c)){
            only_whitespace = false;
            break;
        }
    }
    if (only_whitespace)
        return std::unexpected("Title cannot contain only whitespace.");    // fail

    // Reject titles containing newlines
    if (title.find('\n') != std::string::npos)
        return std::unexpected("Title cannot contain newline chars.");      // fail

    // Reject titles longer than 100chars
    if (title.length() > 100)
        return std::unexpected("Title cannot be longer than 100 chars.");   // fail

    // Reject duplicate titles
    if (find_game(title) != games.end())
        return std::unexpected(title + " already exists.");                 // fail

    return {};                                                              // success
}

// Check that publisher conforms to naming rules
std::expected<void, std::string> Collection::validate_publisher(const std::string &publisher) const
{
    // Reject publishers containing newlines
    if (publisher.find('\n') != std::string::npos)
        return std::unexpected("Publisher cannot contain newline chars.");      // fail

    // Reject publishers longer than 100chars
    if (publisher.length() > 100)
        return std::unexpected("Publisher cannot be longer than 100 chars.");   // fail

    return {};                                                                  // success
}

// Check that genre conforms to naming rules
std::expected<void, std::string> Collection::validate_genre(const std::string &genre) const
{
    // Reject genres containing newlines
    if (genre.find('\n') != std::string::npos)
        return std::unexpected("Genre cannot contain newline chars.");      // fail

    // Reject titles longer than 100chars
    if (genre.length() > 100)
        return std::unexpected("Genre cannot be longer than 100 chars.");   // fail

    return {};                                                              // success
}

std::expected<unsigned int, std::string> Collection::generate_game_id()
{
    if (last_issued_game_id == std::numeric_limits<unsigned int>::max())
        return std::unexpected{"Game IDs exhausted."};

    return last_issued_game_id++;
}

// Return reference to games in collection
const std::vector<Game> &Collection::get_games() const
{
    return games;
}

// Return pointers to games that fully or partially match the search
// e.g. search("Runescape") would return both Runescape and Oldschool Runescape
std::vector<const Game*> Collection::search(const std::optional<std::string> &title, const std::optional<std::string> &year, const std::optional<std::string> &publisher, const std::optional<std::string> &genre) const
{
    std::vector<const Game *> matching_games;

    // Find matches and store pointers in vector
    for (const auto &game : games)
    {
        if (title && game.title.contains(*title) == std::string::npos)
            continue;
        if (year && (!game.date_published || std::to_string(game.date_published->get_year()) != *year))
            continue;
        if (publisher && game.title.contains(*publisher) == std::string::npos)
            continue;
        if (genre && game.title.contains(*genre) == std::string::npos)
            continue;

        matching_games.push_back(&game);
    }

    return matching_games;
}

// Add a new game to the collection
std::expected<void, std::string> Collection::add_game(const std::string &title)
{
    // Validate title
    if (auto result{validate_title(title)}; !result)
        return std::unexpected{result.error()};                 // fail

    // Generate id
    auto game_id{generate_game_id()};
    if (!game_id)
        return std::unexpected{game_id.error()};                // fail

    // Add game to collection
    games.push_back(Game{game_id.value(), title});
    return {};                                                  // success
}

// Remove a game from the collection
std::expected<void, std::string> Collection::remove_game(const std::string& title)
{
    // Try to find game
    auto it{find_game(title)};

    // Check if game exists
    if (it == games.end())
        return std::unexpected{title + " not found"};   // fail

    // Erase record
    games.erase(it);

    return {};                                          // success
}

// Modifies a game title to something new
std::expected<void, std::string> Collection::modify_game(const std::string &title, const std::optional<std::string> &new_title, const std::optional<Date> &new_date, const std::optional<std::string> &new_publisher, const std::optional<std::string> &new_genre)
{
    auto it{find_game(title)};

    // Check if game exists
    if (it == games.end())
        return std::unexpected{"Title not found."};  // fail

    // Validate and set new title
    if (new_title){
        if (auto result{validate_title(*new_title)}; !result)
            return std::unexpected{result.error()};                     // fail
        
        it->title = *new_title;
    }

    // Set new date
    if (new_date)
        it->date_published = new_date;

    // Validate and set new publisher
    if (new_publisher){
        if (auto result{validate_publisher(*new_publisher)}; !result)
            return std::unexpected{result.error()};                     // fail
        
        it->publisher = *new_publisher;
    }

    // Validate and set new genre
    if (new_genre){
        if (auto result{validate_genre(*new_genre)}; !result)
            return std::unexpected{result.error()};                     // fail
        
        it->genre = *new_genre;
    }

    return {};                                                          // success
}