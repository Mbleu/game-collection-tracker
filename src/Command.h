#include <string>
#include <vector>

enum class CommandName{add, view, search, update, remove, exit, none};
const std::unordered_map<std::string, CommandName> command_name_map{
    {"add", CommandName::add},
    {"view", CommandName::view},
    {"search", CommandName::search},
    {"update", CommandName::update},
    {"remove", CommandName::remove},
    {"exit", CommandName::exit}};

struct CommandSpecification{
    struct PositionalArgumentSpecification{
        std::string name;
        bool required;
    };

    struct OptionalArgumentSpecification{
        std::string name;
        std::string long_key;
        std::string short_key;
        bool required;
    };

    std::string name;
    std::vector<PositionalArgumentSpecification> positional_argument_specs;
    std::vector<OptionalArgumentSpecification> optional_arguments_specs;
};

struct Command{
    struct PositionalArgument{
        std::string value;
    };

    struct OptionalArgument{
        std::string key;
        std::string value;
    };

    std::string name;
    std::vector<PositionalArgument> positional_arguments;
    std::vector<OptionalArgument> optional_arguments;
};