#pragma once
#include <string>
#include <iostream>
#include <expected>
#include <vector>

using Token = std::string;

// Handles user interaction to promote modularity
class UI
{
    private:
        std::istream &is;
        std::ostream &os;

    public:
        UI(std::istream &is, std::ostream &os);
        std::expected<std::string, std::string> get_input();
        std::expected<std::vector<Token>, std::string> tokenise(const std::string &input) const;
        void handle_output(const std::string &user_output) const;
        void handle_input(const std::string &user_input);
};