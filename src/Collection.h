#pragma once
#include "Game.h"
#include <vector>
#include <string>
#include <expected>
#include <optional>

// Class for tracking games
class Collection
{
private:
    std::vector<Game> games;
    unsigned int last_issued_game_id{0};

    std::vector<Game>::iterator find_game(const std::string &title);   // helper function for finding a game by title
    std::vector<Game>::const_iterator find_game(const std::string &title) const;
    std::expected<void, std::string> validate_title(const std::string &title) const;  // check title conforms to naming rules
    std::expected<void, std::string> validate_publisher(const std::string &publisher) const;  // check publisher conforms to naming rules
    std::expected<void, std::string> validate_genre(const std::string &genre) const;  // check genre conforms to naming rules
    std::expected<unsigned int, std::string> generate_game_id();

public:
    const std::vector<Game> &get_games() const;
    std::vector<const Game*> search(const std::optional<std::string> &title, const std::optional<std::string> &year, const std::optional<std::string> &publisher, const std::optional<std::string> &genre) const;   // returns full and partial matches
    std::expected<void, std::string> add_game(const std::string &title);
    std::expected<void, std::string> remove_game(const std::string &title);
    std::expected<void, std::string> modify_game(const std::string &title, const std::optional<std::string> &new_title, const std::optional<Date> &new_date, const std::optional<std::string> &new_publisher, const std::optional<std::string> &new_genre);
};