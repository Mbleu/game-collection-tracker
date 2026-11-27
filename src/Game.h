#pragma once
#include "Date.h"
#include <string>

// Class for storing game metadata
struct Game{
    unsigned int id;
    std::string title;
    Date date_published;
    std::string publisher;
    std::string genre;
    bool complete{false};
};