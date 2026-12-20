#pragma once
#include <iostream>
#include <expected>
#include <deque>
#include <string>

using Token = std::string;  // alias for strings that are tokens, to improve code legibility

// Handles user interaction for modularity
class UI
{
    private:
        std::istream &is;
        std::ostream &os;

        void prompt(); // prompt user for input
        std::expected<std::deque<Token>, std::string> tokenise(const std::string &input) const; // convert raw input into tokens

    public:
        UI(std::istream &is, std::ostream &os);
        std::expected<std::deque<Token>, std::string> get_token_line(); // get line of user input as tokens
        void output(const std::string &output) const; // output to user
};