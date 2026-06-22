#pragma once
#include "models.h"
#include <filesystem>

class Generator {
public:
    void generate(const Project& project, const std::filesystem::path& outputDir);
};
