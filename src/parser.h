#pragma once
#include "models.h"
#include <filesystem>

class Parser {
public:
    ParsedFile parse(const std::filesystem::path& filePath);
};
