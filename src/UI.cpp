#include "UI.h"
#include "ExpectedMacro.h"

UI::UI(std::istream &is, std::ostream &os)
    : is{is}, os{os} {}

// Gets line of user input as tokens
// Returns deque of Tokens or an error message
std::expected<std::deque<Token>, std::string> UI::get_token_line()
{
    prompt();

    std::string input;
    std::getline(is, input);
    
    ASSIGN_ELSE_RETURN_ERROR(tokens, tokenise(input));

    return tokens;
}

// Output to user
void UI::output(const std::string &output) const
{
    os << output << '\n';
}

// Prompt user for input
void UI::prompt()
{
    os << "> ";
}

// Converts raw input into tokens
// Returns deque of Tokens or an error message
std::expected<std::deque<Token>, std::string> UI::tokenise(const std::string &input) const
{
    std::deque<Token> tokens;
    bool in_token{false};
    bool in_quote{false};

    for (char ch : input)
    {
        if (std::isspace(static_cast<unsigned char>(ch)))
        {
            if (in_quote)
                tokens.back().push_back(ch);  // space inside quote, add space to token
            else
                in_token = false;             // space outside quote, end token
        }
        else if (ch == '"')
        {
            in_quote = !in_quote;       // open or close quote

            if (!in_token){
                in_token = true;
                tokens.push_back({});   // start new token
            }
        }
        else
        {
            if (!in_token){
                in_token = true;
                tokens.push_back({});       // start new token
            }

            tokens.back().push_back(ch);    // add char to token
        }
    }

    if (in_quote)
            return std::unexpected{"Unterminated quote."};

    return tokens;
}