#include "UI.h"

UI::UI(std::istream &is, std::ostream &os)
    : is{is}, os{os} {}

std::expected<std::string, std::string> UI::get_input()
{
    std::string input;
    std::getline(is, input);
    return input;
}

std::expected<std::vector<Token>, std::string> UI::tokenise(const std::string &input) const
{
    // Iterate through characters in input string
    std::vector<Token> tokens;
    for (auto it{input.begin()}; it < input.end(); ++it)
    {
        // Skip leading whitespace
        if(std::isspace(static_cast<unsigned char>(*it)))
            continue;

        // Iterate through characters in token
        Token token;
        bool in_quote{false};
        for (; !std::isspace(static_cast<unsigned char>(*it) || in_quote); ++it)
        {
            // Open or close quote
            if (*it == '"')
                in_quote = !in_quote;
            else
                token.push_back(*it);
        }

        if (in_quote)
            return std::unexpected{"Unterminated quote."};

        tokens.push_back(token);
    }

    return tokens;
}

// Outputs a string to console
void UI::handle_output(const std::string &user_output) const
{
    os << user_output << '\n';
}