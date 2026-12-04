#pragma once
#include "Date.h"
#include <string>
#include <optional>

// Class for storing game metadata
struct Game{
    unsigned int id;
    std::string title;
    std::optional<Date> date_published;
    std::string publisher;
    std::string genre;
};