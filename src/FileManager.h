#pragma once
#include "Collection.h"
#include "Command.h"
#include <string>
#include <expected>

std::expected<Collection, std::string> load_collection(const std::string &file_path);
std::expected<void, std::string> save_collection(const std::string &file_path, const Collection &collection);
std::expected<std::vector<CommandSpecification>, std::string> load_command_specs(const std::string &file_path);