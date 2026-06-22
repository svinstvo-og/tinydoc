#pragma once
#include "models.h"
#include <filesystem>

class Extractor {
public:
    Project extract(const std::filesystem::path& inputDir);
};
