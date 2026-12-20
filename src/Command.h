#pragma once
#include "Date.h"
#include <string>
#include <vector>
#include <optional>
#include <variant>

/* ---------------------------------------------------------------------------------------------
The blueprint of a command, which can be used to check that input conforms to the format
--------------------------------------------------------------------------------------------- */

struct CommandSpecification{
    struct PositionalArgumentSpecification{
        std::string name;
        bool required;
    };

    struct OptionalArgumentSpecification{
        std::string name;
        std::string long_key;
        std::string short_key;
        std::size_t min_values;
        std::size_t max_values;
    };

    std::string name;
    bool last_positional_variadic;
    std::vector<PositionalArgumentSpecification> positional_argument_specs;
    std::vector<OptionalArgumentSpecification> optional_argument_specs;
};

/* ---------------------------------------------------------------------------------------------
The following Command structures store command data
The strong typing guarantees valid structure, however values can still be invalid
--------------------------------------------------------------------------------------------- */

struct AddCommand{
    std::string title;
    std::optional<Date> date;
    std::optional<std::string> publisher;
    std::optional<std::string> genre;
};

struct ViewCommand{
    std::optional<std::string> title_filter;
    std::optional<int> year_filter;
    std::optional<std::string> publisher_filter;
    std::optional<std::string> genre_filter;
    bool verbose{false};
};

struct SearchCommand{
    std::string title_filter;
    std::optional<int> year_filter;
    std::optional<std::string> publisher_filter;
    std::optional<std::string> genre_filter;
    bool verbose{true};
};

struct UpdateCommand{
    std::string target_title;
    std::optional<std::string> new_title;
    std::optional<Date> new_date;
    std::optional<std::string> new_publisher;
    std::optional<std::string> new_genre;
};

struct RemoveCommand{
    std::string target_title;
};

struct ExitCommand{
};

/* ---------------------------------------------------------------------------------------------
Allows generic use of command types in function signatures
--------------------------------------------------------------------------------------------- */

using Command = std::variant<
    AddCommand,
    ViewCommand,
    SearchCommand,
    UpdateCommand,
    RemoveCommand,
    ExitCommand>;