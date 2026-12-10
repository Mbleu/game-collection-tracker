#include <string>
#include <vector>

struct CommandSpecification{
    struct PositionalArgument{
        std::string name;
        bool required;
    };

    struct OptionalArgument{
        std::string name;
        std::string long_key;
        std::string short_key;
        bool required;
    };

    std::string name;
    std::vector<PositionalArgument> positional_arguments;
    std::vector<OptionalArgument> optional_arguments;
};