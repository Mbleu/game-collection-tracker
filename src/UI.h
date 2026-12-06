#pragma once
#include <string>
#include <iostream>
#include <expected>
#include <vector>

using Token = std::string;

// Handles user interaction for modularity
class UI
{
    private:
        std::istream &is;
        std::ostream &os;

    public:
        UI(std::istream &is, std::ostream &os);
        void prompt();  // prompt user
        std::string get_input();    // get raw input line
        std::expected<std::vector<Token>, std::string> tokenise(const std::string &input) const;
        void handle_output(const std::string &user_output) const;
};